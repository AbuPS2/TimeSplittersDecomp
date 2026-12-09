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
    # The Sony assembler makes move as daddu rd,rs,zero. The GNU assembler makes or.
    body = [re.sub(r"^(\s*)move\t(\$\w+),(\$\w+)", r"\1daddu\t\2,\3,$0", l) for l in body]
    open(s, "w").write("\n".join(ext + body))
    subprocess.run(asm + [s, "-o", out], check=True)
    # The assembler is run for mips4, which leaves out the nop after mtc1 that the Sony assembler also leaves out.
    # The object then carries the flags of the other objects, so the linker accepts it.
    with open(out, "r+b") as f:
        f.seek(36)
        f.write(struct.pack("<I", 0x20924001))


if __name__ == "__main__":
    main()
