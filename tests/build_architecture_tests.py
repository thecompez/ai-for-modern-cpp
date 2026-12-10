"""Reject forbidden and missing evidence in actual-graph parser."""
import importlib.util
import json
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location("graph", ROOT / "scripts/check-build-architecture.py")
graph = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(graph)


class BuildGraphTests(unittest.TestCase):
    def test_forbidden(self):
        errors = graph.compare({"domain": {"adapter"}}, {"domain": [], "adapter": []}, "graph")
        self.assertIn("graph: forbidden edge domain -> adapter", errors)
        self.assertIn("graph: missing evidence for adapter", errors)

    def test_valid(self):
        self.assertEqual(graph.compare({"a": {"b"}, "b": set()}, {"a": ["b"], "b": []}, "graph"), [])

    def test_cycle_even_when_allowed(self):
        self.assertIn("graph: cycle involving a", graph.compare(
            {"a": {"b"}, "b": {"a"}}, {"a": ["b"], "b": ["a"]}, "graph"))

    def test_missing_scan(self):
        with tempfile.TemporaryDirectory() as tmp:
            with self.assertRaises(ValueError):
                graph.scanner_graph(Path(tmp), {"target": "example.domain"})

    def test_compiler_evidence_overrides_lexical_assumption(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            directory = root / "CMakeFiles/target.dir"
            directory.mkdir(parents=True)
            scan = {"version": 1, "rules": [{"provides": [{"logical-name": "example.domain"}],
                    "requires": [{"logical-name": "example.adapter"}]}]}
            (directory / "module.o.ddi").write_text(json.dumps(scan))
            observed = graph.scanner_graph(root, {"target": "example.domain"})
            self.assertIn("scan: forbidden edge example.domain -> example.adapter",
                          graph.compare(observed, {"example.domain": []}, "scan"))

    def test_missing_codemodel(self):
        with tempfile.TemporaryDirectory() as tmp:
            with self.assertRaises(ValueError):
                graph.codemodel_graph(Path(tmp), {"target": []}, None)


if __name__ == "__main__":
    unittest.main()
