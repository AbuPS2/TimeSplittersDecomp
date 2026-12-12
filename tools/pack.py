"""Write the program from the linked objects and the dump's own container.

    python3 -I tools/pack.py DUMP_ELF LINKED_ELF OUTPUT [SHA256]

No linker writes the headers, .reginfo, .mdebug, .stab, .symtab, .strtab, .shstrtab or the 20 .DVP overlay
sections of the original again. They are the dump's bytes. The loaded sections the units hold (.text, .vutext,
.data, .rodata, .lit4, .sdata) are the linked objects' bytes, put at the dump's file offsets, and the two zeroed
sections (.sbss, .bss) must stand at the dump's address and size. The output equals the dump's program when
every unit rebuilds its bytes.
"""
import hashlib
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from elf import Elf  # noqa: E402

BUILT = [".text", ".vutext", ".data", ".rodata", ".lit4", ".sdata"]
ZEROED = [".sbss", ".bss"]


def main():
    if len(sys.argv) not in (4, 5):
        raise SystemExit(__doc__)
    dump_path, linked_path, out_path = sys.argv[1:4]
    with open(dump_path, "rb") as f:
        dump = Elf(f.read())
    with open(linked_path, "rb") as f:
        linked = Elf(f.read())
    out = bytearray(dump.data)
    for name in BUILT:
        d, s = dump.by_name[name], linked.by_name[name]
        if (d.addr, d.size) != (s.addr, s.size):
            raise SystemExit("%s: built at 0x%x size 0x%x, the dump has 0x%x size 0x%x" % (name, s.addr, s.size, d.addr, d.size))
        out[d.offset:d.offset + d.size] = linked.contents(s)
    for name in ZEROED:
        d, s = dump.by_name[name], linked.by_name[name]
        if (d.addr, d.size) != (s.addr, s.size):
            raise SystemExit("%s: built at 0x%x size 0x%x, the dump has 0x%x size 0x%x" % (name, s.addr, s.size, d.addr, d.size))
    os.makedirs(os.path.dirname(os.path.abspath(out_path)), exist_ok=True)
    with open(out_path, "wb") as f:
        f.write(out)
    digest = hashlib.sha256(out).hexdigest()
    print("%s %s" % (digest, out_path))
    if len(sys.argv) == 5 and digest != sys.argv[4]:
        raise SystemExit("sha256 differs from %s" % sys.argv[4])


if __name__ == "__main__":
    main()
