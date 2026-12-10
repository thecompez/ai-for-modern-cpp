"""Prove the gate rejects a real built import and target dependency."""
import json
import subprocess
import sys
import tempfile
from pathlib import Path

manifest, build, config = sys.argv[1:]
source = Path(manifest)
policy = json.loads(source.read_text())
checker = Path(__file__).resolve().parents[1] / "scripts/check-build-architecture.py"
policy["targets"]["aimcpp_architecture_application"] = [
    target for target in policy["targets"]["aimcpp_architecture_application"]
    if target != "aimcpp_architecture_domain"
]
policy["modules"]["example.application"] = []
with tempfile.TemporaryDirectory() as directory:
    forbidden = Path(directory) / "forbidden.json"
    forbidden.write_text(json.dumps(policy))
    result = subprocess.run([sys.executable, str(checker), str(forbidden), build,
                             "--config", config], text=True, capture_output=True, timeout=30)
    expected = [
        "codemodel: forbidden edge aimcpp_architecture_application -> aimcpp_architecture_domain",
        "compiler scan: forbidden edge example.application -> example.domain",
    ]
    if result.returncode != 1 or not all(line in result.stdout for line in expected):
        raise SystemExit(f"Expected both actual-graph violations; got {result.returncode}\n{result.stdout}\n{result.stderr}")
    print("Actual target and compiler import violations correctly rejected.")
