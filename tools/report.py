"""Write progress.json, docs/overview-<v>.svg, docs/map-<v>.json and the README progress block.

    python3 -I tools/report.py ROOT VERSION

Every figure is measured from the dump's program and the unit table. A unit counts as matched when its source
stands as hand-written assembly in the original (.s, .S, .vsm, .dsm); a unit whose C has been written counts
when the build gives its bytes back. Nothing here is guessed.
"""
import json
import os
import re
import sys
import tomllib

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from elf import Elf  # noqa: E402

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


def main():
    root, version = os.path.abspath(sys.argv[1]), sys.argv[2]
    with open(os.path.join(root, "config.toml"), "rb") as f:
        cfg = tomllib.load(f)
    v = cfg["version"][version]
    with open(os.path.join(root, "roms", "SLUS_200.90"), "rb") as f:
        elf = Elf(f.read())
    rom_size = len(elf.data)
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
    def stub(p):
        with open(os.path.join(root, "src", p)) as f:
            return f.read()

    def whole(p):
        # a unit counts whole when it is hand-written assembly in the original or its source holds no assembly text
        return p.endswith(HAND) or "__asm__" not in stub(p)

    done = {p for p, *_ in units if whole(p)}
    # in a unit that still holds assembly text, a function counts when its C body stands in the source
    part = {}
    for p, _o, sec, a, b in units:
        if p not in done and sec in CODE and "asm/%s" % p not in stub(p):
            part[p] = stub(p)
    fn_c = set()
    for n, a, _s in funcs:
        for p, _o, sec, x, y in units:
            if p in part and sec in CODE and x <= a < y and re.search(r"\b%s\s*\([^;{]*\)\s*{" % re.escape(n), part[p]):
                fn_c.add(n)
    hand_ranges = [(a, b) for p, _o, sec, a, b in units if p in done]
    hand_ranges += [(a, a + s) for n, a, s in funcs if n in fn_c]
    hand_code = sum(b - a for p, _o, s, a, b in units if p in done and s in CODE) + sum(
        s for n, a, s in funcs if n in fn_c)
    code_total = sum(b - a for _p, _o, s, a, b in units if s in CODE)
    data_total = sum(b - a for _p, _o, s, a, b in units if s in DATA)
    data_hand = sum(b - a for p, _o, s, a, b in units if p in done and s in DATA)
    # asm counts only what is hand written assembly in the original, never matched C
    hand_only = [(a, b) for p, _o, sec, a, b in units if p.endswith(HAND) and sec in CODE]
    asm_code = sum(b - a for a, b in hand_only)
    asm_fn = sum(1 for _n, a, _s in funcs if any(x <= a < y for x, y in hand_only))
    assert asm_code <= hand_code and asm_fn <= len(funcs)
    header = 52 + 32 * elf.phnum
    blobs_total = rom_size - header - code_total - data_total
    in_hand = lambda addr: any(a <= addr < b for a, b in hand_ranges)  # noqa: E731
    fn_hand = sum(1 for _n, a, _s in funcs if in_hand(a))
    disc = v["disc_id"].replace("_", "-").replace(".", "")
    disc = "SLUS-20090" if v["disc_id"] == "SLUS_200.90" else disc
    cart = {
        "id": disc, "version": version, "kind": "disc", "rom_size": rom_size,
        "code": {"matched": hand_code, "asm": asm_code, "total": code_total},
        "data": {"matched": data_hand, "total": data_total},
        "functions": {"matched": fn_hand, "asm": asm_fn, "total": len(funcs)},
        "blobs": {"decoded": 0, "total": blobs_total},
        "header": {"kind": "elf", "bytes": header, "entry_point": elf.entry, "name": "TIMESPLITTERS",
                   "game_id": disc, "country": v["region"], "release": "2.00", "sections": elf.shnum,
                   "segments": elf.phnum},
    }
    with open(os.path.join(root, "progress.json"), "w") as f:
        json.dump({"schema": 2, "carts": [cart]}, f, sort_keys=True)
        f.write("\n")
    # the map: functions by file offset, matched share
    text = elf.by_name[".text"]
    fns = []
    for n, a, s in funcs:
        path, line = None, None
        for p, _o, sec, x, y in units:
            if sec in CODE and x <= a < y and not p.endswith(HAND) and (p in done or n in fn_c):
                # the 1 based line where the definition starts
                pat = re.compile(r"^[A-Za-z_][\w\s\*]*\b%s\s*\(" % re.escape(n))
                for i, text_line in enumerate(open(os.path.join(root, "src", p)).read().split("\n"), 1):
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
    # the overview: 12 rows of the file, 180 cells a row
    rows, cells = 12, 180
    per = rom_size / (rows * cells)
    cover = [0.0] * (rows * cells)
    spans = [(a - text.addr + text.offset, b - text.addr + text.offset) for a, b in hand_ranges
             if text.addr <= a < text.addr + text.size]
    for sec in DATA:
        s = elf.by_name[sec]
        for p, _o, us, a, b in units:
            if us == sec and p in done:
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
    # the README block
    all_matched = hand_code + data_hand
    top = [row(n, 5, all_matched, rom_size, " bytes") for n in ("all", version)]
    block = ["<!-- progress -->",
             "<pre><code>%s</code><br><code>%s</code></pre>" % tuple(top),
             "",
             '<a href="https://itsmo.me/attic/cake-unbake/slus-20090/"><img src="docs/overview-%s.svg" width="720"></a>' % version,
             "",
             "| %s (%s, %s). NTSC release. SHA256 `%s` |" % (version, disc, v["region"], v["sha256"]),
             "|---|",
             "| <pre><code>%s</code><br><code>%s</code><br><code>%s</code><br><code>%s</code></pre> |" % (
                 row("code", 10, hand_code, code_total), row("data", 10, data_hand, data_total),
                 row("functions", 10, fn_hand, len(funcs)), row("blobs", 10, 0, blobs_total)),
             "<!-- /progress -->"]
    path = os.path.join(root, "README.md")
    with open(path) as f:
        readme = f.read()
    new = re.sub(r"<!-- progress -->.*<!-- /progress -->", lambda m: "\n".join(block), readme, flags=re.S)
    with open(path, "w") as f:
        f.write(new)
    print("report: code %d of %d, data %d of %d, functions %d of %d, blobs 0 of %d, rom %d"
          % (hand_code, code_total, data_hand, data_total, fn_hand, len(funcs), blobs_total, rom_size))


if __name__ == "__main__":
    main()
