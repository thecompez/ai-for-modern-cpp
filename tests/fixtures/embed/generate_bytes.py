"""Generate a bounded deterministic C++ initializer fragment from a binary input."""
import argparse
from pathlib import Path

MAX_BYTES = 65536


def render(source, destination):
    with source.open("rb") as stream:
        data = stream.read(MAX_BYTES + 1)
    if len(data) > MAX_BYTES:
        raise ValueError("Embedded resource exceeds the fixture's size budget")
    lines = [", ".join(f"0x{byte:02x}" for byte in data[i:i + 16]) + ","
             for i in range(0, len(data), 16)]
    result = "\n".join(lines) + ("\n" if lines else "")
    destination.parent.mkdir(parents=True, exist_ok=True)
    if not destination.exists() or destination.read_text(encoding="ascii") != result:
        with destination.open("w", encoding="ascii", newline="\n") as stream:
            stream.write(result)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("destination", type=Path)
    args = parser.parse_args()
    render(args.source, args.destination)
