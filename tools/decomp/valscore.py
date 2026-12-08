#!/usr/bin/env python3
"""valscore.py <unit> <symbol> [--show]: differing instructions of one function between the target object
(build/SLSP01/obj/<unit>.o) and ours (build/SLSP01/src/<unit>.o), comparing every relocation by its CONTENT
(revision-parches-20261208).

- Local labels (`@N`, `$N`, `@stringBase0`+offset, unnamed data): the bytes they point at (the constant, or the
  string up to its terminator), so a variant that only renumbers the pool scores 0 but one that loads another
  constant does not. Named symbols: their name.
- Branches inside the function: the offset from the start of the function (a different target is a difference).
- Instructions aligned with difflib; the count is the length of the non-equal opcodes.

Answers the question "is this 100 % after pd.sh?": 0 here and pd.sh + objdiff-cli 100 % + mnemcheck must agree;
the final word is still objdiff after pd.sh. Used by regperm.py (score) and rpmin.py.
"""
import re, subprocess, sys, os, difflib
from elftools.elf.elffile import ELFFile

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
OBJDUMP = os.path.join(ROOT, "build/binutils/powerpc-eabi-objdump")
LOCAL = re.compile(r"^(@|\$|lbl_|\.L|auto_|@stringBase|jumptable_)")

class Obj:
    def __init__(self, path):
        self.path = path
        f = open(path, "rb")
        self.elf = ELFFile(f)
        self.sec = {}
        self.syms = {}
        st = self.elf.get_section_by_name(".symtab")
        for s in st.iter_symbols():
            if s.name and s["st_shndx"] not in ("SHN_UNDEF", "SHN_ABS", "SHN_COMMON"):
                self.syms.setdefault(s.name, (s["st_shndx"], s["st_value"], s["st_size"]))
    def data(self, idx):
        if idx not in self.sec:
            s = self.elf.get_section(idx)
            self.sec[idx] = (s.name, s.data() if s["sh_type"] != "SHT_NOBITS" else b"\0" * s["sh_size"])
        return self.sec[idx]
    def relocs_in(self, idx, lo, hi):
        """(offset, target section index, target value + addend) of the relocations of section idx in [lo, hi)"""
        if not hasattr(self, "_rel"):
            self._rel = {}
            st = self.elf.get_section_by_name(".symtab")
            for sec in self.elf.iter_sections():
                if sec["sh_type"] != "SHT_RELA":
                    continue
                lst = self._rel.setdefault(sec["sh_info"], [])
                for r in sec.iter_relocations():
                    sy = st.get_symbol(r["r_info_sym"])
                    lst.append((r["r_offset"], sy["st_shndx"], sy["st_value"] + r["r_addend"], sy.name))
        return [x for x in self._rel.get(idx, []) if lo <= x[0] < hi]
    def value(self, name, addend):
        """content key of symbol+addend"""
        if name not in self.syms:
            return name + "+%d" % addend          # undefined here: an external, compare by name
        idx, val, size = self.syms[name]
        sname, d = self.data(idx)
        if not LOCAL.match(name) and not sname.startswith(".sdata2") and not sname.startswith(".rodata"):
            return name + "+%d" % addend          # a named object: its name
        off = val + addend
        rel = self.relocs_in(idx, off, off + max(size - addend, 4))
        if rel and all(isinstance(r[1], int) and self.data(r[1])[0] == ".text" for r in rel):
            # a jump table: the targets as offsets from the function being scored (named jumptable_X in the
            # target, @N in ours)
            return "tbl:" + ",".join("%x" % (r[2] - self.fstart) for r in rel)
        if name.startswith("@stringBase") or (size == 0 and sname.startswith(".rodata")):
            end = d.find(b"\0", off)
            return "str:" + d[off:end if end >= 0 else off + 64].hex()
        n = size - addend if size > addend else 8
        return "%s:%s" % (sname.split(".")[1][:5], d[off:off + max(1, min(n, 64))].hex())

def disasm(o, sym):
    o.fstart = o.syms[sym][1] if sym in o.syms else 0
    out = subprocess.run([OBJDUMP, "-dr", "--no-show-raw-insn", "--disassemble=" + sym, o.path],
                         capture_output=True, text=True).stdout
    ins = []; start = None
    for l in out.split("\n"):
        m = re.match(r"^([0-9a-f]+) <", l)
        if m:
            start = int(m.group(1), 16); continue
        m = re.match(r"^\s+([0-9a-f]+):\s+(R_PPC_\w+)\s+(\S+?)(?:\+0x([0-9a-f]+))?$", l)
        if m and ins:
            ins[-1][2] = "~" + m.group(2) + ":" + o.value(m.group(3), int(m.group(4) or "0", 16))
            continue
        m = re.match(r"^\s+([0-9a-f]+):\t(\S+)\s*(.*)$", l)
        if m:
            op, args = m.group(2), m.group(3)
            mb = re.match(r"^(.*?)([0-9a-f]+) <[^>+]*(?:\+0x([0-9a-f]+))?>$", args)
            if op.startswith("b") and mb:
                args = mb.group(1) + "+%x" % int(mb.group(3) or "0", 16)
            ins.append([op, args, ""])
    return [" ".join(x).strip() for x in ins]

def score(unit, sym, show=False, ours=None, tgt=None):
    t = Obj(tgt or os.path.join(ROOT, "build/SLSP01/obj/%s.o" % unit))
    u = Obj(ours or os.path.join(ROOT, "build/SLSP01/src/%s.o" % unit))
    a, b = disasm(t, sym), disasm(u, sym)
    if not a or not b:
        return None
    n = 0
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
        if tag != "equal":
            n += max(i2 - i1, j2 - j1)
            if show:
                for k in range(max(i2 - i1, j2 - j1)):
                    print("%-48s | %s" % (a[i1 + k] if i1 + k < i2 else "", b[j1 + k] if j1 + k < j2 else ""))
    return n

if __name__ == "__main__":
    r = score(sys.argv[1], sys.argv[2], "--show" in sys.argv)
    print("valscore", r)
