module;

#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <regex>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

module aimcpp.policy;

namespace aimcpp::policy {

namespace {

namespace fs = std::filesystem;

using std::string;

using std::string_view;

[[nodiscard]] auto read(const fs::path& root, const fs::path& relative) -> string
{
    const auto base = fs::canonical(root);
    const auto path = fs::canonical(base / relative);
    const auto below = path.lexically_relative(base);
    if (relative.is_absolute() || below.empty() || *below.begin() == ".." || !fs::is_regular_file(path) ||
        fs::file_size(path) > 1024 * 1024) {
        throw std::runtime_error("Invalid authority file: " + relative.string());
    }
    std::ifstream stream{path, std::ios::binary};
    if (!stream) {
        throw std::runtime_error("Cannot read: " + relative.string());
    }
    return {std::istreambuf_iterator<char>{stream}, std::istreambuf_iterator<char>{}};
}

[[nodiscard]] auto strip(string text) -> string
{
    const auto first = text.find_first_not_of(" \t\r\n");
    return first == string::npos ? string{}
                                 : text.substr(first, text.find_last_not_of(" \t\r\n") - first + 1);
}

[[nodiscard]] auto fields(const string& line, char delimiter) -> std::vector<string>
{
    std::istringstream stream{line};
    std::vector<string> result;
    for (string field; std::getline(stream, field, delimiter);) {
        result.push_back(strip(field));
    }
    return result;
}

[[nodiscard]] auto family(string_view id) -> string
{
    return string{id.substr(0, id.find('-'))};
}

[[nodiscard]] auto expand(const Rules& rules, const string& selector) -> Selection
{
    if (rules.contains(selector)) {
        return {selector};
    }
    Selection selected;
    const auto parts = fields(selector, ':');
    if (parts.size() == 2 && rules.contains(parts[0]) && rules.contains(parts[1]) &&
        family(parts[0]) == family(parts[1]) && parts[0] <= parts[1]) {
        for (const auto& [id, rule] : rules) {
            if (family(id) == family(parts[0]) && id >= parts[0] && id <= parts[1]) {
                selected.insert(id);
            }
        }
    } else if (parts.size() == 1 && selector.find(':') == string::npos) {
        for (const auto& [id, rule] : rules) {
            if (family(id) == selector) {
                selected.insert(id);
            }
        }
    }
    if (selected.empty()) {
        throw std::runtime_error("Unknown or invalid selector: " + selector);
    }
    return selected;
}

[[nodiscard]] auto json(string_view value) -> string
{
    constexpr string_view hex = "0123456789abcdef";
    string result{"\""};
    for (const unsigned char c : value) {
        if (c == '\\' || c == '"') {
            result += '\\';
            result += static_cast<char>(c);
        } else if (c < 32) {
            result += "\\u00";
            result += hex[c >> 4];
            result += hex[c & 15];
        } else {
            result += static_cast<char>(c);
        }
    }
    return result + '"';
}

[[nodiscard]] auto array(const std::set<string>& values) -> string
{
    string result{"["};
    for (const auto& value : values) {
        if (result.size() > 1) {
            result += ',';
        }
        result += json(value);
    }
    return result + ']';
}

}

auto load(const fs::path& root, bool requireRoutes) -> Rules
{
    Rules rules;
    static const std::regex start{R"(^- \*\*([A-Z]+-[0-9]{3})\*\*[ \t]*(.*)$)"};
    const auto policyRoot = fs::canonical(root / "docs/policy");
    for (const auto& entry : fs::directory_iterator{policyRoot}) {
        if (entry.path().extension() != ".md") {
            continue;
        }
        const auto relative = entry.path().lexically_relative(fs::canonical(root));
        std::istringstream stream{read(root, relative)};
        Rule* active{};
        bool fenced{};
        for (string line; std::getline(stream, line);) {
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            if (line.starts_with(string(3, static_cast<char>(96)))) {
                fenced = !fenced;
                active = nullptr;
            }
            std::smatch match;
            if (!fenced && std::regex_match(line, match, start)) {
                auto id = match[1].str();
                auto [it, inserted] = rules.emplace(id, Rule{.id = id,
                                                            .source = relative.generic_string(),
                                                            .text = match[2].str(),
                                                            .guides = {},
                                                            .verification = {}});
                if (!inserted) {
                    throw std::runtime_error("Duplicate rule: " + id);
                }
                active = &it->second;
            } else if (active && (line.starts_with("  ") || line.starts_with("\t"))) {
                active->text += '\n' + line;
            } else {
                active = nullptr;
            }
        }
    }

    if (rules.empty()) {
        throw std::runtime_error("No canonical rules");
    }
    if (!requireRoutes && !fs::exists(root / "policy/routes.tsv")) {
        return rules; // Legacy canonical checkout predates routing metadata.
    }
    std::istringstream routes{read(root, "policy/routes.tsv")};
    for (string line; std::getline(routes, line);) {
        line = strip(line);
        if (line.empty() || line.starts_with('#')) {
            continue;
        }
        const auto row = fields(line, '|');
        if (row.size() != 3 || row[1].empty() || row[2].empty()) {
            throw std::runtime_error("Malformed route: " + line);
        }
        (void)read(root, row[1]);
        for (const auto& id : expand(rules, row[0])) {
            rules.at(id).guides.insert(row[1]);
            rules.at(id).verification.insert(row[2]);
        }
    }
    for (const auto& [id, rule] : rules) {
        if (rule.guides.empty() || rule.text.empty()) {
            throw std::runtime_error("Unrouted or empty canonical rule: " + id);
        }
    }
    std::istringstream originals{read(root, "docs/policy/BASELINE_RULE_IDS.txt")};
    for (string id; std::getline(originals, id);) {
        id = strip(id);
        if (!id.empty() && !rules.contains(id)) {
            throw std::runtime_error("Missing baseline rule: " + id);
        }
    }
    return rules;
}

auto select(const Rules& rules, const fs::path& root, const std::vector<string>& selectors) -> Selection
{
    Selection result;
    if (selectors.empty()) {
        throw std::runtime_error("Explicit selectors required");
    }
    for (const auto& selector : selectors) {
        if (selector.starts_with('@')) {
            const auto name = selector.substr(1);
            if (name.empty() ||
                name.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-") !=
                    string::npos) {
                throw std::runtime_error("Invalid profile name");
            }
            std::istringstream profile{read(root, fs::path{"profiles"} / (name + ".profile"))};
            std::size_t count{};
            for (string line; std::getline(profile, line);) {
                line = strip(line);
                if (line.empty() || line.starts_with('#')) {
                    continue;
                }
                result.merge(expand(rules, line));
                ++count;
            }
            if (count == 0) {
                throw std::runtime_error("Empty profile: " + name);
            }
        } else {
            result.merge(expand(rules, selector));
        }
    }
    return result;
}

auto registryJson(const Rules& rules, const Selection& selected) -> string
{
    string result{"{\"schema\":1,\"rules\":["};
    bool first{true};
    for (const auto& id : selected) {
        const auto& rule = rules.at(id);
        if (!first) {
            result += ',';
        }
        first = false;
        result += "\n{\"id\":" + json(id) + ",\"source\":" + json(rule.source) +
                  ",\"text\":" + json(rule.text) + ",\"guides\":" + array(rule.guides) +
                  ",\"verification\":" + array(rule.verification) + '}';
    }
    return result + "\n]}\n";
}

auto contextJson(const Rules& rules, const Selection& selected, const fs::path& root) -> string
{
    std::set<string> guides{"AGENTS.md"};
    std::set<string> sources;
    std::size_t ruleBytes{};
    for (const auto& id : selected) {
        const auto& rule = rules.at(id);
        ruleBytes += rule.text.size();
        sources.insert(rule.source);
        guides.insert(rule.guides.begin(), rule.guides.end());
    }

    std::size_t guideBytes{};
    for (const auto& path : guides) {
        guideBytes += read(root, path).size();
    }
    auto registry = registryJson(rules, selected);
    return "{\"schema\":1,\"status\":\"NOT VERIFIED\",\"purpose\":\"routing plan only\","
           "\"selected_rule_count\":" +
           std::to_string(selected.size()) + ",\"selected_rule_text_bytes\":" + std::to_string(ruleBytes) +
           ",\"guide_bytes\":" + std::to_string(guideBytes) + ",\"required_guides\":" + array(guides) +
           ",\"canonical_sources\":" + array(sources) + ",\"registry\":" + registry + "}\n";
}

auto difference(const Rules& before, const Rules& after) -> string
{
    string result;
    for (const auto& [id, rule] : before) {
        const auto next = after.find(id);
        if (next == after.end()) {
            result += "REMOVED " + id + '\n';
        } else if (rule.text != next->second.text || rule.source != next->second.source ||
                   (!rule.guides.empty() && (rule.guides != next->second.guides ||
                                                rule.verification != next->second.verification))) {
            result += "CHANGED " + id + '\n';
        }
    }
    for (const auto& [id, rule] : after) {
        if (!before.contains(id)) {
            result += "ADDED " + id + '\n';
        }
    }
    return result.empty() ? "No rule or routing changes\n" : result;
}

auto contextDifference(
    const Rules& before, const Rules& after, const fs::path& beforeRoot, const fs::path& afterRoot) -> string
{
    std::set<string> paths{"AGENTS.md"};
    for (const auto* collection : {&before, &after}) {
        for (const auto& [id, rule] : *collection) {
            paths.insert(rule.source);
            paths.insert(rule.guides.begin(), rule.guides.end());
        }
    }
    for (const auto* root : {&beforeRoot, &afterRoot}) {
        const auto profiles = *root / "profiles";
        if (fs::exists(profiles)) {
            for (const auto& entry : fs::directory_iterator{profiles}) {
                if (entry.path().extension() == ".profile") {
                    paths.insert("profiles/" + entry.path().filename().generic_string());
                }
            }
        }
    }
    string result;
    for (const auto& path : paths) {
        const bool oldExists = fs::exists(beforeRoot / path);
        const bool newExists = fs::exists(afterRoot / path);
        if (oldExists && !newExists) {
            result += "CONTEXT REMOVED " + path + '\n';
        } else if (!oldExists && newExists) {
            (void)read(afterRoot, path);
            result += "CONTEXT ADDED " + path + '\n';
        } else if (oldExists && newExists && read(beforeRoot, path) != read(afterRoot, path)) {
            result += "CONTEXT CHANGED " + path + '\n';
        }
    }
    return result.empty() ? "No routed context/profile changes\n" : result;
}

}
