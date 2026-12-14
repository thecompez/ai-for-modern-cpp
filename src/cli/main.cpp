#include <exception>
#include <filesystem>
#include <print>
#include <string>
#include <vector>

import aimcpp.policy;

namespace {

using namespace aimcpp::policy;

auto usage() -> void
{
    std::println("aimcpp [--root PATH] doctor | policy list | policy explain ID | "
                 "policy select SELECTOR... | policy registry | policy diff OLD_ROOT | "
                 "context SELECTOR... | audit SELECTOR...");
}

auto run(std::filesystem::path root, std::vector<std::string> args) -> int
{
    if (args.size() >= 2 && args[0] == "--root") {
        root = args[1];
        args.erase(args.begin(), args.begin() + 2);
    }
    if (args.empty() || args[0] == "--help") {
        usage();
        return args.empty() ? 2 : 0;
    }

    const auto rules = load(root);
    if (args == std::vector<std::string>{"doctor"}) {
        for (const auto* name :
             {"@Minimal",
              "@ModernCpp",
              "@HighPerformance",
              "@MemorySafe",
              "@QtQuick",
              "@Embedded",
              "@Production",
              "@SafetyCritical"}) {
            (void)select(rules, root, {name});
        }
        for (const auto& entry : std::filesystem::directory_iterator{root / "profiles"}) {
            if (entry.path().extension() == ".profile") {
                (void)select(rules, root, {"@" + entry.path().stem().string()});
            }
        }
        std::println(
            "Registry and profiles checked: {} rules. Source compliance NOT VERIFIED.",
            rules.size());
        return 0;
    }
    if (args.size() >= 2 && args[0] == "policy") {
        if (args.size() == 2 && (args[1] == "list" || args[1] == "registry")) {
            Selection all;
            for (const auto& [id, rule] : rules) {
                all.insert(id);
                if (args[1] == "list") {
                    std::println("{} {}", id, rule.source);
                }
            }
            if (args[1] == "registry") {
                std::print("{}", registryJson(rules, all));
            }
            return 0;
        }
        if (args.size() == 3 && args[1] == "diff") {
            const auto oldRules = load(args[2], false);
            std::print(
                "{}{}",
                difference(oldRules, rules),
                contextDifference(oldRules, rules, args[2], root));
            return 0;
        }
        if (args.size() == 3 && args[1] == "explain" && rules.contains(args[2])) {
            std::print("{}", registryJson(rules, {args[2]}));
            return 0;
        }
        if (args.size() >= 3 && args[1] == "select") {
            std::print(
                "{}", registryJson(rules, select(rules, root, {args.begin() + 2, args.end()})));
            return 0;
        }
    }
    if (args.size() >= 2 && (args[0] == "context" || args[0] == "audit")) {
        auto requested = std::vector<std::string>{args.begin() + 1, args.end()};
        requested.insert(
            requested.end(),
            {"KNO",
             "INI",
             "SCP",
             "EFF",
             "EXE",
             "RDM",
             "TST",
             "VER",
             "DOC",
             "SEC",
             "CHG",
             "REP",
             "GOV"});
        // Older pinned authorities predate execution intensity.
        if (rules.contains("PRF-001")) {
            requested.emplace_back("PRF");
        }
        std::print("{}", contextJson(rules, select(rules, root, requested), root));
        return 0;
    }

    usage();
    return 2;
}

}

auto main(int argc, char** argv) -> int
{
    try {
        return run(std::filesystem::current_path(), {argv + 1, argv + argc});
    } catch (const std::exception& error) {
        std::println(stderr, "aimcpp: {}", error.what());
        return 1;
    }
}
