#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
// Host-only C++20 bootstrap utility: std::print is not required on this toolchain.
#include <iostream>
#include <iterator>
#include <regex>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace {

using std::string;

using std::string_view;

[[nodiscard]] string read(const std::filesystem::path& path)
{
    std::ifstream stream(path, std::ios::binary);
    if (!stream) {
        throw std::runtime_error("Cannot read " + path.string());
    }
    return {std::istreambuf_iterator<char>{stream}, std::istreambuf_iterator<char>{}};
}

[[nodiscard]] string_view trim(string_view text)
{
    constexpr string_view whitespace = " \t\r\n";
    const auto start = text.find_first_not_of(whitespace);
    return start == string_view::npos
               ? string_view{}
               : text.substr(start, text.find_last_not_of(whitespace) - start + 1);
}

[[nodiscard]] std::vector<string_view> lines(string_view text)
{
    std::vector<string_view> result;
    while (!text.empty()) {
        const auto end = text.find('\n');
        auto line = text.substr(0, end);
        if (line.ends_with('\r')) {
            line.remove_suffix(1);
        }
        result.push_back(line);
        if (end == string_view::npos) {
            break;
        }
        text.remove_prefix(end + 1);
    }
    return result;
}

struct Masked final {
    string code;
    std::vector<bool> rawLines;
    std::vector<std::pair<std::size_t, std::size_t>> documentation;
};

/**
 * @brief Preserve line/column positions, including literals and raw-string bodies.
 * @note Conservative lexical scanner, not a preprocessor or C++ parser.
 */
[[nodiscard]] Masked mask(const string& source)
{
    Masked result{source, std::vector<bool>(lines(source).size() + 1), {}};
    std::size_t line{};
    for (std::size_t i = 0; i < source.size();) {
        const auto remaining = string_view{source}.substr(i);
        std::size_t end = i;
        bool raw{};
        if (remaining.starts_with("R\"")) {
            const auto open = source.find('(', i + 2);
            if (open != string::npos && open - i <= 18) {
                const auto delimiter = source.substr(i + 2, open - i - 2);
                if (delimiter.find_first_of(" ()\\\t\r\n") == string::npos) {
                    const auto close = source.find(")" + delimiter + "\"", open + 1);
                    if (close != string::npos) {
                        end = close + delimiter.size() + 2;
                        raw = true;
                    }
                }
            }
        }
        if (end == i && remaining.starts_with("//")) {
            end = source.find('\n', i);
            if (end == string::npos) {
                end = source.size();
            }
        } else if (end == i && remaining.starts_with("/*")) {
            const auto close = source.find("*/", i + 2);
            end = close == string::npos ? source.size() : close + 2;
            if ((remaining.starts_with("/**") || remaining.starts_with("/*!")) &&
                !remaining.starts_with("/**<") && !remaining.starts_with("/*!<")) {
                result.documentation.emplace_back(i, end);
            }
        } else if (end == i && (source[i] == '"' || source[i] == '\'')) {
            const bool separator = source[i] == '\'' && i > 0 &&
                                   std::isalnum(static_cast<unsigned char>(source[i - 1]));
            if (!separator) {
                end = i + 1;
                while (end < source.size() && source[end] != '\n') {
                    if (source[end] == '\\' && end + 1 < source.size()) {
                        end += 2;
                    } else if (source[end++] == source[i]) {
                        break;
                    }
                }
            }
        }
        if (end == i) {
            line += source[i++] == '\n';
            continue;
        }
        if (raw) {
            result.rawLines[line] = true;
        }
        for (; i < end; ++i) {
            if (source[i] == '\n') {
                ++line;
                if (raw) {
                    result.rawLines[line] = true;
                }
            } else {
                result.code[i] = ' ';
            }
        }
    }
    return result;
}

[[nodiscard]] bool matches(string_view line, const std::regex& expression)
{
    return std::regex_match(line.begin(), line.end(), expression);
}

[[nodiscard]] std::vector<string> layoutErrors(const string& source)
{
    const auto masked = mask(source);
    const auto original = lines(source);
    const auto code = lines(masked.code);
    std::vector<string> errors;
    const auto report = [&](std::size_t line, string_view rule, string_view reason) {
        errors.push_back(std::to_string(line + 1) + ": " + string{rule} + ": " + string{reason});
    };
    const auto gap = [&](std::size_t i, string_view rule) {
        auto start = i;
        while (start > 0 && trim(original[start - 1]).ends_with("*/")) {
            auto first = start - 1;
            while (first > 0 && original[first].find("/*") == string_view::npos) {
                --first;
            }
            if (original[first].find("/*") == string_view::npos || !trim(code[first]).empty()) {
                break;
            }
            bool fileHeader{};
            for (auto n = first; n < start; ++n) {
                fileHeader |= original[n].find("@file") != string_view::npos ||
                              original[n].find("\\file") != string_view::npos;
            }
            if (fileHeader) {
                break;
            }
            start = first;
        }
        while (start > 0 && (trim(original[start - 1]).starts_with("///") ||
                             trim(original[start - 1]).starts_with("//!"))) {
            --start;
        }
        if (start > 0 && !trim(original[start - 1]).empty()) {
            report(start, rule, "expected blank line before independent declaration");
        }
    };
    for (const auto& [start, end] : masked.documentation) {
        const auto text = string_view{source}.substr(start, end - start);
        if (text.find("@file") != string_view::npos || text.find("\\file") != string_view::npos ||
            (text.find("@brief") == string_view::npos &&
             text.find("\\brief") == string_view::npos)) {
            continue;
        }
        const auto suffix = source.substr(end);
        static const std::regex detached{R"(^[ \t]*\r?\n[ \t]*\r?\n)"};
        if (std::regex_search(suffix, detached)) {
            const auto following = trim(suffix);
            if (!following.empty() && !following.starts_with("//") &&
                !following.starts_with("/*") && !following.starts_with("}") &&
                !following.starts_with("#")) {
                report(
                    static_cast<std::size_t>(std::count(
                        source.begin(),
                        source.begin() + static_cast<string::difference_type>(end),
                        '\n')),
                    "SYN-028",
                    "Doxygen block must remain attached");
            }
        }
    }
    enum class Kind {
        Other,
        Module,
        Include,
        Import,
        Namespace
    };
    static const std::regex module{R"((export\s+)?module(\s+[^;]+)?\s*;)"};
    static const std::regex imports{R"((export\s+)?import\s+.*;)"};
    static const std::regex includes{R"(#\s*include\b.*)"};
    static const std::regex namespc{R"((export\s+)?(inline\s+)?namespace\b[^;{]*\{.*)"};
    std::vector<bool> scope;
    auto previous = Kind::Other;
    bool previousEnd{}, previousAssertion{};
    for (std::size_t i = 0; i < original.size(); ++i) {
        const auto line = original[i];
        if (!masked.rawLines[i]) {
            if (line.ends_with(' ') || line.ends_with('\t')) {
                report(i, "SYN-029", "trailing whitespace");
            }
            const auto first = line.find_first_not_of(' ');
            if (first != string_view::npos && line[first] == '\t') {
                report(i, "SYN-029", "tab in indentation");
            }
            if (i > 0 && trim(line).empty() && trim(original[i - 1]).empty()) {
                report(i, "SYN-024", "consecutive blank lines");
            }
        }
        const auto current = trim(code[i]);
        if (current.empty()) {
            continue;
        }
        const auto kind = matches(current, module)     ? Kind::Module
                          : matches(current, includes) ? Kind::Include
                          : matches(current, imports)  ? Kind::Import
                          : matches(current, namespc)  ? Kind::Namespace
                                                       : Kind::Other;
        if (std::ranges::all_of(scope, [](bool ns) {
                return ns;
            })) {
            if (kind != Kind::Other && previous != Kind::Other && kind != previous) {
                gap(i, "SYN-027");
            } else if (
                kind == Kind::Module &&
                (previous == Kind::Module || (i > 0 && previous == Kind::Other && scope.empty()))) {
                gap(i, "SYN-027");
            } else if (previous == Kind::Namespace && !current.starts_with("}")) {
                gap(i, "SYN-024");
            } else if (
                previousEnd && !current.starts_with("}") && !current.starts_with(";") &&
                !current.starts_with("#") &&
                !(previousAssertion && current.starts_with("static_assert("))) {
                gap(i, "SYN-024");
            }
        }
        bool namespaceOpen = kind == Kind::Namespace;
        bool closed{};
        for (const char c : current) {
            if (c == '{') {
                scope.push_back(namespaceOpen);
                namespaceOpen = false;
            } else if (c == '}' && !scope.empty()) {
                closed = !scope.back();
                scope.pop_back();
            }
        }
        previous = kind;
        previousEnd = kind == Kind::Other && !current.starts_with("#") &&
                      std::ranges::all_of(
                          scope,
                          [](bool ns) {
                              return ns;
                          }) &&
                      (current.ends_with(";") || (current.ends_with("}") && closed));
        previousAssertion = current.starts_with("static_assert(");
    }
    return errors;
}

[[nodiscard]] std::vector<string> moduleEdges(const string& source)
{
    const auto masked = mask(source);
    static const std::regex pattern{R"(^\s*(export\s+)?(module|import)\s+([\w.:]+)\s*;)"};
    std::vector<string> result;
    for (const auto line : lines(masked.code)) {
        const string value{line};
        std::smatch match;
        if (std::regex_search(value, match, pattern)) {
            result.push_back(match[2].str() + "=" + match[3].str());
        }
    }
    return result;
}

void selfTest()
{
    const auto require = [](bool valid) {
        if (!valid) {
            throw std::runtime_error("Source audit regression failed");
        }
    };
    require(layoutErrors("module;\n\n#include <x>\n\nexport module test;\n\nimport other;\n\n"
                         "export namespace test {\n\nstruct A {};\n\nusing B = A;\n\n}\n")
                .empty());
    require(!layoutErrors("/*! @file test.cppm */\nmodule;\n").empty());
    require(
        layoutErrors("module;\n#include <x>\nexport module test;\nimport other;\n"
                     "export namespace test {\n}\n")
            .size() >= 4);
    require(
        layoutErrors("namespace test {\n\nstruct A {};\n/*! @brief Second. */\n"
                     "struct B {};\nusing C = B;\n}\n")
            .size() == 2);
    require(layoutErrors("namespace test {\n\nvoid a();\nbool b();\n}\n").size() == 1);
    require(layoutErrors("struct A {\n    int a{};\n    int b{};\n};\n").empty());
    require(layoutErrors("auto s = R\"tag(\nstruct A {};\nstruct B {};\n)tag\";\n\n"
                         "/* struct A {}; */\nstruct C {};\n")
                .empty());
    require(!layoutErrors("/*! @brief Input. */\n\nstruct Input {};\n").empty());
    require(layoutErrors("/*! @file test.cppm */\n\nmodule;\n").empty());
    require(!layoutErrors("int a; \n\n\n\tint b;\n").empty());
    require(
        moduleEdges("export module example.a;\n// import example.bad;\n"
                    "auto s = R\"q(\nimport example.bad;\n)q\";\nimport example.b;\n") ==
        std::vector<string>{"module=example.a", "import=example.b"});
}

}

int main(int argc, char** argv)
{
    try {
        if (argc == 2 && string_view{argv[1]} == "self-test") {
            selfTest();
            return 0;
        }
        if (argc < 3) {
            return 2;
        }
        const string_view mode{argv[1]};
        if (mode == "imports" && argc == 3) {
            for (const auto& edge : moduleEdges(read(argv[2]))) {
                std::cout << edge << '\n';
            }
            return 0;
        }
        if (mode != "layout") {
            return 2;
        }
        bool failed{};
        for (int i = 2; i < argc; ++i) {
            for (const auto& error : layoutErrors(read(argv[i]))) {
                std::cerr << argv[i] << ':' << error << '\n';
                failed = true;
            }
        }
        return failed ? 1 : 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
