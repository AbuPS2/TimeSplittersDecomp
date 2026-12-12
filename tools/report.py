"""Write progress.json, docs/overview-<v>.svg, docs/map-<v>.json and the README progress block.

    python3 -I tools/report.py ROOT [VERSION ...]

Every figure is measured from each dump's program and unit table. A unit counts as matched when its source
stands as hand-written assembly in the original (.s, .S, .vsm, .dsm); a unit whose C has been written counts
when the build gives its bytes back for that version. Nothing here is guessed.
"""
import json
import os
import re
import sys
import tomllib

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from elf import Elf, find_rom  # noqa: E402

HAND = (".s", ".S", ".vsm", ".dsm")
CODE = {".text"}
DATA = {".vutext", ".data", ".rodata", ".lit4", ".sdata"}


def bar(frac, width=20):
    n = int(frac * width)
    return "█" * n + "░" * (width - n)


def row(label, width, matched, total, tail=""):
    pct = 100.0 * matched / total if total else 0.0
    return "%s[%s]  %5.2f%%  %s of %s%s" % (label.ljust(width), bar(matched / total if total else 0), pct,
                                         format(matched, ","), format(total, ","), tail)


def load_fallback(root, version):
    path = os.path.join(root, "versions", version, "asm_fallback.txt")
    out = set()
    if os.path.isfile(path):
        with open(path) as f:
            for line in f:
                s = line.split("#", 1)[0].strip()
                if s:
                    out.add(s)
    return out


def _eval_version_expr(expr, macro):
    """Evaluate a preprocessor boolean expression over VERSION_* macros, or None if not purely version-gated."""
    cleaned = re.sub(r"/\*.*?\*/|//.*$", "", expr).strip()
    if not cleaned:
        return None
    toks = []
    pos = 0
    while pos < len(cleaned):
        if cleaned[pos].isspace():
            pos += 1
            continue
        if cleaned.startswith("&&", pos) or cleaned.startswith("||", pos):
            toks.append(cleaned[pos:pos + 2])
            pos += 2
            continue
        if cleaned[pos] in "!()":
            toks.append(cleaned[pos])
            pos += 1
            continue
        m = re.match(r"defined\s*\(\s*(VERSION_\w+)\s*\)|defined\s+(VERSION_\w+)\b|(VERSION_\w+)\b", cleaned[pos:])
        if m:
            name = m.group(1) or m.group(2) or m.group(3)
            toks.append(name == macro)
            pos += m.end()
            continue
        return None
    if not toks:
        return None
    idx = [0]

    def parse_or():
        val = parse_and()
        while idx[0] < len(toks) and toks[idx[0]] == "||":
            idx[0] += 1
            rhs = parse_and()
            val = val or rhs
        return val

    def parse_and():
        val = parse_unary()
        while idx[0] < len(toks) and toks[idx[0]] == "&&":
            idx[0] += 1
            rhs = parse_unary()
            val = val and rhs
        return val

    def parse_unary():
        if idx[0] >= len(toks):
            raise ValueError("unexpected end")
        t = toks[idx[0]]
        if t == "!":
            idx[0] += 1
            return not parse_unary()
        if t == "(":
            idx[0] += 1
            val = parse_or()
            if idx[0] >= len(toks) or toks[idx[0]] != ")":
                raise ValueError("missing )")
            idx[0] += 1
            return val
        if isinstance(t, bool):
            idx[0] += 1
            return t
        raise ValueError("unexpected token")

    try:
        res = parse_or()
    except ValueError:
        return None
    return res if idx[0] == len(toks) else None


def active_source(text, version):
    """Strip inactive #ifdef/#ifndef/#if/#elif VERSION_* blocks so tools read only code compiled for version."""
    macro = "VERSION_" + re.sub(r"[^A-Z0-9]", "_", version.upper())
    out = []
    stack = []  # list of [is_version, parent_active, branch_active, seen_true]
    for line in text.split("\n"):
        s = line.strip()
        m_ifdef = re.match(r"^#\s*if(n)?def\s+(VERSION_\w+)\b", s)
        m_if = re.match(r"^#\s*if\b(.*)$", s)
        m_elif = re.match(r"^#\s*elif\b(.*)$", s)
        if m_ifdef:
            cond = (m_ifdef.group(2) == macro)
            if m_ifdef.group(1):
                cond = not cond
            parent = stack[-1][2] if stack else True
            stack.append([True, parent, parent and cond, cond])
            continue
        if m_if:
            cond = _eval_version_expr(m_if.group(1), macro)
            parent = stack[-1][2] if stack else True
            if cond is not None:
                stack.append([True, parent, parent and cond, cond])
                continue
            stack.append([False, parent, parent, True])
            if parent:
                out.append(line)
            continue
        if re.match(r"^#\s*if(n?def)?\b", s):
            parent = stack[-1][2] if stack else True
            stack.append([False, parent, parent, True])
            if parent:
                out.append(line)
            continue
        if re.match(r"^#\s*else\b", s) and stack:
            if stack[-1][0]:
                _, parent, _cur, seen = stack[-1]
                stack[-1][2] = parent and (not seen)
                stack[-1][3] = True
                continue
            if stack[-1][2]:
                out.append(line)
            continue
        if m_elif and stack and stack[-1][0]:
            raw = _eval_version_expr(m_elif.group(1), macro)
            if raw is not None:
                _, parent, _cur, seen = stack[-1]
                cond = raw and (not seen)
                stack[-1][2] = parent and cond
                stack[-1][3] = seen or raw
                continue
        if re.match(r"^#\s*endif\b", s) and stack:
            is_ver, _parent, cur, _seen = stack.pop()
            if is_ver:
                continue
            if cur:
                out.append(line)
            continue
        if not stack or stack[-1][2]:
            out.append(line)
    return "\n".join(out)


def report_version(root, cfg, version):
    v = cfg["version"][version]
    with open(find_rom(root, cfg, version), "rb") as f:
        elf = Elf(f.read())
    rom_size = len(elf.data)
    fallback = load_fallback(root, version)
    units = []
    with open(os.path.join(root, "versions", version, "units.tsv")) as f:
        next(f)
        for line in f:
            p, o, _n, sec, a, b = line.rstrip("\n").split("\t")
            if sec != "-":
                units.append((p, int(o), sec, int(a, 16), int(b, 16)))
    funcs = []
    with open(os.path.join(root, "versions", version, "symbol_addrs.txt")) as f:
        for line in f:
            m = re.match(r"(\S+) = 0x([0-9A-F]+); // type:func size:0x([0-9A-F]+)", line)
            if m:
                funcs.append((m.group(1), int(m.group(2), 16), int(m.group(3), 16)))
    funcs.sort(key=lambda t: t[1])

    stub_cache = {}

    def stub(p):
        if p not in stub_cache:
            with open(os.path.join(root, "src", p)) as f:
                stub_cache[p] = active_source(f.read(), version)
        return stub_cache[p]

    def is_fb(p, o):
        return p in fallback or ("%s.%d" % (p, o)) in fallback

    def whole(p, o):
        if p.endswith(HAND):
            return True
        if is_fb(p, o):
            return False
        return "__asm__" not in stub(p)

    done_objs = {(p, o) for p, o, *_ in units if whole(p, o)}
    done_units = {p for p, _o in done_objs}
    part = {}
    for p, o, sec, a, b in units:
        if (p, o) not in done_objs and not is_fb(p, o) and sec in CODE and "asm/%s" % p not in stub(p):
            part[p] = stub(p)
    fn_c = set()
    for n, a, _s in funcs:
        # Start at the declaration so a call inside a condition cannot match.
        definition = r"^[ \t]*(?!(?:else|return)\b)[A-Za-z_][\w\s*]*[\s*]%s\s*\([^;{]*\)\s*{" % re.escape(n)
        for p, o, sec, x, y in units:
            if (p in part and sec in CODE and x <= a < y
                    and re.search(definition, part[p], re.MULTILINE)):
                fn_c.add(n)
    hand_ranges = [(a, b) for p, o, sec, a, b in units if (p, o) in done_objs]
    hand_ranges += [(a, a + s) for n, a, s in funcs if n in fn_c]
    hand_code = sum(b - a for p, o, s, a, b in units if (p, o) in done_objs and s in CODE) + sum(
        s for n, a, s in funcs if n in fn_c)
    code_total = sum(b - a for _p, _o, s, a, b in units if s in CODE)
    data_total = sum(b - a for _p, _o, s, a, b in units if s in DATA)
    data_hand = sum(b - a for p, o, s, a, b in units if (p, o) in done_objs and s in DATA)
    hand_only = [(a, b) for p, _o, sec, a, b in units if p.endswith(HAND) and sec in CODE]
    asm_code = sum(b - a for a, b in hand_only)
    asm_fn = sum(1 for _n, a, _s in funcs if any(x <= a < y for x, y in hand_only))
    assert asm_code <= hand_code and asm_fn <= len(funcs)
    header = 52 + 32 * elf.phnum
    blobs_total = rom_size - header - code_total - data_total
    in_hand = lambda addr: any(a <= addr < b for a, b in hand_ranges)  # noqa: E731
    fn_hand = sum(1 for _n, a, _s in funcs if in_hand(a))
    disc = v["disc_id"].replace("_", "-").replace(".", "")
    release = v.get("release", "2.00")
    cart = {
        "id": disc, "version": version, "kind": "disc", "rom_size": rom_size,
        "code": {"matched": hand_code, "asm": asm_code, "total": code_total},
        "data": {"matched": data_hand, "total": data_total},
        "functions": {"matched": fn_hand, "asm": asm_fn, "total": len(funcs)},
        "blobs": {"decoded": 0, "total": blobs_total},
        "header": {"kind": "elf", "bytes": header, "entry_point": elf.entry, "name": "TIMESPLITTERS",
                   "game_id": disc, "country": v["region"], "release": release, "sections": elf.shnum,
                   "segments": elf.phnum},
    }

    text = elf.by_name[".text"]
    fns = []
    for n, a, s in funcs:
        path, line = None, None
        for p, o, sec, x, y in units:
            if sec in CODE and x <= a < y and not p.endswith(HAND) and ((p, o) in done_objs or n in fn_c):
                pat = re.compile(r"^[A-Za-z_][\w\s\*]*\b%s\s*\(" % re.escape(n))
                with open(os.path.join(root, "src", p)) as f:
                    raw_lines = f.read().split("\n")
                for i, text_line in enumerate(raw_lines, 1):
                    if pat.match(text_line) and not text_line.rstrip().endswith(";"):
                        path, line = "src/" + p, i
                        break
        fns.append([n, a - text.addr + text.offset, s, 100.0 if in_hand(a) else 0.0, path, line])
    data_spans = sorted((elf.by_name[sec].offset, elf.by_name[sec].offset + elf.by_name[sec].size) for sec in DATA)
    merged = []
    for a, b in data_spans:
        if merged and a <= merged[-1][1]:
            merged[-1][1] = max(merged[-1][1], b)
        else:
            merged.append([a, b])
    os.makedirs(os.path.join(root, "docs"), exist_ok=True)
    with open(os.path.join(root, "docs", "map-%s.json" % version), "w") as f:
        json.dump({"schema": 1, "version": version, "rom_size": rom_size, "fns": fns, "blobs": [],
                   "spans": {"data": merged, "platform": [[0, header]]}}, f)
        f.write("\n")

    rows, cells = 12, 180
    per = rom_size / (rows * cells)
    cover = [0.0] * (rows * cells)
    spans = [(a - text.addr + text.offset, b - text.addr + text.offset) for a, b in hand_ranges
             if text.addr <= a < text.addr + text.size]
    for sec in DATA:
        s = elf.by_name[sec]
        for p, o, us, a, b in units:
            if us == sec and (p, o) in done_objs:
                spans.append((a - s.addr + s.offset, b - s.addr + s.offset))
    for a, b in spans:
        c = int(a // per)
        while c * per < b and c < len(cover):
            lo, hi = max(a, c * per), min(b, (c + 1) * per)
            cover[c] += max(0, hi - lo) / per
            c += 1
    out = ['<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 720 %d" width="720" height="%d"><style>text{font:10px monospace;fill:#6b675c}.q0{fill:#d9d4c7}.q10{fill:#1b1a17}@media (prefers-color-scheme:dark){text{fill:#a8a293}.q0{fill:#4a463d}.q10{fill:#d6d0bd}}</style>'
           % (rows * 17 + 10, rows * 17 + 10)]
    for r in range(rows):
        out.append('<text x="0" y="%d">0x%06X</text>' % (10 + 17 * r, int(r * cells * per)))
    path0, path10 = [], []
    for i, c in enumerate(cover):
        r, k = divmod(i, cells)
        rect = "M%g %dh4v13h-4z" % (k * 4 + 0, r * 17)
        (path10 if c > 0.5 else path0).append(rect)
    out.append('<path class="q0" d="%s"/>' % "".join(path0))
    out.append('<path class="q10" d="%s"/>' % "".join(path10))
    out.append("</svg>")
    with open(os.path.join(root, "docs", "overview-%s.svg" % version), "w") as f:
        f.write("\n".join(out) + "\n")

    print("report (%s): code %d of %d, data %d of %d, functions %d of %d, blobs 0 of %d, rom %d"
          % (version, hand_code, code_total, data_hand, data_total, fn_hand, len(funcs), blobs_total, rom_size))
    return cart


def main():
    root = os.path.abspath(sys.argv[1])
    with open(os.path.join(root, "config.toml"), "rb") as f:
        cfg = tomllib.load(f)
    versions = sys.argv[2:] if len(sys.argv) > 2 else list(cfg["version"].keys())
    carts = [report_version(root, cfg, ver) for ver in versions]
    with open(os.path.join(root, "progress.json"), "w") as f:
        json.dump({"schema": 2, "carts": carts}, f, sort_keys=True)
        f.write("\n")

    width = max(len("all"), *(len(c["version"]) for c in carts)) + 2
    total_matched = sum(c["code"]["matched"] + c["data"]["matched"] for c in carts)
    total_rom = sum(c["rom_size"] for c in carts)
    top = [row("all", width, total_matched, total_rom, " bytes")]
    for c in carts:
        m = c["code"]["matched"] + c["data"]["matched"]
        top.append(row(c["version"], width, m, c["rom_size"], " bytes"))
    readme_ver = cfg.get("readme_map", carts[0]["version"])
    block = ["<!-- progress -->",
             "<pre>" + "<br>".join("<code>%s</code>" % t for t in top) + "</pre>",
             "",
             '<a href="https://itsmo.me/attic/cake-unbake/slus-20090/"><img src="docs/overview-%s.svg" width="720"></a>' % readme_ver]
    for c in carts:
        ver = c["version"]
        v = cfg["version"][ver]
        block.extend([
            "",
            "| %s (%s, %s). %s SHA256 `%s` |" % (ver, c["id"], v["region"], v["description"], v["sha256"]),
            "|---|",
            "| <pre><code>%s</code><br><code>%s</code><br><code>%s</code><br><code>%s</code></pre> |" % (
                row("code", 10, c["code"]["matched"], c["code"]["total"]),
                row("data", 10, c["data"]["matched"], c["data"]["total"]),
                row("functions", 10, c["functions"]["matched"], c["functions"]["total"]),
                row("blobs", 10, c["blobs"]["decoded"], c["blobs"]["total"])),
        ])
    block.append("<!-- /progress -->")
    path = os.path.join(root, "README.md")
    with open(path) as f:
        readme = f.read()
    new = re.sub(r"<!-- progress -->.*<!-- /progress -->", lambda m: "\n".join(block), readme, flags=re.S)
    with open(path, "w") as f:
        f.write(new)


if __name__ == "__main__":
    main()
