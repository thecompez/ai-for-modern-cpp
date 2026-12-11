module;

#include <filesystem>
#include <map>
#include <set>
#include <string>
#include <vector>

export module aimcpp.policy;

export namespace aimcpp::policy {

struct Rule final {
    std::string id;
    std::string source;
    std::string text;
    std::set<std::string> guides;
    std::set<std::string> verification;
};

using Rules = std::map<std::string, Rule>;

using Selection = std::set<std::string>;

/** @brief Read canonical rules and validated routing metadata from a local authority. */
[[nodiscard]] auto load(const std::filesystem::path& root, bool requireRoutes = true) -> Rules;

/** @brief Resolve explicit rule, inclusive range, family, or named profile selectors. */
[[nodiscard]] auto select(
    const Rules& rules,
    const std::filesystem::path& root,
    const std::vector<std::string>& selectors) -> Selection;

/** @brief Render the selected canonical rules as JSON without duplicating stored policy text. */
[[nodiscard]] auto registryJson(const Rules& rules, const Selection& selected) -> std::string;

/** @brief Render a machine-readable context plan and deduplicated input byte counts. */
[[nodiscard]] auto contextJson(
    const Rules& rules,
    const Selection& selected,
    const std::filesystem::path& root) -> std::string;

/** @brief Compare rule text and routing metadata between independently reviewed checkouts. */
[[nodiscard]] auto difference(const Rules& before, const Rules& after) -> std::string;

/** @brief Compare routed guides, bootstrap and profiles between local revisions. */
[[nodiscard]] auto contextDifference(
    const Rules& before,
    const Rules& after,
    const std::filesystem::path& beforeRoot,
    const std::filesystem::path& afterRoot) -> std::string;

}
