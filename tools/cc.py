"""Compile one C unit: the EE compiler writes assembly, the .extern size lines move to the top, the GNU assembler makes the object.
move is written as daddu, as the Sony assembler does.

    python3 -I tools/cc.py OUT.o SRC.c -- CC words -- AS words

The compiler lists each extern size after its first use. The GNU assembler needs it before, to address a small
variable from the global pointer.
"""
import re
import shlex
import struct
import subprocess
import sys


BRANCH = re.compile(r"^(b\w*|j|jr|jal|jalr)$")
STORE = re.compile(r"^(s[bhwdq]|sw[cl]\d|sd[cl]\d|s\.s|s\.d|mtc[012]|dmtc[012]|c\.\w+\.\w|mult\w*|div\w*)$")
LOADS = re.compile(r"^(mfc1)$")


def insn(line):
    """Mnemonic and operand words of an instruction line, or None."""
    t = line.split("#")[0].strip()
    if not t or t.endswith(":") or t.startswith("."):
        return None
    m = t.split(None, 1)
    ops = [o.strip() for o in m[1].split(",")] if len(m) > 1 else []
    return m[0], ops


def reads(i, reg):
    op, ops = i
    src = ops if (BRANCH.match(op) or STORE.match(op)) else ops[1:]
    return any(reg in re.split(r"[(),\s]+", o) for o in src)


def hazards(body):
    """The Sony assembler puts a nop between mfc1 and a branch or jump that reads the moved register at once. Any
    other instruction reads it with no nop between. Loads with lwc1, li.s and l.s get none. The GNU assembler for
    mips4 puts none. When the delay slot of j or jr reads the loaded register, the Sony assembler moves it ahead of
    the jump and leaves a nop in the slot."""
    out = list(body)
    n = len(out) - 1
    while n >= 0:
        i = insn(out[n])
        if i and LOADS.match(i[0]):
            reg = i[1][0]
            want = 1 if i[0] == "mfc1" else 2
            idx = []
            j = n + 1
            while j < len(out) and len(idx) < 2:
                if insn(out[j]):
                    idx.append(j)
                elif out[j].strip().endswith(":"):
                    break
                j += 1
            if idx:
                k1 = insn(out[idx[0]])
                k2 = insn(out[idx[1]]) if len(idx) > 1 else None
                if BRANCH.match(k1[0]) and reads(k1, reg):
                    out[idx[0]:idx[0]] = ["\tnop"] * want
                elif k2 and BRANCH.match(k1[0]) and k1[0] in ("j", "jr") and reads(k2, reg):
                    d, br = out[idx[1]], out[idx[0]]
                    out[idx[0]:idx[1] + 1] = ["\tnop"] * want + [d, br, "\tnop"]
        n -= 1
    return out


def label_nops(body):
    """A load, then a label, then an instruction that reads the loaded register: the Sony assembler puts a nop
    ahead of the label when that instruction is a branch."""
    out = list(body)
    n = 0
    while n < len(out):
        i = insn(out[n])
        if i and i[0] == "lw":
            k = n + 1
            while k < len(out) and not insn(out[k]) and not out[k].strip().endswith(":"):
                k += 1
            if k < len(out) and out[k].strip().endswith(":"):
                m = k + 1
                while m < len(out) and (not insn(out[m])):
                    m += 1
                j = insn(out[m]) if m < len(out) else None
                if j and BRANCH.match(j[0]) and reads(j, i[1][0]):
                    out.insert(k, "\tnop")
        n += 1
    return out


LIKELY = re.compile(r"^(beql|bnel|beqzl|bnezl|blezl|bgtzl|bltzl|bgezl|bc1tl|bc1fl)$")
WRAP = [".set\tnoreorder", ".set\tnomacro", ".set\tmacro", ".set\treorder"]


def ends_in_jump(body, t):
    """True when the code ahead of index t cannot run on into it: the last instruction before it is b, j or jr,
    or the delay slot of one in .set noreorder."""
    k = t - 1
    while k >= 0 and (not body[k].strip() or body[k].strip().startswith((".p2align", "#"))):
        k -= 1
    if k >= 4 and [l.strip() for l in body[k - 1:k + 1]] == WRAP[2:]:
        k -= 3
    i = insn(body[k]) if k >= 0 else None
    return bool(i and i[0] in ("b", "j", "jr"))


def likely_div(body):
    """The compiler fills the delay slot of a branch likely with the first instruction of the branch target.
    When that is a div.s or sqrt.s, the programs have the plain branch with a nop in its slot and the div.s still
    at the head of the target, behind the two nops of div_nops: no div.s or sqrt.s sits in any delay slot of the
    three programs, while 20 plain branches in each have a nop in the slot and a target that starts with nop,
    nop and a div.s or sqrt.s. DistFromWallSq (move.c) has c.le.s, bc1f, nop and the div.s at the target in all
    three, where the compiler writes bc1fl with the div.s in its slot.
    When nothing else reaches the target, the compiler takes the instruction out of it, so the target follows an
    unconditional jump and the div.s goes back ahead of its labels under a new one. When other code runs on into
    the target, the compiler copies the instruction and branches past the original, which stays just ahead of the
    target: the branch goes to that one (HitTestLineSphere, hittest.c, has bnez with a nop in its slot there)."""
    out = list(body)
    n = 2
    while n + 3 < len(out):
        i = insn(out[n])
        d = insn(out[n + 1])
        if (i and LIKELY.match(i[0]) and d and d[0] in ("div.s", "sqrt.s")
                and [l.strip() for l in out[n - 2:n] + out[n + 2:n + 4]] == WRAP
                and i[1][-1] + ":" in out and i[1][-1] + "_div:" not in out):
            label = i[1][-1]
            head = label + "_div"
            t = out.index(label + ":")
            while t > 0 and out[t - 1].strip().endswith(":"):
                t -= 1
            k = t - 1
            while k >= 0 and (not out[k].strip() or out[k].strip().startswith((".p2align", "#"))):
                k -= 1
            if k >= 0 and out[k].strip() == out[n + 1].strip():
                at, add = k, [head + ":"]
            elif ends_in_jump(out, t):
                at, add = t, [head + ":", out[n + 1]]
            else:
                n += 1
                continue
            branch = re.sub(r"^(\s*)%s\t" % i[0], r"\g<1>%s\t" % i[0][:-1], out[n])
            branch = branch[:branch.rindex(label)] + head
            if at > n:
                out[at:at] = add
                out[n - 2:n + 4] = [branch]
            else:
                out[n - 2:n + 4] = [branch]
                out[at:at] = add
                n += len(add)
            n -= 2
        n += 1
    return out

def branch_div(body):
    """The compiler can fill the delay slot of a plain conditional branch with a div.s or sqrt.s from ahead of it.
    The programs never have one there: in each of them 18 or 19 plain branches follow a div.s or sqrt.s directly,
    with an instruction from elsewhere in the slot. Such a branch keeps the div.s ahead of it, and its slot takes
    what the compiler puts there when the div.s cannot go: the nearest earlier instruction that can move below the
    div.s and the branch (slot_filler); failing that, the instruction that both the code after the branch and its
    target start with, which leaves both places; failing that, a nop. The compiler does take such a shared
    instruction (an l.s that both arms start with) into the slot of a bne that nothing ahead can fill, and
    enemyCheckHealth (enemy.c) has the div.s, then the bne with the l.s of both arms in its slot, in all three
    programs. When other code also reaches the target, the target keeps its copy and the branch goes past it."""
    out = list(body)
    n = 2
    while n + 3 < len(out):
        i = insn(out[n])
        d = insn(out[n + 1])
        if not (i and BRANCH.match(i[0]) and i[0] not in ("b", "j", "jr", "jal", "jalr") and not LIKELY.match(i[0])
                and d and d[0] in ("div.s", "sqrt.s")
                and [l.strip() for l in out[n - 2:n] + out[n + 2:n + 4]] == WRAP):
            n += 1
            continue
        label = i[1][-1]
        branch, div, slot = out[n], out[n + 1], "\tnop"
        drop, add = [], {}
        k = slot_filler(out[:n - 2], d, i)
        if k >= 0:
            slot = out[k]
            drop.append(k)
        elif label + ":" in out:
            f = n + 4
            while f < len(out) and (not out[f].strip() or out[f].strip().startswith("#")):
                f += 1
            start = out.index(label + ":")
            t = start + 1
            while t < len(out) and (not out[t].strip() or out[t].strip().startswith("#")):
                t += 1
            head = insn(out[f]) if f < len(out) else None
            if (head and t < len(out) and out[t].strip() == out[f].strip() and not BRANCH.match(head[0])
                    and not (head[0] == "li.s" and lui_constant(head[1][1]))
                    and head[0] not in ("la", "dla", "li", "dli")
                    and not (effects(head)[0] & {o for o in i[1] if o.startswith("$")})):
                slot = out[f]
                drop.append(f)
                others = any(x != n and re.search(r"[\s,]%s$" % re.escape(label), l) for x, l in enumerate(out))
                if others or not ends_in_jump(out, start):
                    add[t + 1] = label + "_slot:"
                    branch = branch[:branch.rindex(label)] + label + "_slot"
                else:
                    drop.append(t)
        edits = {x: [] for x in drop}
        for x, l in add.items():
            edits[x - 1] = edits.get(x - 1, [out[x - 1]]) + [l]
        edits[n - 2] = [div, out[n - 2]]
        edits[n] = [branch]
        edits[n + 1] = [slot]
        before = sum(len(v) - 1 for x, v in edits.items() if x < n)
        out = [y for x, l in enumerate(out) for y in edits.get(x, [l])]
        n += before + 4
    return out


def compare_nops(body):
    """The compiler marks the delay after a float compare with a #nop comment. The Sony assembler makes it a nop.
    When a label stands between the compare and the bc1 that reads it, the compiler writes no #nop, and the Sony
    assembler puts the nop ahead of the label. In the programs a compare is never followed directly by a label, and
    compare, nop, label, bc1 comes 10 times in us-2.0, 9 in us-1.1 and 10 in eu."""
    out = list(body)
    for n in range(1, len(out)):
        i = insn(out[n - 1])
        if out[n].strip() == "#nop" and i and re.match(r"^c\.\w+\.s$", i[0]):
            out[n] = "\tnop"
    n = 0
    while n < len(out):
        i = insn(out[n])
        if i and re.match(r"^c\.\w+\.s$", i[0]) and n + 1 < len(out) and out[n + 1].strip().endswith(":"):
            m = n + 2
            while m < len(out) and not insn(out[m]):
                m += 1
            j = insn(out[m]) if m < len(out) else None
            if j and j[0].startswith("bc1"):
                out.insert(n + 1, "\tnop")
        n += 1
    return out


MEM_LOAD = re.compile(r"^(l[bhwdq]|l[bhw]u|lw[lr]|ld[lr]|lwc1|ldc1|l\.s|l\.d)$")
MEM_STORE = re.compile(r"^(s[bhwdq]|sw[lr]|sd[lr]|swc1|sdc1|s\.s|s\.d)$")


def effects(i):
    """The registers an instruction writes and reads, and whether it loads or stores memory."""
    op, ops = i

    def regs(words):
        return {w for o in words for w in re.split(r"[(),\s]+", o) if w.startswith("$")}

    if MEM_STORE.match(op):
        return set(), regs(ops), "store"
    if MEM_LOAD.match(op):
        return {ops[0]}, regs(ops[1:]), "load"
    if op in ("mtc1", "dmtc1", "ctc1"):
        return {ops[1]}, {ops[0]}, None
    if op == "li.s":
        return ({ops[0], "$1"}, set(), None) if lui_constant(ops[1]) else ({ops[0]}, set(), "load")
    if re.match(r"^c\.\w+\.s$", op):
        return {"fcc"}, regs(ops), None
    if re.match(r"^(mult|multu|div|divu)1?$", op):
        return (regs(ops[:1]) | {"hi", "lo"}) - {"$0"}, regs(ops[1:]), None
    if re.match(r"^(mflo|mfhi)1?$", op):
        return regs(ops), {op[2:4]}, None
    if op in ("jal", "jalr"):
        return {"$31"}, regs(ops), None
    if op in ("j", "jr"):
        return set(), regs(ops), None
    return regs(ops[:1]), regs(ops[1:]), None


def slot_filler(out, d, jump):
    """Index in out of the instruction the Sony assembler moves into the delay slot of jump when it takes div.s or
    sqrt.s d out of it, or -1 for none. It takes the nearest one before the jump that can move below every
    instruction it passes, d and the jump included: it writes no register they read or write and reads none they
    write, and no store passes a load or a store, nor a load a store. A macro of more than one word never moves, nor
    does another div.s or sqrt.s: getSwingDirectionMultiplier (special.c) has three div.s ahead of jal matrixRotZXY
    and the store from before the last two in its slot, in all three programs.
    So a store to the stack stays ahead of a later load through a pointer: in checkInFrontOfPad and
    checkAimingFront (enemy.c, all three programs) the slot of jal matrixRotY holds the daddu $4 from far
    back, not the store just ahead of the load of the angle. Checking only the registers of d took the store."""
    passed = [effects(d), effects(jump)]
    k = len(out) - 1
    while k >= 0:
        c = insn(out[k])
        if out[k].strip().endswith(":") or (c and BRANCH.match(c[0])):
            return -1
        if c and c[0] != "nop":
            w, r, m = effects(c)
            single = (not (c[0] == "li.s" and lui_constant(c[1][1]))
                      and c[0] not in ("la", "dla", "li", "dli", "div.s", "sqrt.s"))
            if single and all(not (w & (pw | pr)) and not (r & pw) and not (m and pm and "store" in (m, pm))
                              for pw, pr, pm in passed):
                return k
            passed.append((w, r, m))
        k -= 1
    return -1


def div_nops(body):
    """A move to or from the coprocessor in a delay slot goes ahead of the jump with a nop in the slot. That holds
    only in .set noreorder, where the compiler fills the slot itself. After a branch in .set reorder the move is the
    next instruction, not the slot, and the Sony assembler leaves it after the branch with a nop in the slot.
    The Sony assembler puts two nops before every div.s and sqrt.s. When one fills the delay slot of a call,
    it moves it ahead of the call behind the two nops and an earlier instruction takes the slot (slot_filler)."""
    out = []
    reorder = True
    n = 0
    while n < len(body):
        m = re.match(r"^\.set\s+(no)?reorder$", body[n].strip())
        if m:
            reorder = not m.group(1)
        i = insn(body[n])
        if i and i[0] in ("jal", "jalr", "j", "jr") and n + 1 < len(body):
            d = insn(body[n + 1])
            if d and d[0] in ("div.s", "sqrt.s"):
                k = slot_filler(out, d, i)
                prev = out[k] if k >= 0 else "\tnop"
                if prev != "\tnop":
                    del out[k]
                out += ["\tnop", "\tnop", body[n + 1], body[n], prev]
                n += 2
                continue
        if not reorder and i and BRANCH.match(i[0]) and n + 1 < len(body):
            d = insn(body[n + 1])
            if d and d[0] in ("mtc1", "mfc1"):
                out += [body[n + 1], body[n], "\tnop"]
                n += 2
                continue
        if i and i[0] in ("mtc1", "mfc1") and n + 1 < len(body):
            nx = insn(body[n + 1])
            if nx and nx[0] in ("jal", "j", "jr"):
                out += [body[n], "\t.set\tnoreorder", body[n + 1], "\tnop", "\t.set\treorder"]
                n += 2
                continue
        if i and i[0] in ("div.s", "sqrt.s"):
            have = 0
            k = len(out) - 1
            while k >= 0 and have < 2 and out[k].strip() == "nop":
                have += 1
                k -= 1
            out += ["\tnop"] * (2 - have)
        out.append(body[n])
        n += 1
    return out


def lui_constant(text):
    """True when li.s loads this constant with lui $1 and mtc1: its low 16 bits are zero and it is not zero."""
    try:
        bits = struct.unpack("<I", struct.pack("<f", float(text)))[0]
    except (ValueError, OverflowError):
        return False
    return bits != 0 and bits & 0xFFFF == 0


def lis_slots(body):
    """The GNU assembler moves the mtc1 of li.s into the empty delay slot of the jump or branch that follows it.
    The Sony assembler never does: in all three programs no mtc1 from $1 is in a delay slot. So when the
    compiler leaves the slot of a branch or jump to the assembler and li.s comes just before it, the slot gets a
    nop. Constants that li.s loads from .lit4 are left alone."""
    out = []
    reorder = True
    n = 0
    while n < len(body):
        s = body[n].strip()
        m = re.match(r"^\.set\s+(no)?reorder$", s)
        if m:
            reorder = not m.group(1)
        i = insn(body[n])
        if reorder and i and i[0] == "li.s" and len(i[1]) == 2 and lui_constant(i[1][1]):
            k = n + 1
            while k < len(body) and (not body[k].strip() or body[k].strip().startswith("#")):
                k += 1
            j = insn(body[k]) if k < len(body) else None
            if j and j[0] != "break" and BRANCH.match(j[0]):
                out += body[n:k] + ["\t.set\tnoreorder", body[k], "\tnop", "\t.set\treorder"]
                n = k + 1
                continue
        out.append(body[n])
        n += 1
    return out


def compare_slots(body):
    """The GNU assembler moves a float compare into the empty delay slot of the jump or branch that follows it. The
    Sony assembler never does: in all three programs no compare is in a delay slot, and a compare comes just ahead
    of b with a nop in the slot 7 times in each (enemyCheckHealth, enemy.c, among them). So when the compiler
    leaves the slot to the assembler and a compare comes just before the jump, the slot gets a nop."""
    out = []
    reorder = True
    n = 0
    while n < len(body):
        m = re.match(r"^\.set\s+(no)?reorder$", body[n].strip())
        if m:
            reorder = not m.group(1)
        i = insn(body[n])
        if reorder and i and re.match(r"^c\.\w+\.s$", i[0]):
            k = n + 1
            while k < len(body) and (not body[k].strip() or body[k].strip().startswith("#")):
                k += 1
            j = insn(body[k]) if k < len(body) else None
            if j and BRANCH.match(j[0]) and not j[0].startswith("bc1"):
                out += body[n:k] + ["\t.set\tnoreorder", body[k], "\tnop", "\t.set\treorder"]
                n = k + 1
                continue
        out.append(body[n])
        n += 1
    return out


def gp_rel_la(lines):
    """GNU as with -mgp64 expands `la $r, sym` on small externs and local .sdata/.sbss symbols to `daddiu`, while Sony ee-as emits `addiu`."""
    small = set()
    sec = ""
    sec_stack = []
    for line in lines:
        s = line.strip()
        m = re.match(r"^\.extern\s+(\S+),\s*([1-8])\b", s)
        if m:
            small.add(m.group(1))
            continue
        m_push = re.match(r"^\.pushsection\s+(\S+)", s)
        if m_push:
            sec_stack.append(sec)
            sec = m_push.group(1).split(",")[0].strip('"')
            continue
        if s.startswith(".popsection") and sec_stack:
            sec = sec_stack.pop()
            continue
        m_sec = re.match(r"^\.(?:section\s+(\S+)|(text|data|rodata|bss|sdata|sbss|lit4)\b)", s)
        if m_sec:
            sec = (m_sec.group(1) or ("." + m_sec.group(2))).split(",")[0].strip('"')
            continue
        if sec.startswith(".sdata") or sec.startswith(".sbss"):
            m_lbl = re.match(r"^([A-Za-z_][A-Za-z0-9_.]*):", s)
            if m_lbl:
                small.add(m_lbl.group(1))
    out = []
    for line in lines:
        m = re.match(r"^(\s*)la\t(\$\w+),([A-Za-z0-9_.]+(?:\+\d+)?)$", line)
        if m and m.group(3).split("+")[0] in small:
            out.append("%saddiu\t%s,$28,%%gp_rel(%s)" % (m.group(1), m.group(2), m.group(3)))
        else:
            out.append(line)
    return out


def r5900_hilo_div(body):
    """Under -march=mips4, GNU as inserts two hazard nops when div or divu follows mflo or mfhi within two
    instructions. On the R5900 HI/LO is interlocked, so assemble that div or divu under r5900."""
    out = []
    for line in body:
        i = insn(line)
        if i and i[0] in ("div", "divu") and len(i[1]) == 3 and i[1][0] == "$0":
            seen = 0
            needs_r5900 = False
            k = len(out) - 1
            while k >= 0 and seen < 2:
                prev = insn(out[k])
                if out[k].strip().endswith(":"):
                    break
                if prev:
                    seen += 1
                    if prev[0] in ("mflo", "mfhi"):
                        needs_r5900 = True
                        break
                    if BRANCH.match(prev[0]):
                        break
                k -= 1
            if needs_r5900:
                out.append("\t.set\tpush\n\t.set\tarch=r5900\n%s\n\t.set\tpop" % line)
                continue
        out.append(line)
    return out


def r5900_sqrt(body):
    """The R5900 encodes sqrt.s with its source register in ft (bits 20:16), whereas GNU as places it in fs (bits 15:11).
    Leave sqrt.s untouched while an inline .macro sqrt.s is active."""
    out = []
    macro_active = False
    for line in body:
        if re.search(r"(^|\s)\.macro\s+sqrt\.s\b", line):
            macro_active = True
        elif re.search(r"(^|\s)\.purgem\s+sqrt\.s\b", line):
            macro_active = False
        elif not macro_active:
            m = re.match(r"^(\s*)sqrt\.s\s+\$f(\d+),\s*\$f(\d+)(?:\s*(#.*))?$", line)
            if m:
                fd, ft = int(m.group(2)), int(m.group(3))
                if 0 <= fd <= 31 and 0 <= ft <= 31:
                    out.append("%s.word\t0x%08x" % (m.group(1), 0x46000004 | (ft << 16) | (fd << 6)))
                    continue
        out.append(line)
    return out


def r5900_mult(line):
    """The three operand mult, multu, mult1 and multu1 and the pipe 1 div1, divu1, mflo1, mfhi1, mtlo1 and mthi1 of the R5900 need its architecture in the GNU assembler.
    Only that line is assembled for it, so no nop follows mtc1 and mflo. The Sony assembler writes break N in
    the second code field.
    The compiler writes div and divu as div $0,rs,rt. For mips4 the GNU assembler puts nops between mflo or mfhi
    and a div that comes within two instructions. The R5900 needs none, and the programs never have a nop there
    (54 mflo or mfhi to div or mult pairs in us-2.0, 54 in eu), so these are assembled for it too."""
    if re.match(r"^\s*(mult|multu)1?\t\$\w+,\$\w+,\$\w+$", line) or re.match(
            r"^\s*(div|divu)1\t|^\s*(div|divu)\t\$0,|^\s*(mflo|mfhi|mtlo|mthi)1\t", line):
        return "\t.set\tpush\n\t.set\tarch=r5900\n%s\n\t.set\tpop" % line
    return line


def ee_compare(line):
    """The R5900 c.lt.s and c.le.s have the MIPS IV words of c.olt.s and c.ole.s; c.eq.s is the same word in both. So
    they are written with those names and assembled for mips4 like the code around them. Assembling them for the
    R5900 inside .set push and .set pop instead made the GNU assembler put a nop between an mtc1 and the compare,
    because it settles every pending hazard at a change of architecture. The programs have no nop there."""
    return re.sub(r"^(\s*)c\.(lt|le)\.s\t", lambda m: "%sc.o%s.s\t" % (m.group(1), m.group(2)), line)


def main():
    out, src = sys.argv[1], sys.argv[2]
    rest = sys.argv[3:]
    i = rest.index("--", 1)
    cc, asm = shlex.split(" ".join(rest[1:i])), shlex.split(" ".join(rest[i + 1:]))
    s = out + ".s"
    subprocess.run(cc + ["-S", src, "-o", s], check=True)
    lines = open(s).read().split("\n")
    ext = [l for l in lines if l.lstrip().startswith(".extern")]
    body = [l for l in lines if not l.lstrip().startswith(".extern")]
    # When assembling with -Iasm/<version>, rewrite .include "asm/..." to .include "..." so per-version asm resolves.
    if any(a.startswith("-I") for a in asm):
        body = [re.sub(r'(\.include\s+\\?")asm/', r"\1", l) for l in body]
    # The Sony assembler makes move as daddu rd,rs,zero. The GNU assembler makes or.
    body = [re.sub(r"^(\s*)move\t(\$\w+),(\$\w+)", r"\1daddu\t\2,\3,$0", l) for l in body]
    body = branch_div(likely_div(body))
    body = compare_slots(lis_slots(div_nops(hazards(label_nops(compare_nops(body)) if "/lib/" in src or src.startswith("lib/") else compare_nops(body)))))
    body = gp_rel_la(ext + body)[len(ext):]
    body = r5900_hilo_div(body)
    body = r5900_sqrt(body)
    body = [ee_compare(r5900_mult(re.sub(r"^(\s*)break\t(\d+)$", r"\1break\t0,\2", l))) for l in body]
    open(s, "w").write("\n".join(ext + body))
    subprocess.run(asm + [s, "-o", out], check=True)
    # The assembler is run for mips4, which leaves out the nop after mtc1 that the Sony assembler also leaves out.
    # The object then carries the flags of the other objects, so the linker accepts it.
    with open(out, "r+b") as f:
        f.seek(36)
        f.write(struct.pack("<I", 0x20924001))


if __name__ == "__main__":
    main()
