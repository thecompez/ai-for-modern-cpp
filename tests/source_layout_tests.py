"""Regression tests for the supplemental source layout checker."""
import importlib.util
import subprocess
import unittest
from pathlib import Path

SCRIPT = Path(__file__).resolve().parents[1] / "scripts" / "check-format.py"
SPEC = importlib.util.spec_from_file_location("source_layout", SCRIPT)
CHECKER = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(CHECKER)


class SourceLayoutTests(unittest.TestCase):
    def test_good_module(self):
        source = """/*! @file example.cppm */

module;

#include <string_view>

/*! @brief Example module. */
export module example;

import other;

/*! @brief Public API. */
export namespace example {

/*! @brief Marker. */
struct Marker final {};

/*! @brief Input. */
struct Input final {
    std::string_view key{};
    unsigned version{};
};

using Request = Input;

[[nodiscard]] bool execute(const Request& request);

}
"""
        self.assertEqual(CHECKER.layout_errors(source), [])

    def test_file_header_gap(self):
        source = "/*! @file test.cppm */\nmodule;\n"
        self.assertTrue(any("SYN-027" in item for item in CHECKER.layout_errors(source)))

    def test_formatter_expands_compressed_type(self):
        source = "struct Query final {int key;unsigned version;};\nusing Request=Query;\n"
        formatted = subprocess.check_output(
            ["clang-format-18", "--style=file", f"--assume-filename={CHECKER.ROOT / 'example.cppm'}"],
            input=source, text=True,
        )
        self.assertIn("struct Query final {\n    int key;\n    unsigned version;\n};", formatted)
        self.assertIn("using Request = Query;", formatted)

    def test_bad_module_sections(self):
        source = """module;
#include <string_view>
export module example;
import other;
export namespace example {
}
"""
        self.assertGreaterEqual(
            sum("SYN-027" in item for item in CHECKER.layout_errors(source)), 4
        )

    def test_independent_types_and_alias(self):
        source = """namespace example {

struct A {};
/*! @brief Second. */
struct B {};
using C = B;
}
"""
        self.assertEqual(
            sum("SYN-024" in item for item in CHECKER.layout_errors(source)), 2
        )

    def test_independent_functions(self):
        source = "namespace example {\n\nvoid first();\nbool second();\n\n}\n"
        self.assertEqual(
            sum("SYN-024" in item for item in CHECKER.layout_errors(source)), 1
        )

    def test_members_stay_together(self):
        source = """struct A {
    int a{};
    int b{};
    using Type = int;
};
"""
        self.assertEqual(CHECKER.layout_errors(source), [])

    def test_raw_strings_and_comments(self):
        source = '''const auto text = R"tag(
namespace example {
struct A {};
struct B {};
}
)tag";

/* struct A {}; struct B {}; */
struct C {};
'''
        self.assertEqual(CHECKER.layout_errors(source), [])

    def test_detached_documentation(self):
        source = "/*! @brief Input. */\n\nstruct Input {};\n"
        self.assertTrue(any("SYN-028" in item for item in CHECKER.layout_errors(source)))
        self.assertEqual(CHECKER.layout_errors("/*! @file test.cppm */\n\nmodule;\n"), [])

    def test_whitespace(self):
        self.assertTrue(CHECKER.layout_errors("int a; \n\n\n\tint b;\n"))


if __name__ == "__main__":
    unittest.main()
