"""Tests of the committed tree. They need no dump.

    python3 -I tools/test_tree.py ROOT

Fails when a file of the unit table is missing from src/, when src/ holds a file the table lacks, when two
objects claim one address, when the pieces of a section do not tile it, or when a stub names another object's
assembly.
"""
import os
import re
import sys


def main():
    root = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else "."
    v = os.path.join(root, "versions", "us")
    errors = []
    sections = {}
    with open(os.path.join(v, "sections.tsv")) as f:
        next(f)
        for line in f:
            n, a, s, _k = line.split()
            sections[n] = (int(a, 16), int(s))
    objects, pieces = {}, {n: [] for n in sections}
    with open(os.path.join(v, "units.tsv")) as f:
        next(f)
        for line in f:
            p, o, _n, sec, a, b = line.rstrip("\n").split("\t")
            objects.setdefault((p, int(o)), [])
            if sec != "-":
                objects[(p, int(o))].append(sec)
                pieces[sec].append((int(a, 16), int(b, 16), p, int(o)))
    paths = {p for p, _o in objects}
    on_disk = set()
    for d, _dirs, files in os.walk(os.path.join(root, "src")):
        for fn in files:
            on_disk.add(os.path.relpath(os.path.join(d, fn), os.path.join(root, "src")))
    for p in sorted(paths - on_disk):
        errors.append("missing from src/: %s" % p)
    for p in sorted(on_disk - paths):
        errors.append("src/ file the unit table lacks: %s" % p)
    for sec, (addr, size) in sections.items():
        cur = addr
        for a, b, p, o in sorted(pieces[sec]):
            if a < cur:
                errors.append("two objects claim 0x%08x in %s: %s object %d" % (a, sec, p, o))
            elif a > cur:
                errors.append("%s has no object for 0x%08x to 0x%08x" % (sec, cur, a))
            if b <= a:
                errors.append("empty piece in %s: %s object %d" % (sec, p, o))
            cur = max(cur, b)
        if cur != addr + size:
            errors.append("%s ends at 0x%08x, the program's ends at 0x%08x" % (sec, cur, addr + size))
    inc = re.compile(r'\.include "asm/([^"]+)\.(\d+)\.s"')
    for p in sorted(paths & on_disk):
        with open(os.path.join(root, "src", p)) as f:
            text = f.read()
        found = {(m.group(1), int(m.group(2))) for m in inc.finditer(text)}
        want = {(q, o) for (q, o), secs in objects.items() if q == p and secs}
        if found and found != want:
            errors.append("%s includes the assembly of other objects" % p)
    pj = os.path.join(root, "progress.json")
    if os.path.exists(pj):
        import json
        for c in json.load(open(pj))["carts"]:
            for k in ("code", "functions"):
                if c[k]["asm"] > c[k]["matched"]:
                    errors.append("progress.json %s asm exceeds matched" % k)
    mp = os.path.join(root, "docs", "map-us.json")
    if os.path.exists(mp):
        import json
        m = json.load(open(mp))
        size = m.get("rom_size", 0)
        if m.get("schema") != 1:
            errors.append("docs/map-us.json is not schema 1")
        for r in m.get("fns", []):
            if len(r) != 6:
                errors.append("map row of %s has %d fields" % (r[0], len(r)))
                continue
            n, rom, sz, pc, path, line = r
            if not (0 <= pc <= 100) or rom + sz > size:
                errors.append("map function %s is out of range" % n)
            if (path is None) != (line is None):
                errors.append("map function %s has a path without a line or the reverse" % n)
            if path:
                try:
                    text = open(os.path.join(root, path)).read().split("\n")[line - 1]
                except (OSError, IndexError):
                    text = ""
                if not re.search(r"\b%s\s*\(" % re.escape(n), text):
                    errors.append("map function %s does not start at %s line %s" % (n, path, line))
        for kind in ("data", "platform"):
            for a, b in m.get("spans", {}).get(kind, []):
                if not 0 <= a <= b <= size:
                    errors.append("map span %s %s-%s is outside the ROM" % (kind, a, b))
        # The site's cake.js comes from the caller: SITE_CAKE_JS or the first argument.
        site = os.environ.get("SITE_CAKE_JS") or (sys.argv[2] if len(sys.argv) > 2 else "")
        import shutil
        import subprocess
        if not (site and shutil.which("node") and os.path.exists(site)):
            print("test_tree: parseMap check skipped, no SITE_CAKE_JS or readable cake.js given")
        else:
            js = ("import(%r).then(m=>{m.parseMap(JSON.parse(require('fs').readFileSync(%r,'utf8')))})"
                  ".catch(e=>{console.error(e.message);process.exit(1)})" % ("file://" + site, mp))
            r = subprocess.run(["node", "-e", js], capture_output=True, text=True)
            if r.returncode:
                errors.append("the site's parseMap refuses the map: " + r.stderr.strip()[:200])
    for e in errors:
        print("test_tree: " + e)
    if errors:
        raise SystemExit(1)
    originals = sum(1 for (p, _o) in objects if not p.startswith("leftover/"))
    print("test_tree: %d objects (%d of original files), %d files, every section tiled, no address claimed twice"
          % (len(objects), originals, len(paths)))


if __name__ == "__main__":
    main()
