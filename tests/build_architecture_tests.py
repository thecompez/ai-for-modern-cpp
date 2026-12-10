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

    def test_toolchain_edge_is_explicit(self):
        allowed = {"domain": ["@cmake_cxx_std@synth_0"]}
        self.assertEqual(graph.compare(
            {"domain": {"@cmake_cxx_std@synth_0"}}, allowed, "graph"), [])
        self.assertEqual(graph.compare({"domain": set()}, allowed, "graph"), [])
        self.assertIn("graph: forbidden edge domain -> @unexpected@synth_0",
                      graph.compare({"domain": {"@unexpected@synth_0"}}, allowed, "graph"))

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
            scan = {"version": 1, "revision": 0, "rules": [{"provides": [{"logical-name": "example.domain"}],
                    "requires": [{"logical-name": "example.adapter"}]}]}
            (directory / "module.o.ddi").write_text(json.dumps(scan))
            observed = graph.scanner_graph(root, {"target": "example.domain"})
            self.assertIn("scan: forbidden edge example.domain -> example.adapter",
                          graph.compare(observed, {"example.domain": []}, "scan"))

    def test_gcc_and_clang_scan_versions(self):
        for version in (0, 1):
            with self.subTest(version=version), tempfile.TemporaryDirectory() as tmp:
                root = Path(tmp)
                directory = root / "CMakeFiles/target.dir"
                directory.mkdir(parents=True)
                scan = {"version": version, "revision": 0, "rules": [{
                    "primary-output": "application.o",
                    "provides": [{"logical-name": "example.application", "is-interface": True}],
                    "requires": [{"logical-name": "example.domain"}],
                }]}
                (directory / "application.ddi").write_text(json.dumps(scan))
                observed = graph.scanner_graph(root, {"target": "example.application"})
                self.assertEqual(observed, {"example.application": {"example.domain"}})

    def test_reject_unknown_or_malformed_scan_versions(self):
        for version, revision in ((2, 0), (0, 1), (True, 0), (1, None)):
            with self.subTest(version=version, revision=revision), tempfile.TemporaryDirectory() as tmp:
                root = Path(tmp)
                directory = root / "CMakeFiles/target.dir"
                directory.mkdir(parents=True)
                scan = {"version": version, "revision": revision, "rules": [{
                    "provides": [{"logical-name": "example.domain"}]}]}
                (directory / "domain.ddi").write_text(json.dumps(scan))
                with self.assertRaises(ValueError):
                    graph.scanner_graph(root, {"target": "example.domain"})

    def test_missing_codemodel(self):
        with tempfile.TemporaryDirectory() as tmp:
            with self.assertRaises(ValueError):
                graph.codemodel_graph(Path(tmp), {"target": []}, None)


if __name__ == "__main__":
    unittest.main()
