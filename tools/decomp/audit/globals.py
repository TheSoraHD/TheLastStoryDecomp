#!/usr/bin/env python3
"""globals.py [unit...]: named globals that only one side reads or writes, per function below 100 %.

objdiff marks a load of the wrong global (`lbl_8087F430` for `lbl_8087F8A0`, the
wrong singleton or table) as a relocation mismatch, mixed with the register noise
of a NONMATCHING function.  This compares the multiset of named data symbols in the
operands (sda21, @ha/@l pairs counted once, `bl` targets excluded) and prints the
functions where both sides have a name the other lacks.  Local labels (`@N`,
`@stringBase0`, `@LOCAL@`) are skipped: their numbering differs.
"""
import json, os, re, subprocess, sys
from collections import Counter

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
os.chdir(ROOT)
SYM = re.compile(r"(?:^|[\s,(])([^\s,(]+)@(sda21|ha|l|h)\b")


def units():
    if len(sys.argv) > 1:
        return sys.argv[1:]
    cfg = json.load(open("objdiff.json"))
    return [u["name"][5:] for u in cfg["units"] if u["name"].startswith("main/")]


def fmt(row):
    ins = row.get("instruction")
    return ins.get("formatted", "") if isinstance(ins, dict) else ""


def names(rows):
    out = Counter()
    for r in rows:
        t = fmt(r)
        if not t or t.startswith("bl ") or t.startswith("b "):
            continue
        t = t.strip().partition(" ")[2]
        for m in SYM.finditer(t):
            name, kind = m.group(1).strip(), m.group(2)
            if kind == "ha" or name.startswith("@") or "@" in name or name.startswith("..."):
                continue
            out[name] += 1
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
        a, b = names(s["instructions"]), names(r["instructions"])
        oa, ob = set(a) - set(b), set(b) - set(a)
        if oa and ob:
            print("%s\t%s\torig-only %s\tours-only %s" % (u, s["name"], " ".join(sorted(oa)), " ".join(sorted(ob))))
