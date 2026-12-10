"""Test harness mechanics with synthetic answers, not model quality."""
import importlib.util
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location("agent_eval", ROOT / "scripts/agent-eval.py")
harness = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(harness)


class EvalTests(unittest.TestCase):
    def test_pair_and_review(self):
        with tempfile.TemporaryDirectory() as tmp:
            directory = Path(tmp) / "experiment"
            harness.prepare(directory, "SYNTHETIC TEST", "test-revision")
            manifest = harness.read(directory / "manifest.json")
            self.assertEqual(len(manifest["runs"]), 8)
            self.assertEqual(harness.summarize(directory, [])["recorded"], 0)
            pair = [r for r in manifest["runs"] if r["case"] == "architecture-selection"]
            for run in pair:
                harness.record(directory, run["id"], "synthetic fixture answer", "unit test")
            responses = harness.blind(directory)
            self.assertTrue(all("condition" not in r for r in responses))
            reviews = [{"id": r["id"], "response_sha256": r["response_sha256"], "reviewer": "fixture",
                        "criteria": {c["id"]: {"pass": False, "evidence": "synthetic failure"}
                                     for c in r["criteria"]}} for r in responses]
            report = harness.summarize(directory, reviews)
            self.assertEqual(report["reviewed"], 2)
            self.assertEqual(report["pairs"][0]["delta"], 0)
            self.assertTrue(report["pairs"][0]["baseline"]["critical_failures"])
            self.assertIsNone(report["pairs"][1]["delta"])
            with self.assertRaises(ValueError):
                harness.summarize(directory, reviews + reviews)

    def test_tampered_prompt(self):
        with tempfile.TemporaryDirectory() as tmp:
            directory = Path(tmp) / "experiment"
            harness.prepare(directory, "SYNTHETIC TEST", "test-revision")
            token = harness.read(directory / "manifest.json")["runs"][0]["id"]
            (directory / f"{token}.prompt.txt").write_text("tampered")
            with self.assertRaises(ValueError):
                harness.record(directory, token, "answer", "unit test")

    def test_external_runner_protocol(self):
        with tempfile.TemporaryDirectory() as tmp:
            directory = Path(tmp) / "experiment"
            harness.prepare(directory, "SYNTHETIC TEST", "test-revision")
            token = harness.read(directory / "manifest.json")["runs"][0]["id"]
            harness.run_external(directory, token, [sys.executable, "-c",
                "import sys; sys.stdin.read(); print('synthetic response')"], 10, "synthetic runner")
            self.assertEqual(len(harness.blind(directory)), 1)


if __name__ == "__main__":
    unittest.main()
