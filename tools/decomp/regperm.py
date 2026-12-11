#!/usr/bin/env python3
"""regperm.py <unit> <symbol> [--fname F] [--time N] [--seed S] [--keep K] [--depth D] [--out DIR] [--apply]
                 [--maxcomp C] [--stall C] [--perturb N]

Permutador para C++ (permuta-20261207): busqueda aleatoria con puntuacion sobre el cuerpo de UNA funcion
(y de las inline del mismo fichero que llama), combinando de 1 a D mutaciones por paso.

- Mutaciones: todos los kinds de mutsweep.py (se cargan de su fuente, sin copiarlos) y los de este fichero:
  comm (operandos de un operador conmutativo), cmpflip (`a < b` -> `b > a`), chainasg (`a = b = c;` <->
  dos lineas), constloc (`const` en un local escalar), itype (int/unsigned/s16/u16/u32 en locales enteros),
  forwhile (`for (i; c; s) {..}` -> `i; while (c) {..; s;}`), whilefor (lo contrario), notx (`!x` <-> `x == 0`
  en cualquier sitio de la linea), parenout (quita parentesis redundantes de `(a.b)`/`(*p)` no), ifswap
  (`if (c) A else B` -> `if (!(c)) B else A` con bloques de una sentencia), lref (copia local de un lvalue
  como alias `T* const&`/`const T&`) eqneg (`(a != b)` <-> `!(a == b)`) y lrefs (local escalar
  como alias `const T&`) (casi100-20261211).
- Puntuacion: numero de instrucciones distintas de objdiff (filas con diff_kind, normalizando @N y destinos de
  salto, como mutsweep --norm); desempate: fuzzy de objdiff (mayor mejor).
- Busqueda: desde el estado actual, encadena 1..D mutaciones al azar; acepta si mejora, si empata con
  probabilidad 0.5 y si empeora en 1-2 instrucciones con probabilidad 0.05; guarda los K mejores distintos y
  cada 40 pasos sin mejora reinicia desde uno de ellos. Cache por hash del texto.
- Cada mejora global se guarda como diff en DIR (por defecto /home/claude/scratch/regperm/<simbolo>/).
- Al terminar (tiempo, 100 %% o SIGTERM) restaura el fuente y recompila la unidad; --apply deja el 100 %%.
- Ultima linea: RESULT <unidad> <simbolo> base=<n>/<fuzzy> best=<n>/<fuzzy> pasos=<p> compil=<c> cpm=<x> [CLOSED]
"""
import sys, os, re, json, time, random, subprocess, hashlib, signal, difflib

HERE = os.path.dirname(os.path.abspath(__file__))
root = os.path.abspath(os.path.join(HERE, "..", ".."))
os.chdir(root)
args = sys.argv[1:]
def opt(n, d, conv=str):
    if n in args:
        i = args.index(n); v = args[i + 1]; del args[i:i + 2]; return conv(v)
    return d
fname = opt("--fname", None)
tlim = opt("--time", 900, float)
seed = opt("--seed", 1, int)
K = opt("--keep", 6, int)
D = opt("--depth", 4, int)
maxcomp = opt("--maxcomp", 0, int)
stall = opt("--stall", 0, int)
only = opt("--only", None)
outdir = opt("--out", None)
apply_ = "--apply" in args
args = [a for a in args if a != "--apply"]
unit, sym = args[:2]

def dem_name(s):
    m = re.match(r'^(.+?)__(?=Q\d|\d)(.*)$', s)
    if not m:
        return s
    meth, rest = m.group(1), m.group(2)
    if rest[0] == 'Q':
        n = int(rest[1]); rest = rest[2:]; parts = []
        for _ in range(n):
            k = re.match(r'(\d+)', rest); L = int(k.group(1)); rest = rest[len(k.group(1)):]
            parts.append(rest[:L]); rest = rest[L:]
    else:
        k = re.match(r'(\d+)', rest); L = int(k.group(1)); rest = rest[len(k.group(1)):]
        parts = [rest[:L]]
    cls = parts[-1]
    if meth == '__ct': meth = cls
    elif meth == '__dt': meth = '~' + cls
    return cls + '::' + meth
if fname is None:
    fname = dem_name(sym)
outdir = outdir or "/home/claude/scratch/regperm/%s" % re.sub(r"[^\w.-]", "_", sym)[:80]
os.makedirs(outdir, exist_ok=True)

# ---- load the mutation kinds of mutsweep.py (definitions only) ----
ms_src = open(os.path.join(HERE, "mutsweep.py")).read()
ms_src = ms_src[:ms_src.index("\nif listonly:")]
_argv = sys.argv
sys.argv = ["mutsweep.py", unit, sym, fname]
MS = {"__name__": "mutsweep_lib", "__file__": os.path.join(HERE, "mutsweep.py")}
exec(compile(ms_src, "mutsweep.py", "exec"), MS)
sys.argv = _argv
os.chdir(root)
src = "src/%s.cpp" % unit
orig = open(src, encoding="latin-1").read()

# ---- extra kinds ----
COMM = ("+", "*", "&", "|", "^", "==", "!=")
FLIP = {"<": ">", ">": "<", "<=": ">=", ">=": "<="}
def _atom_ok(t):
    t = t.strip()
    return t and t.count("(") == t.count(")") and not re.search(r"[=?:]", t.replace("==", "").replace("!=", "")
                                                                   .replace("<=", "").replace(">=", ""))
def _split_top(e, op):
    """split expression e at its unique top-level binary op (only if it is the only top-level op)"""
    ops = MS["top_ops"](e)
    if len(ops) != 1 or ops[0][1] != op:
        return None
    p = ops[0][0]
    return e[:p].rstrip(), e[p + len(op):].strip()

def _paren_groups(l):
    """(start, end) of every parenthesised group of the line"""
    st, res = [], []
    for k, ch in enumerate(l):
        if ch == "(":
            st.append(k)
        elif ch == ")" and st:
            res.append((st.pop(), k))
    return res

def mutations_rp(lines, a, b):
    out = []
    INT = ["int", "unsigned int", "s16", "u16", "u32", "s32", "unsigned short", "short", "unsigned char", "u8"]
    for i in range(a, b):
        l = lines[i]
        if l.lstrip().startswith("//"):
            continue
        # comm / cmpflip: inside each parenthesised group and on the right side of an assignment
        cands = [(s + 1, e) for s, e in _paren_groups(l)]
        m = re.match(r"^(\s*(?:[\w:<>*& ]+\s)?[\w.\[\]>*-]+\s*[-+*/|&^]?=\s*)(.+);\s*$", l)
        if m and "==" not in m.group(1):
            cands.append((len(m.group(1)), len(m.group(1)) + len(m.group(2))))
        m = re.match(r"^(\s*return\s+)(.+);\s*$", l)
        if m:
            cands.append((len(m.group(1)), len(m.group(1)) + len(m.group(2))))
        seen = set()
        for s, e in cands:
            inner = l[s:e]
            if (s, e) in seen or not inner.strip():
                continue
            seen.add((s, e))
            for op in COMM:
                r = _split_top(inner, op)
                if r and _atom_ok(r[0]) and _atom_ok(r[1]) and r[0] != r[1]:
                    # no side-effect order change: skip if both sides call functions
                    if "(" in r[0] and "(" in r[1]:
                        continue
                    nl = l[:s] + "%s %s %s" % (r[1], op, r[0]) + l[e:]
                    out.append(("comm %d %s" % (i + 1, op), lines[:i] + [nl] + lines[i + 1:]))
            for op, fo in FLIP.items():
                r = _split_top(inner, op)
                if r and _atom_ok(r[0]) and _atom_ok(r[1]):
                    nl = l[:s] + "%s %s %s" % (r[1], fo, r[0]) + l[e:]
                    out.append(("cmpflip %d" % (i + 1), lines[:i] + [nl] + lines[i + 1:]))
        # notx: `!x` <-> `x == 0` (x a simple name/member chain)
        for mm in re.finditer(r"!\s*([A-Za-z_][\w.\[\]>-]*(?:->\w+)*)(?![\w(.\[-])", l):
            if l[mm.start() - 1:mm.start()] in ("!", "=") or l[mm.start() + 1:mm.start() + 2] == "=":
                continue
            nl = l[:mm.start()] + "(%s == 0)" % mm.group(1) + l[mm.end():]
            out.append(("notx %d" % (i + 1), lines[:i] + [nl] + lines[i + 1:]))
        for mm in re.finditer(r"\(([A-Za-z_][\w.\[\]>-]*) == 0\)", l):
            nl = l[:mm.start()] + "(!%s)" % mm.group(1) + l[mm.end():]
            out.append(("notx %d" % (i + 1), lines[:i] + [nl] + lines[i + 1:]))
        # chainasg: `a = b = c;` -> `b = c; a = b;`  and  `x = c; y = x;` -> `y = x = c;`
        m = re.match(r"^(\s+)([\w.\[\]>-]+) = ([\w.\[\]>-]+) = (.+);\s*$", l)
        if m:
            ind, x, y, c = m.groups()
            out.append(("chainasg %d" % (i + 1), lines[:i] + ["%s%s = %s;" % (ind, y, c), "%s%s = %s;" % (ind, x, y)] + lines[i + 1:]))
            out.append(("chainasg %d b" % (i + 1), lines[:i] + ["%s%s = %s;" % (ind, y, c), "%s%s = %s;" % (ind, x, c)] + lines[i + 1:]))
        if i + 1 < b:
            m1 = re.match(r"^(\s+)([\w.\[\]>-]+) = ([^=;]+);\s*$", l)
            m2 = re.match(r"^(\s+)([\w.\[\]>-]+) = ([\w.\[\]>-]+);\s*$", lines[i + 1])
            if m1 and m2 and m1.group(1) == m2.group(1) and m2.group(3) in (m1.group(2), m1.group(3).strip()) \
                    and m2.group(2) != m1.group(2):
                out.append(("chainasg %d j" % (i + 1), lines[:i] + ["%s%s = %s = %s;" % (m1.group(1), m2.group(2), m1.group(2), m1.group(3).strip())] + lines[i + 2:]))
        # lref (casi100-20261211): a local copy of an lvalue as a `const&` alias
        #   `T* x = *p;` / `T* x = a->b;` -> `T* const& x = ...;`;  `T x = a->b;` (class) -> `const T& x = ...;`
        m = re.match(r"^(\s+)((?:[\w:]+::)?\w+(?:<[^;=]*>)?)\s*\*\s*(\w+) = (\*[\w.\[\]>-]+|[\w.\[\]>-]*(?:->|\.)\w+(?:\[[^\]]+\])?|\w+\[[^\]]+\]);\s*$", l)
        if m:
            ind, typ, name, e = m.groups()
            out.append(("lref %d" % (i + 1), lines[:i] + ["%s%s* const& %s = %s;" % (ind, typ, name, e)] + lines[i + 1:]))
        m = re.match(r"^(\s+)((?:[\w:]+::)?[A-Z]\w+(?:<[^;=]*>)?) (\w+) = ([\w.\[\]>-]*(?:->|\.)\w+(?:\[[^\]]+\])?);\s*$", l)
        if m:
            ind, typ, name, e = m.groups()
            out.append(("lref %d c" % (i + 1), lines[:i] + ["%sconst %s& %s = %s;" % (ind, typ, name, e)] + lines[i + 1:]))
        # lrefs (casi100-20261211): a scalar local copied from memory read through a `const&` alias
        m = re.match(r"^(\s+)(float|int|unsigned int|s16|u16|u8|s8|short|unsigned short|unsigned char|bool) (\w+) = ([\w.\[\]>-]*(?:->|\.)\w+(?:\[[^\]]+\])?|\*[\w.\[\]>-]+);\s*$", l)
        if m:
            ind, typ, name, e = m.groups()
            out.append(("lrefs %d" % (i + 1), lines[:i] + ["%sconst %s& %s = %s;" % (ind, typ, name, e)] + lines[i + 1:]))
        # eqneg (casi100-20261211): `(a != b)` <-> `!(a == b)` (MSL compares iterators with operator==)
        for mm in re.finditer(r"\(([\w.\[\]>-]+) (!=|==) ([\w.\[\]>-]+)\)", l):
            a_, op_, b_ = mm.groups()
            if l[mm.start() - 1:mm.start()] == "!" or not re.match(r"[A-Za-z_]", a_) or not re.match(r"[A-Za-z_]", b_):
                continue
            nl = l[:mm.start()] + "(!(%s %s %s))" % (a_, "==" if op_ == "!=" else "!=", b_) + l[mm.end():]
            out.append(("eqneg %d" % (i + 1), lines[:i] + [nl] + lines[i + 1:]))
        # constloc / itype: local scalar declarations
        m = re.match(r"^(\s+)(const\s+)?(int|unsigned int|unsigned|s16|u16|u32|s32|u8|s8|float|bool|short|unsigned short|unsigned char|f32)\s+(\w+)(\s*=.*;|;)\s*$", l)
        if m:
            ind, c, typ, name, rest = m.groups()
            nl = "%s%s%s %s%s" % (ind, "" if c else "const ", typ, name, rest)
            if not (not c and rest.strip() == ";"):
                out.append(("constloc %d" % (i + 1), lines[:i] + [nl] + lines[i + 1:]))
            if typ in INT or typ == "unsigned":
                for nt in ("int", "unsigned int", "s16", "u16", "u8"):
                    if nt != typ:
                        out.append(("itype %d %s" % (i + 1, nt), lines[:i] + ["%s%s%s %s%s" % (ind, c or "", nt, name, rest)] + lines[i + 1:]))
        # for-loop variable type
        m = re.match(r"^(\s*for \()(int|unsigned int|s16|u16|u32|u8)( \w+ = )", l)
        if m:
            for nt in ("int", "unsigned int", "s16", "u16", "u8"):
                if nt != m.group(2):
                    out.append(("itype %d %s" % (i + 1, nt), lines[:i] + [m.group(1) + nt + l[m.end(2):]] + lines[i + 1:]))
        # forwhile: `for (I; C; S) {` ... `}` (no continue in the body)
        m = re.match(r"^(\s*)for \(([^;]*); ([^;]*); ([^;)]*(?:\([^)]*\))?[^;)]*)\) \{\s*$", l)
        if m:
            ind, I, C, S = m.groups()
            j = next((k for k in range(i + 1, b + 1) if k < len(lines) and lines[k] == ind + "}"), None)
            if j is not None and not any(re.search(r"\bcontinue\b", x) for x in lines[i + 1:j]):
                inner = ind + "    "
                new = lines[:i] + ([ind + I + ";"] if I.strip() else []) + [ind + "while (%s) {" % (C or "true")] + \
                    lines[i + 1:j] + ([inner + S + ";"] if S.strip() else []) + lines[j:]
                out.append(("forwhile %d" % (i + 1), new))
        # whilefor: `I;` `while (C) {` ... `S;` `}`
        m = re.match(r"^(\s*)while \((.+)\) \{\s*$", l)
        if m and i > a:
            ind, C = m.groups()
            j = next((k for k in range(i + 1, b + 1) if k < len(lines) and lines[k] == ind + "}"), None)
            if j is not None and j - 1 > i and not any(re.search(r"\bcontinue\b", x) for x in lines[i + 1:j]):
                ms_ = re.match(r"^\s+([\w.\[\]>-]+(?:\+\+|--| [-+]= [^;]+));\s*$", lines[j - 1])
                mi = re.match(r"^\s*([\w.\[\]>-]+ = [^;]+);\s*$", lines[i - 1])
                if ms_:
                    I = mi.group(1) if mi and lines[i - 1].startswith(ind) and not lines[i - 1].startswith(ind + " ") else ""
                    new = lines[:i - 1 if I else i] + [ind + "for (%s; %s; %s) {" % (I, C, ms_.group(1))] + \
                        lines[i + 1:j - 1] + lines[j:]
                    out.append(("whilefor %d" % (i + 1), new))
        # fexpr: the right side of an assignment through a template inline that takes one member read by const&
        # and the other names by value (Arc_unk of ControlHighJumpAttack vf0C, permuta-20261207)
        m = re.match(r"^(\s+)([\w.\[\]>-]+ (?:[-+*/]?)= )(.+);\s*$", l)
        if m and not re.search(r"\w\s*\(", m.group(3)) and '"' not in m.group(3):
            rhs = m.group(3)
            mems = sorted(set(re.findall(r"(?<![\w.>])(?:\w+->)?m[0-9A-Z]\w*(?:\.\w+)*", rhs)))
            for mem in mems[:3]:
                rest = rhs.replace(mem, "\x01")
                names = []
                for nm in re.findall(r"(?<![\w.>\x01])[A-Za-z_]\w*(?:(?:\.|->)\w+)*", rest):
                    if nm in ("sizeof", "const", "float", "int") or nm in names:
                        continue
                    names.append(nm)
                if len(names) > 3:
                    continue
                body = rest.replace("\x01", "a")
                for k, nm in enumerate(names):
                    body = re.sub(r"(?<![\w.>])%s(?![\w])" % re.escape(nm), "b%d" % k, body)
                tn = "FExpr%d_unk" % (i * 4 + mems.index(mem))
                tps = "".join(", class T%d" % (k + 1) for k in range(len(names)))
                pps = "".join(", T%d b%d" % (k + 1, k) for k in range(len(names)))
                hdr = next((k for k in range(a - 1, -1, -1) if lines[k] and not lines[k][0].isspace() and lines[k][0] not in "/{}#"), None)
                if hdr is None:
                    continue
                if body.strip() == "a":
                    continue
                rt = "float" if re.search(r"\d\.\d*f\b", body) else "T0"
                tdef = "template <class T0%s> static inline %s %s(const T0& a%s) { return %s; }" % (tps, rt, tn, pps, body)
                call = "%s(%s%s)" % (tn, mem, "".join(", " + nm for nm in names))
                new = lines[:hdr] + [tdef] + lines[hdr:i] + [m.group(1) + m.group(2) + call + ";"] + lines[i + 1:]
                out.append(("fexpr %d %s" % (i + 1, mem), new))
        # ifswap: `if (C) {` A `} else {` B `}` with one statement each
        m = re.match(r"^(\s*)if \((.+)\) \{\s*$", l)
        if m and i + 4 < len(lines):
            ind, C = m.groups()
            if lines[i + 2] == ind + "} else {" and lines[i + 4] == ind + "}" and "{" not in lines[i + 1] + lines[i + 3]:
                new = lines[:i] + [ind + "if (!(%s)) {" % C, lines[i + 3], ind + "} else {", lines[i + 1], ind + "}"] + lines[i + 5:]
                out.append(("ifswap %d" % (i + 1), new))
    return out

INLDEF = re.compile(r"^(?:static\s+)?inline\s+[\w:<>*& ]+?\b(?:\w+::)?(\w+)\s*\(")
def ranges(lines):
    """body range of the function and of the inline functions of the file it calls"""
    _, a, b = MS["body_range"]("\n".join(lines))
    res = [(a, b)]
    body = "\n".join(lines[a:b])
    for i, l in enumerate(lines):
        m = INLDEF.match(l)
        if m and re.search(r"\b%s\s*\(" % re.escape(m.group(1)), body) and i < a:
            st = i
            while st < len(lines) and not lines[st].rstrip().endswith("{"):
                st += 1
            en = next((k for k in range(st + 1, len(lines)) if lines[k].startswith("}")), None)
            if en and en - st < 60:
                res.append((st + 1, en))
    return res

KINDS_SKIP = {"inlc", "inle"}  # writing inline calls in place undoes the inline level: kept in mutsweep only
def all_mutations(text):
    lines = text.split("\n")
    out = []
    for k, (a, b) in enumerate(ranges(lines)):
        try:
            muts = MS["mutations"](lines, a, b) if k == 0 else MS["mutations"](lines, a, b)
        except Exception:
            muts = []
        out += [(n, x) for n, x in muts if n.split()[0] not in KINDS_SKIP]
        try:
            out += mutations_rp(lines, a, b)
        except Exception:
            pass
    if only:
        out = [m for m in out if m[0].split()[0] in only.split(",")]
    return out

# ---- scoring ----
def _norm(t):
    t = re.sub(r"@\d+", "@N", t or "")
    return re.sub(r"^(b|beq|bne|blt|bgt|ble|bge|bdnz|bdz)(\+|-)? 0x[0-9a-f]+$", r"\1 X", t)
def measure():
    o = subprocess.run(["build/tools/objdiff-cli", "diff", "-p", ".", "-u", "main/" + unit, sym, "-o", "-",
                        "--format", "json"], capture_output=True, text=True).stdout
    try:
        d = json.loads(o)
    except Exception:
        return None
    L = R = None; fz = 0
    for side in ("left", "right"):
        for s in d.get(side, {}).get("symbols", []):
            if s.get("name") == sym:
                if side == "left":
                    L = s.get("instructions", []); fz = s.get("match_percent") or 0
                else:
                    R = s.get("instructions", [])
    if L is None or R is None:
        return None
    n = 0
    for i in range(max(len(L), len(R))):
        x = L[i] if i < len(L) else {}; y = R[i] if i < len(R) else {}
        if not (x.get("diff_kind") or y.get("diff_kind")):
            continue
        fx = (x.get("instruction") or {}).get("formatted") if isinstance(x.get("instruction"), dict) else None
        fy = (y.get("instruction") or {}).get("formatted") if isinstance(y.get("instruction"), dict) else None
        if fx is not None and fy is not None and _norm(fx) == _norm(fy):
            continue
        n += 1
    return (n, -fz)

# fast score (permuta-20261207): objdump of the function in our .o and in the target .o (build/SLSP01/obj), normalised
# like objdiff (@N, branch targets) and aligned with difflib; objdiff confirms any 0
_tgt = []
def _dis(obj):
    out = subprocess.run(["build/binutils/powerpc-eabi-objdump", "-dr", "--no-show-raw-insn",
                          "--disassemble=" + sym, obj], capture_output=True, text=True).stdout
    ins = []
    for l in out.split("\n"):
        m = re.match(r"^\s+[0-9a-f]+:\s+(R_PPC_\w+)\s+(\S+)", l)
        if m and ins:
            ins[-1] += " ~" + re.sub(r"@\d+", "@N", m.group(2)); continue
        m = re.match(r"^\s+[0-9a-f]+:\t(\S+)\s*(.*)$", l)
        if m:
            op, args = m.group(1), m.group(2)
            if op.startswith("b"):
                args = re.sub(r"[0-9a-f]+ <[^>]*>", "X", args)
            ins.append(op + " " + args)
    return ins
sys.path.insert(0, HERE)
import valscore as _vs
def measure_fast():
    # content of every relocation and branch offsets (tools/decomp/valscore.py, revision-parches-20261208)
    try:
        n = _vs.score_od(unit, sym)
    except Exception:
        return None
    return None if n is None else (n, 0.0)
FAST = "--slow" not in sys.argv
ncomp = 0
cache = {}
base_done = False
def score(text):
    global ncomp
    h = hashlib.md5(text.encode("latin-1", "replace")).hexdigest()
    if h in cache:
        return cache[h]
    open(src, "w", encoding="latin-1").write(text)
    ncomp += 1
    r = subprocess.run(["ninja", "-j1", "build/SLSP01/src/%s.o" % unit], capture_output=True, text=True)
    if r.returncode != 0:
        s = None
    elif FAST and base_done:
        s = measure_fast()
    else:
        s = measure()
    open(src, "w", encoding="latin-1").write(orig)  # the source is only modified while compiling
    cache[h] = s
    return s

def restore(*_):
    open(src, "w", encoding="latin-1").write(orig)
    subprocess.run(["ninja", "-j1", "build/SLSP01/src/%s.o" % unit], capture_output=True)
    if _:
        sys.exit(1)
signal.signal(signal.SIGTERM, restore)
signal.signal(signal.SIGINT, restore)

def save_diff(text, sc, tag):
    fn = os.path.join(outdir, "%s_%03d_%.4f.diff" % (tag, sc[0], -sc[1]))
    open(fn, "w", encoding="latin-1").write("".join(difflib.unified_diff(
        orig.splitlines(True), text.splitlines(True), "a/" + src, "b/" + src)))
    return fn

random.seed(seed)
t0 = time.time()
# kinds weighted by their record in this run (bandit): kinds whose variants do not compile are tried less,
# kinds that improved more often
kstat = {}
def kweight(k):
    f, ok, imp = kstat.get(k, [0, 0, 0])
    return (1.0 + ok + 8.0 * imp) / (1.0 + ok + f)
def pick(ms):
    byk = {}
    for m in ms:
        byk.setdefault(m[0].split()[0], []).append(m)
    ks = list(byk)
    w = [kweight(k) for k in ks]
    r = random.random() * sum(w)
    for k, x in zip(ks, w):
        r -= x
        if r <= 0:
            return random.choice(byk[k])
    return random.choice(byk[ks[-1]])
perturb = opt("--perturb", 0, int)
start_text = orig
if perturb:
    # test mode: start from orig with N random mutations applied (finds its way back?)
    done = 0
    while done < perturb:
        ms = all_mutations(start_text)
        n, new = random.choice(ms); t = "\n".join(new); sc = score(t)
        if sc is None or sc == score(start_text):
            continue
        start_text = t; done += 1; print("  perturb %s -> %d" % (n, sc[0]))
base = score(start_text)
if base is not None and FAST:
    bf = measure_fast()
    print("fast base %s (objdiff %s)" % (bf, base), flush=True)
    if bf is not None:
        base = bf
    else:
        FAST = False
base_done = True
if base is None:
    restore()
    print("RESULT %s %s base=ERR" % (unit, sym)); sys.exit(2)
print("base %d/%.4f fname=%s" % (base[0], -base[1], fname), flush=True)
best, best_text = base, start_text
cur, cur_text = base, start_text
top = [(base, start_text)]
mut_cache = {}
steps = since = 0
closed = False
hist = []
nfail = neq = nworse = 0
singles = opt("--singles", 400, int)
if singles and base[0] > 0:
    # phase 1: every single mutation of the start text once (normalised score: a mutation that only renumbers
    # the pool is not penalised, which the fuzzy score of mutsweep did)
    try:
        ms1 = all_mutations(start_text)
    except SystemExit:
        ms1 = []
    random.shuffle(ms1)
    for n, new in ms1[:singles]:
        if time.time() - t0 > tlim:
            break
        text = "\n".join(new)
        s = score(text)
        st = kstat.setdefault(n.split()[0], [0, 0, 0])
        if s is None:
            st[0] += 1; nfail += 1; continue
        st[1] += 1
        if s < best:
            best, best_text = s, text; st[2] += 1
            save_diff(text, s, "best")
            print("  %5ds best %d/%.4f %s (single)" % (time.time() - t0, s[0], -s[1], n), flush=True)
            if s[0] == 0:
                closed = True; save_diff(text, s, "CLOSED"); break
        if s <= cur and all(t != text for _, t in top):
            top.append((s, text)); top.sort(key=lambda x: x[0]); del top[K:]
    cur, cur_text = best, best_text
lastcomp = (0, 0)
lastbest = 0
lastbest = ncomp
while not closed and time.time() - t0 < tlim:
    steps += 1; since += 1
    if ncomp != lastcomp[0]:
        lastcomp = (ncomp, steps)
    elif steps - lastcomp[1] > 3000:
        print("  agotado: 3000 pasos sin variantes nuevas", flush=True); break
    if maxcomp and ncomp >= maxcomp:
        break
    if stall and ncomp - lastbest > stall:
        print("  parado: %d compilaciones sin mejora" % stall, flush=True); break
    if since > 40 and top:
        cur, cur_text = random.choice(top[:K]); since = 0
    text = cur_text; names = []
    for _ in range(random.randint(1, D)):
        h = hashlib.md5(text.encode("latin-1", "replace")).hexdigest()
        if h not in mut_cache:
            try:
                mut_cache[h] = all_mutations(text)
            except SystemExit:
                mut_cache[h] = []
            if len(mut_cache) > 6:
                mut_cache.pop(next(iter(mut_cache)))
        ms = mut_cache[h]
        if not ms:
            break
        n, new = pick(ms)
        names.append(n); text = "\n".join(new)
    if not names or text == cur_text:
        continue
    s = score(text)
    for k in set(x.split()[0] for x in names):
        st = kstat.setdefault(k, [0, 0, 0])
        if s is None:
            st[0] += 1
        elif s < cur:
            st[2] += 1
        else:
            st[1] += 1
    if s is None:
        nfail += 1
        continue
    if s == cur:
        neq += 1
    elif s > cur:
        nworse += 1
    acc = s < cur or (s[0] == cur[0] and random.random() < 0.5) or (s[0] <= cur[0] + 2 and random.random() < 0.05)
    if s < best:
        best, best_text = s, text
        fn = save_diff(text, s, "best")
        hist.append((round(time.time() - t0), s[0], -s[1], names))
        print("  %5ds best %d/%.4f %s" % (time.time() - t0, s[0], -s[1], " + ".join(names)), flush=True)
        since = 0; lastbest = ncomp
        if s[0] == 0:
            # 0 differing instructions by content (valscore): 100 % after pd.sh, to be confirmed with objdiff
            closed = True; save_diff(text, s, "CLOSED"); break
    if acc:
        cur, cur_text = s, text
        if all(t != text for _, t in top):
            top.append((s, text)); top.sort(key=lambda x: x[0]); del top[K:]
el = time.time() - t0
if closed and apply_:
    open(src, "w", encoding="latin-1").write(best_text)
    subprocess.run(["ninja", "-j1", "build/SLSP01/src/%s.o" % unit], capture_output=True)
else:
    restore()
print("RESULT %s %s base=%d/%.4f best=%d/%.4f pasos=%d compil=%d cpm=%.1f fallos=%d iguales=%d peores=%d%s" % (
    unit, sym, base[0], -base[1], best[0], -best[1], steps, ncomp, ncomp * 60.0 / max(el, 1), nfail, neq, nworse,
    " CLOSED" if closed else ""), flush=True)
print("KINDS " + " ".join("%s:%d/%d/%d" % (k, v[0], v[1], v[2]) for k, v in sorted(kstat.items(), key=lambda x: -x[1][2])))
