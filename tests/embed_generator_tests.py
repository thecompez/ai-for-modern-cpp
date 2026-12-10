"""Verify bounded, deterministic resource generation and replacement."""
import importlib.util
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SPEC = importlib.util.spec_from_file_location(
    "generator", ROOT / "tests/fixtures/embed/generate_bytes.py")
generator = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(generator)


class GeneratorTests(unittest.TestCase):
    def test_binary_and_replacement(self):
        with tempfile.TemporaryDirectory() as tmp:
            source, destination = Path(tmp) / "data.bin", Path(tmp) / "data.inc"
            source.write_bytes(bytes(range(256)))
            generator.render(source, destination)
            text = destination.read_text()
            self.assertEqual(bytes(int(x, 16) for x in text.replace("\n", "").split(",") if x.strip()),
                             bytes(range(256)))
            mtime = destination.stat().st_mtime_ns
            generator.render(source, destination)
            self.assertEqual(destination.stat().st_mtime_ns, mtime)
            source.write_bytes(b"\x00\xff")
            generator.render(source, destination)
            self.assertEqual(destination.read_text(), "0x00, 0xff,\n")

    def test_empty(self):
        with tempfile.TemporaryDirectory() as tmp:
            source, destination = Path(tmp) / "empty.bin", Path(tmp) / "data.inc"
            source.write_bytes(b"")
            generator.render(source, destination)
            self.assertEqual(destination.read_bytes(), b"")

    def test_over_budget_preserves_previous_output(self):
        with tempfile.TemporaryDirectory() as tmp:
            source, destination = Path(tmp) / "large.bin", Path(tmp) / "data.inc"
            source.write_bytes(b"x" * (generator.MAX_BYTES + 1))
            destination.write_text("previous")
            with self.assertRaises(ValueError):
                generator.render(source, destination)
            self.assertEqual(destination.read_text(), "previous")


if __name__ == "__main__":
    unittest.main()
