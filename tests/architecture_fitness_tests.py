import importlib.util
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location("fitness", ROOT / "scripts/check-architecture.py")
fitness = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(fitness)


class FitnessTests(unittest.TestCase):
    def test_valid(self):
        self.assertEqual(fitness.validate({"a": {"b"}, "b": set()}, {"a": ["b"], "b": []}), [])

    def test_forbidden(self):
        self.assertTrue(any("forbidden edge" in e for e in fitness.validate(
            {"a": {"b"}, "b": set()}, {"a": [], "b": []})))

    def test_cycle(self):
        self.assertTrue(any("cycle" in e for e in fitness.validate(
            {"a": {"b"}, "b": {"a"}}, {"a": ["b"], "b": ["a"]})))

    def test_observed_import(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "a.cppm").write_text("export module demo.a;\nimport demo.b;\n")
            (root / "b.cppm").write_text("export module demo.b;\n")
            errors = fitness.inspect(root, {"prefix": "demo.", "sources": ["*.cppm"],
                "modules": {"demo.a": [], "demo.b": []}})
            self.assertTrue(any("forbidden edge" in e for e in errors))

    def test_missing_owner(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "a.cppm").write_text("export module demo.a;\n")
            self.assertTrue(fitness.inspect(root, {"prefix": "demo.", "sources": ["*.cppm"],
                "modules": {"demo.a": [], "demo.b": []}}))


if __name__ == "__main__":
    unittest.main()
