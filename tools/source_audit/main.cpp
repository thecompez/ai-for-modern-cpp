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
    return start == string_view::npos ? string_view{} : text.substr(start, text.find_last_not_of(whitespace) - start + 1);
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

struct Masked final
{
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
            if ((remaining.starts_with("/**") || remaining.starts_with("/*!")) && !remaining.starts_with("/**<") && !remaining.starts_with("/*!<")) {
                result.documentation.emplace_back(i, end);
            }
        } else if (end == i && (source[i] == '"' || source[i] == '\'')) {
            const bool separator = source[i] == '\'' && i > 0 && std::isalnum(static_cast<unsigned char>(source[i - 1]));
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

/** @brief Check ordinary constructor layouts without guessing C++ grammar. */
void appendConstructorLayoutErrors(const string& source, const Masked& masked, std::vector<string>& errors)
{
    constexpr std::size_t columnLimit = 110;
    constexpr std::size_t continuation = 4;
    static const std::regex header{
        R"(^[ \t]*(?:(?:inline|explicit|constexpr|consteval)\s+)*(?:(?:[A-Za-z_]\w*)::)*[A-Za-z_]\w*\s*\([^;{}]*\)\s*(?:noexcept(?:\s*\([^;{}]*\))?)?\s*$)"};
    static const std::regex initializer{R"((?:[A-Za-z_]\w*::)*[A-Za-z_]\w*)"};
    const auto code = string_view{masked.code};
    const auto original = string_view{source};
    const auto skip = [&](std::size_t pos) {
        const auto next = code.find_first_not_of(" \t\r\n", pos);
        return next == string_view::npos ? code.size() : next;
    };
    const auto lineStart = [&](std::size_t pos) {
        const auto last = pos == 0 ? string_view::npos : code.rfind('\n', pos - 1);
        return last == string_view::npos ? 0 : last + 1;
    };
    const auto report = [&](std::size_t colon, string_view why) {
        const auto row = std::count(code.begin(), code.begin() + static_cast<string_view::difference_type>(colon), '\n') + 1;
        errors.push_back(std::to_string(row) + ": SYN-026: " + string{why});
    };
    for (auto colon = code.find(':'); colon != string_view::npos; colon = code.find(':', colon + 1)) {
        if ((colon > 0 && code[colon - 1] == ':') || (colon + 1 < code.size() && code[colon + 1] == ':')) {
            continue;
        }
        const auto start = lineStart(colon);
        auto declaration = code.substr(start, colon - start);
        const bool inlineColon = !trim(declaration).empty();
        if (!inlineColon && start > 0) {
            declaration = code.substr(lineStart(start - 1), start - 1 - lineStart(start - 1));
        }
        if (!matches(declaration, header)) {
            continue;
        }

        std::vector<std::size_t> starts;
        std::vector<std::size_t> ends;
        std::vector<std::size_t> commaPositions;
        std::size_t compactWidth = continuation + 2;
        bool canCompact = true;
        auto at = skip(colon + 1);
        auto previous = colon + 1;
        while (at < code.size()) {
            const auto open = code.find_first_of("({", at);
            if (open == string_view::npos || open == at || !matches(trim(code.substr(at, open - at)), initializer)) {
                break;
            }
            const auto closing = code[open] == '(' ? ')' : '}';
            std::vector<char> delimiters{closing};
            auto pos = open + 1;
            for (; pos < code.size() && !delimiters.empty(); ++pos) {
                switch (code[pos]) {
                case '(':
                    delimiters.push_back(')');
                    break;
                case '{':
                    delimiters.push_back('}');
                    break;
                case '[':
                    delimiters.push_back(']');
                    break;
                default:
                    if (code[pos] == delimiters.back()) delimiters.pop_back();
                    break;
                }
            }
            if (!delimiters.empty()) break;
            starts.push_back(at);
            ends.push_back(pos - 1);
            compactWidth += pos - at + (starts.size() > 1 ? 2 : 0);
            canCompact &= code.substr(at, pos - at).find('\n') == string_view::npos && trim(original.substr(previous, at - previous)).empty();
            const auto end = skip(pos);
            if (end < code.size() && code[end] == '{') {
                const auto headerIndent = declaration.find_first_not_of(' ');
                const auto initializerCol = headerIndent + continuation + 2;
                if (inlineColon || colon - start != headerIndent + continuation || starts.front() != colon + 2) {
                    report(colon, "put the colon and first initializer on the indented continuation");
                } else {
                    const bool multiline = lineStart(starts.front()) != lineStart(pos - 1);
                    const bool fit = canCompact && headerIndent + compactWidth <= columnLimit;
                    if (starts.size() > 1 && canCompact && fit == multiline) {
                        report(colon,
                            fit ? "keep a fitting initializer list on one continuation line" : "expand an initializer list beyond 110 columns");
                    }
                    if (multiline) {
                        for (std::size_t i = 1; i < starts.size(); ++i) {
                            if (lineStart(starts[i]) == lineStart(starts[i - 1]) || starts[i] - lineStart(starts[i]) != initializerCol ||
                                lineStart(commaPositions[i - 1]) != lineStart(ends[i - 1])) {
                                report(colon, "align one initializer per line with trailing commas");
                                break;
                            }
                        }
                    }
                }
                break;
            }
            if (end >= code.size() || code[end] != ',') break;
            commaPositions.push_back(end);
            canCompact &= trim(original.substr(pos, end - pos)).empty();
            previous = end + 1;
            at = skip(previous);
        }
    }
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
                fileHeader |= original[n].find("@file") != string_view::npos || original[n].find("\\file") != string_view::npos;
            }
            if (fileHeader) {
                break;
            }
            start = first;
        }
        while (start > 0 && (trim(original[start - 1]).starts_with("///") || trim(original[start - 1]).starts_with("//!"))) {
            --start;
        }
        if (start > 0 && trim(original[start - 1]).starts_with("// clang-format off:")) {
            --start;
        }
        if (start > 0 && !trim(original[start - 1]).empty()) {
            report(start, rule, "expected blank line before independent declaration");
        }
    };
    for (const auto& [start, end] : masked.documentation) {
        const auto text = string_view{source}.substr(start, end - start);
        if (text.find("@file") != string_view::npos || text.find("\\file") != string_view::npos ||
            (text.find("@brief") == string_view::npos && text.find("\\brief") == string_view::npos)) {
            continue;
        }
        const auto suffix = source.substr(end);
        static const std::regex detached{R"(^[ \t]*\r?\n[ \t]*\r?\n)"};
        if (std::regex_search(suffix, detached)) {
            const auto following = trim(suffix);
            if (!following.empty() && !following.starts_with("//") && !following.starts_with("/*") && !following.starts_with("}") &&
                !following.starts_with("#")) {
                report(static_cast<std::size_t>(std::count(source.begin(), source.begin() + static_cast<string::difference_type>(end), '\n')),
                    "SYN-028", "Doxygen block must remain attached");
            }
        }
    }
    enum class Kind { Other, Module, Include, Import, Namespace };
    static const std::regex module{R"((export\s+)?module(\s+[^;]+)?\s*;)"};
    static const std::regex imports{R"((export\s+)?import\s+.*;)"};
    static const std::regex includes{R"(#\s*include\b.*)"};
    static const std::regex namespc{R"((export\s+)?(inline\s+)?namespace\b[^;{]*\{.*)"};
    static const std::regex enumHeader{R"((?:export\s+)?enum\s+class\s+\w+(?:\s*:\s*[\w: ]+)?\s*(?:\{[^}]*)?)"};
    static const std::regex alias{R"((?:export\s+)?using\s+\w+\s*=.*;)"};
    static const std::regex constant{R"((?:(?:export|inline|static)\s+)*(?:constexpr|const)\s+[^();=]+\s*=.*;)"};
    static const std::regex literalCase{R"(\b(?:0X[[:xdigit:]]|0B[01]|0x[0-9A-F']*[a-f]))"};
    static const std::regex inferredNumericLiteral{
        R"(^\s*(?:(?:const|constexpr|constinit)\s+)*auto\s+[A-Za-z_]\w*\s*(?:=\s*|\{\s*)[+-]?(?:0[xX][[:xdigit:]']+[uUlLzZ]*|0[bB][01']+[uUlLzZ]*|(?:[0-9][0-9']*(?:\.[0-9']*)?|\.[0-9][0-9']*)(?:[eE][+-]?[0-9']+)?[fFlLuUzZ]*)\s*;?\s*$)"};
    const auto related = [](string_view left, string_view right) {
        return (matches(left, alias) && matches(right, alias)) || (matches(left, constant) && matches(right, constant));
    };
    std::vector<bool> scope;
    bool inEnum{};
    auto assignmentColumn = string_view::npos;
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
        if (std::regex_search(current.begin(), current.end(), literalCase)) {
            report(i, "SYN-033", "use lowercase base prefixes and uppercase hexadecimal digits");
        }
        if (matches(current, inferredNumericLiteral)) {
            report(i, "SYN-034", "declare the intended type instead of deducing it from a bare numeric literal");
        }
        // Restrict entry checks to ordinary enumerators. Complex expressions need semantic review.
        if (inEnum) {
            if (current.starts_with("}") || current.find_first_of("#({[") != string_view::npos) {
                inEnum = false;
            } else {
                const auto comma = current.find(',');
                if (!current.ends_with(",") || (comma != current.size() - 1 && current.find('>') == string_view::npos)) {
                    report(i, "SYN-026", "use one enumerator per line with a trailing comma");
                }
                const auto column = code[i].find('=');
                if (column != string_view::npos && assignmentColumn != string_view::npos && !trim(code[i - 1]).empty() && column != assignmentColumn) {
                    report(i, "SYN-025", "align explicit enumerator assignments within each group");
                }
                assignmentColumn = column;
            }
        } else if (current == "{" && i > 0 && matches(trim(code[i - 1]), enumHeader)) {
            inEnum = true;
            assignmentColumn = string_view::npos;
        } else if (current.find('{') != string_view::npos && matches(current, enumHeader)) {
            report(i, "SYN-026", "place the multiline enum brace on its own line");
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
            } else if (kind == Kind::Module && (previous == Kind::Module || (i > 0 && previous == Kind::Other && scope.empty()))) {
                gap(i, "SYN-027");
            } else if (previous == Kind::Namespace && !current.starts_with("}")) {
                gap(i, "SYN-024");
            } else if (previousEnd && !current.starts_with("}") && !current.starts_with(";") && !current.starts_with("#") &&
                       !(previousAssertion && current.starts_with("static_assert("))) {
                if (i > 0 && related(trim(code[i - 1]), current)) {
                    if (code[i - 1].find('=') != code[i].find('=')) {
                        report(i, "SYN-025", "align related declarations or separate independent groups");
                    }
                } else {
                    gap(i, "SYN-024");
                }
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
        previousEnd = kind == Kind::Other && !current.starts_with("#") && std::ranges::all_of(scope, [](bool ns) {
            return ns;
        }) && (current.ends_with(";") || (current.ends_with("}") && closed));
        previousAssertion = current.starts_with("static_assert(");
    }
    appendConstructorLayoutErrors(source, masked, errors);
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
    require(layoutErrors("enum class State { Idle, Busy };\n").empty());
    require(layoutErrors("enum class Op\n{\n    A    = 0x0A,\n    Long = 0x0B,\n\n    B = 0x10,\n};\n").empty());
    require(!layoutErrors("enum class Op {\n    A,\n};\n").empty());
    require(!layoutErrors("enum class Op\n{\n    A, B,\n};\n").empty());
    require(!layoutErrors("enum class Op\n{\n    A\n};\n").empty());
    require(!layoutErrors("enum class Op\n{\n    A = 1,\n    Long = 2,\n};\n").empty());
    require(layoutErrors("using i8  = std::int8_t;\nusing i16 = std::int16_t;\n\nconstexpr int a  = 1;\nconstexpr int bb = 2;\n").empty());
    require(!layoutErrors("using i8 = std::int8_t;\nusing i16 = std::int16_t;\n").empty());
    require(!layoutErrors("constexpr int a = 1;\nconstexpr int bb = 2;\n").empty());
    require(!layoutErrors("auto value = 0xAA'bb;\n").empty());
    require(!layoutErrors("enum class Op\n{\n    A = 1U << 0, B = 1U << 1,\n};\n").empty());
    require(layoutErrors("using A = int;\n\n// clang-format off: group\nusing B = int;\n// clang-format on\n").empty());
    require(!layoutErrors("auto value = 0B10;\n").empty());
    require(!layoutErrors("auto value = 0XAA;\n").empty());
    require(!layoutErrors("auto failureCount = 0;\n").empty());
    require(!layoutErrors("const auto maxRetryCount = 3U;\n").empty());
    require(layoutErrors("std::size_t failureCount{};\n").empty());
    require(layoutErrors("const auto targetCount = targets.size();\n").empty());
    require(layoutErrors("unsigned int value = 0xAA'BB; // 0xab\n\nconst char* s = \"0B00\";\n").empty());
    require(layoutErrors("module;\n\n#include <x>\n\nexport module test;\n\nimport other;\n\n"
                         "export namespace test {\n\nstruct A {};\n\nusing B = A;\n\n}\n")
                .empty());
    require(!layoutErrors("/*! @file test.cppm */\nmodule;\n").empty());
    require(layoutErrors("module;\n#include <x>\nexport module test;\nimport other;\n"
                         "export namespace test {\n}\n")
                .size() >= 4);
    require(layoutErrors("namespace test {\n\nstruct A {};\n/*! @brief Second. */\n"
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
    require(layoutErrors(
        "Arena::Checkpoint::Checkpoint(Arena& arena) noexcept\n    : m_owner(&arena),\n      m_block(arena.m_block),\n      m_remaining(arena.m_remaining),\n      m_used(arena.m_used),\n      m_id(++arena.m_sequence),\n      m_parent(arena.m_top)\n{\n}\n")
                .empty());
    require(layoutErrors("Arena::Checkpoint::Checkpoint(Arena& arena) noexcept\n    : m_owner(&arena), m_block(arena.m_block)\n{\n}\n").empty());
    require(!layoutErrors(
        "Arena::Checkpoint::Checkpoint(Arena& arena) noexcept\n    : m_owner(&arena), m_block(arena.m_block), m_remaining(arena.m_remaining), m_used(arena.m_used), m_id(++arena.m_sequence), m_parent(arena.m_top)\n{\n}\n")
                 .empty());
    require(!layoutErrors(
        "Arena::Checkpoint::Checkpoint(Arena& arena) noexcept\n    : m_owner(&arena), m_block(arena.m_block),\n      m_remaining(arena.m_remaining), m_used(arena.m_used),\n      m_id(++arena.m_sequence), m_parent(arena.m_top)\n{\n}\n")
                 .empty());
    require(!layoutErrors("Type::Type() : m_first(1), m_second(2)\n{\n}\n").empty());
    require(layoutErrors("Type::Type()\n    : Base(), m_value(makeValue(1, 2))\n{\n}\n").empty());
    require(moduleEdges(
                "export module example.a;\n// import example.bad;\n"
                "auto s = R\"q(\nimport example.bad;\n)q\";\nimport example.b;\n") == std::vector<string>{"module=example.a", "import=example.b"});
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
