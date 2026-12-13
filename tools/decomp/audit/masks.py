#!/usr/bin/env python3
"""masks.py [unit...]: bit masks and shifts that only one side uses, per function below 100 %.

imms.py covers li/cmpwi/andi.; this one covers the rotate-and-mask family
(rlwinm, rlwimi, clrlwi, extrwi, insrwi, slwi, srwi, srawi, clrlslwi, ...), which
is where a wrong bit of a flag word or a wrong bitfield shows up.  The key is the
mnemonic plus the non-register operands; registers are ignored.  Prints
  unit  function  orig-only {keys}  ours-only {keys}
when both sides have keys the other lacks (a pure surplus is usually an inline
copy or a different form).
"""
import json, os, re, subprocess, sys
from collections import Counter

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
os.chdir(ROOT)
MN = {"rlwinm", "rlwinm.", "rlwimi", "rlwimi.", "clrlwi", "clrlwi.", "clrrwi", "extrwi", "extrwi.", "extlwi",
      "insrwi", "inslwi", "slwi", "slwi.", "srwi", "srwi.", "srawi", "srawi.", "rotlwi", "clrlslwi", "rotrwi",
      "andis.", "oris", "xoris", "xori"}
REG = re.compile(r"^(r\d+|cr\d)$")


def units():
    if len(sys.argv) > 1:
        return sys.argv[1:]
    cfg = json.load(open("objdiff.json"))
    return [u["name"][5:] for u in cfg["units"] if u["name"].startswith("main/")]


def fmt(row):
    ins = row.get("instruction")
    return ins.get("formatted", "") if isinstance(ins, dict) else ""


def keys(rows):
    out = Counter()
    for r in rows:
        t = fmt(r).split(None, 1)
        if not t or t[0] not in MN:
            continue
        ops = [o.strip() for o in (t[1] if len(t) > 1 else "").split(",")]
        imm = [o for o in ops if o and not REG.match(o)]
        if t[0] == "xoris" and imm == ["0x8000"]:
            continue  # int -> float conversion
        out[t[0].rstrip(".") + " " + ",".join(imm)] += 1
    return out


for u in units():
    p = subprocess.run(["build/tools/objdiff-cli", "diff", "-p", ".", "-u", "main/" + u, "-o", "-",
                        "--format", "json"], capture_output=True, text=True)
    try:
        d = json.loads(p.stdout)
    except ValueError:
        continue
    right = {s["name"]: s for s in d.get("right", {}).get("symbols", [])}
    for s in d.get("left", {}).get("symbols", []):
        r = right.get(s["name"])
        if r is None or not s.get("instructions") or not r.get("instructions"):
            continue
        a, b = keys(s["instructions"]), keys(r["instructions"])
        oa, ob = a - b, b - a
        if oa and ob:
            print("%s\t%s\torig-only %s\tours-only %s" % (u, s["name"], "; ".join(sorted(oa.elements())),
                                                          "; ".join(sorted(ob.elements()))))
