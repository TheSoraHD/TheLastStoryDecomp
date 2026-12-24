#!/usr/bin/env python3
"""Configuration of the USA version (SLSEXJ), derived from the PAL one (SLSP01).

Both main.dol have the same sections at the same addresses. The only change of size is one more
instruction in MP::Manager2::Manager2 (0x804D0328): the game code after it is 4 bytes further, up to
the padding before the SDK (0x805BFAC0). So symbols.txt, splits.txt and config.yml are not kept twice:
configure.py -v SLSEXJ calls write_config(), which writes them in build/SLSEXJ/config from the PAL ones.
The differences of the code are in include/game_version.h.
"""
import hashlib
import re
from pathlib import Path

BASE = "SLSP01"
# version: range of the PAL .text that moves, by how much, and the function whose size changes
MOVED = {
    "SLSEXJ": {
        "start": 0x804D13FC,  # end of MP::Manager2::Manager2
        "end": 0x805BFAC0,  # start of the SDK
        "delta": 4,
        "grown": 0x804D0328,  # MP::Manager2::Manager2
    }
}


def write_config(version: str, build_dir: Path) -> Path:
    """Writes config.yml, symbols.txt and splits.txt of `version`; returns the path of config.yml."""
    m = MOVED[version]
    src = Path("config") / BASE
    out = build_dir / version / "config"
    out.mkdir(parents=True, exist_ok=True)
    sha_path = Path("config") / version / "build.sha1"

    # Only when the sources change: dtk rewrites symbols.txt, and writing it again would split the DOL
    # and run configure.py in a loop
    stamp = hashlib.sha1()
    for f in (src / "symbols.txt", src / "splits.txt", src / "config.yml", sha_path, Path(__file__)):
        stamp.update(f.read_bytes())
    stamp_path = out / "stamp"
    if stamp_path.exists() and stamp_path.read_text() == stamp.hexdigest():
        return out / "config.yml"

    def move(a: str) -> str:
        v = int(a, 16)
        return "%08X" % (v + m["delta"] if m["start"] <= v < m["end"] else v)

    symbols = []
    for line in (src / "symbols.txt").read_text(encoding="utf-8").splitlines(True):
        s = re.match(r"(.* = \.text:0x)([0-9A-F]{8})(; // .*)$", line, re.S)
        if s:
            tail = s[3]
            if int(s[2], 16) == m["grown"]:
                tail = re.sub(r"size:0x([0-9A-F]+)", lambda z: "size:0x%X" % (int(z[1], 16) + m["delta"]), tail)
            line = s[1] + move(s[2]) + tail
        symbols.append(line)
    (out / "symbols.txt").write_text("".join(symbols), encoding="utf-8")

    splits = []
    for line in (src / "splits.txt").read_text(encoding="utf-8").splitlines(True):
        if re.match(r"\s+\.text\s", line):
            line = re.sub(r"((?:start|end):0x)([0-9A-F]{8})", lambda z: z[1] + move(z[2]), line)
        splits.append(line)
    (out / "splits.txt").write_text("".join(splits), encoding="utf-8")

    sha = sha_path.read_text().split()[0]
    text = (src / "config.yml").read_text(encoding="utf-8")
    text = re.sub(r"(?m)^object_base: .*$", f"object_base: orig/{version}", text)
    text = re.sub(r"(?m)^hash: .*$", f"hash: {sha}", text)
    for name in ("symbols", "splits"):
        text = re.sub(rf"(?m)^{name}: .*$", f"{name}: {(out / (name + '.txt')).as_posix()}", text)
    text = re.sub(r"(\.text:0x)([0-9A-F]{8})", lambda z: z[1] + move(z[2]), text)
    (out / "config.yml").write_text(text, encoding="utf-8")
    stamp_path.write_text(stamp.hexdigest())
    return out / "config.yml"
