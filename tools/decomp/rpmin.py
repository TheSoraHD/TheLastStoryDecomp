#!/usr/bin/env python3
"""rpmin.py <unit> <symbol> <diff> [--target N]: minimises a regperm diff (permuta-20261207).

Line-level delta debugging: the changes of the diff (difflib opcodes between the source and the patched source)
are reverted one at a time, in several passes, and a revert is kept when the function still has at most N
differing instructions (normalised as regperm: default the score of the full diff). Prints the minimal diff.
The source is restored at the end."""
import sys, os, subprocess, difflib
HERE = os.path.dirname(os.path.abspath(__file__))
root = os.path.abspath(os.path.join(HERE, "..", ".."))
os.chdir(root)
args = sys.argv[1:]
target = None
if "--target" in args:
    i = args.index("--target"); target = int(args[i + 1]); del args[i:i + 2]
unit, sym, dfile = args[:3]
src = "src/%s.cpp" % unit
orig = open(src, encoding="latin-1").read()
r = subprocess.run(["patch", "-p1", "--dry-run", "-o", "/tmp/rpmin_new.cpp", src, dfile], capture_output=True, text=True)
subprocess.run(["patch", "-p1", "-s", "-o", "/tmp/rpmin_new.cpp", src, dfile], capture_output=True, text=True)
new = open("/tmp/rpmin_new.cpp", encoding="latin-1").read()
sys.argv = ["regperm.py", unit, sym]
g = {"__file__": os.path.join(HERE, "regperm.py"), "__name__": "rpmin"}
code = open(os.path.join(HERE, "regperm.py")).read()
code = code[:code.index("random.seed(seed)")]
exec(compile(code, "regperm.py", "exec"), g)
g["base_done"] = True  # score with valscore (content of the relocations)
os.chdir(root)
A = orig.split("\n"); B = new.split("\n")
ops = []
for op in difflib.SequenceMatcher(None, A, B, autojunk=False).get_opcodes():
    tag, i1, i2, j1, j2 = op
    if tag == "equal":
        continue
    # one change per line (a replaced block is split into line pairs, the rest inserted/deleted at its end)
    n = max(i2 - i1, j2 - j1)
    for k in range(n):
        a0, a1 = min(i1 + k, i2), min(i1 + k + 1, i2)
        b0, b1 = min(j1 + k, j2), min(j1 + k + 1, j2)
        ops.append(("replace", a0, a1, b0, b1))
def build(keep):
    out = []; ia = 0
    for k, (tag, i1, i2, j1, j2) in enumerate(ops):
        out += A[ia:i1]
        out += B[j1:j2] if keep[k] else A[i1:i2]
        ia = i2
    out += A[ia:]
    return "\n".join(out)
keep = [True] * len(ops)
full = g["score"](build(keep))
print("full", full, "changes", len(ops), flush=True)
if full is None:
    raise SystemExit("the diff does not compile")
lim = target if target is not None else full[0]
changed = True
while changed:
    changed = False
    for k in range(len(ops)):
        if not keep[k]:
            continue
        keep[k] = False
        s = g["score"](build(keep))
        if s is not None and s[0] <= lim:
            changed = True; print("  drop", k, s, flush=True)
        else:
            keep[k] = True
# pairs: a change that alone cannot go may go together with another one (MapPartsArea vf14)
changed = True
while changed:
    changed = False
    ks = [k for k in range(len(ops)) if keep[k]]
    for x in range(len(ks)):
        for y in range(x + 1, len(ks)):
            a_, b_ = ks[x], ks[y]
            if not (keep[a_] and keep[b_]):
                continue
            keep[a_] = keep[b_] = False
            s = g["score"](build(keep))
            if s is not None and s[0] <= lim:
                changed = True; print("  drop pair", a_, b_, s, flush=True)
            else:
                keep[a_] = keep[b_] = True
res = build(keep)
open(src, "w", encoding="latin-1").write(orig)
subprocess.run(["ninja", "-j1", "build/SLSP01/src/%s.o" % unit], capture_output=True)
print("kept %d of %d" % (sum(keep), len(ops)))
sys.stdout.write("".join(difflib.unified_diff(orig.splitlines(True), res.splitlines(True), "a/" + src, "b/" + src)))
