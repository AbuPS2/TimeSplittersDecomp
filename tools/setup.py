"""Make the program from the owner's own dump.

    python3 -I tools/setup.py ROOT

Looks in ROOT/roms/ (or the folder named by the TS_DUMP variable) for, in this order:
  SLUS_200.90                the program itself
  *.cue, *.bin, *.iso        a disc image (raw 2352 byte sectors or plain 2048 byte sectors)
  *.chd                      a CHD, read with `chdman extractcd` (the CHDMAN variable names it)
It writes ROOT/roms/SLUS_200.90, checked against the SHA256 of config.toml. Nothing here is tracked.
"""
import glob
import hashlib
import os
import shutil
import struct
import subprocess
import sys
import tomllib

NAME = "SLUS_200.90"


class Volume:
    """ISO 9660 volume of a disc image."""

    SYNC = b"\x00" + b"\xff" * 10 + b"\x00"

    def __init__(self, path):
        self.f = open(path, "rb")
        head = self.f.read(32)
        if head[:12] == self.SYNC:
            self.sector_size, self.user = 2352, (16 if head[15] == 1 else 24)
        else:
            self.sector_size, self.user = 2048, 0
        pvd = self.sector(16)
        if pvd[1:6] != b"CD001":
            raise SystemExit("%s holds no ISO 9660 volume" % path)
        self.root = struct.unpack_from("<II", pvd, 158)

    def sector(self, lba):
        self.f.seek(lba * self.sector_size + self.user)
        return self.f.read(2048)

    def extent(self, lba, length):
        return b"".join(self.sector(lba + i) for i in range((length + 2047) // 2048))[:length]

    def find(self, want, lba=None, length=None, prefix=""):
        lba, length = (lba, length) if lba is not None else self.root
        data = self.extent(lba, length)
        i = 0
        while i < len(data):
            rl = data[i]
            if rl == 0:
                i = (i // 2048 + 1) * 2048
                continue
            rec = data[i:i + rl]
            i += rl
            ext, dlen = struct.unpack_from("<I", rec, 2)[0], struct.unpack_from("<I", rec, 10)[0]
            name = rec[33:33 + rec[32]]
            if name in (b"\x00", b"\x01"):
                continue
            path = (prefix + name.decode("latin-1").split(";")[0]).upper()
            if rec[25] & 2:
                hit = self.find(want, ext, dlen, path + "/")
                if hit:
                    return hit
            elif path == want:
                return ext, dlen
        return None

    def read(self, want):
        hit = self.find(want)
        if not hit:
            raise SystemExit("%s is not in the volume" % want)
        return self.extent(*hit)


def main():
    root = os.path.abspath(sys.argv[1])
    with open(os.path.join(root, "config.toml"), "rb") as f:
        config = tomllib.load(f)
    want = config["version"]["us"]["sha256"]
    folder = os.environ.get("TS_DUMP") or os.path.join(root, "roms")
    out = os.path.join(root, "roms", NAME)

    def done(data):
        digest = hashlib.sha256(data).hexdigest()
        if digest != want:
            raise SystemExit("the program of this dump has sha256 %s, config.toml names %s" % (digest, want))
        os.makedirs(os.path.dirname(out), exist_ok=True)
        with open(out, "wb") as f:
            f.write(data)
        print("setup: %s, %d bytes, sha256 %s" % (out, len(data), digest))

    if os.path.isfile(os.path.join(folder, NAME)):
        with open(os.path.join(folder, NAME), "rb") as f:
            return done(f.read())
    for pattern in ("*.cue", "*.bin", "*.iso"):
        for image in sorted(glob.glob(os.path.join(folder, pattern))):
            if image.endswith(".cue"):
                image = image[:-4] + ".bin"
                if not os.path.isfile(image):
                    continue
            return done(Volume(image).read(NAME))
    for chd in sorted(glob.glob(os.path.join(folder, "*.chd"))):
        chdman = os.environ.get("CHDMAN") or shutil.which("chdman")
        if not chdman:
            raise SystemExit("a CHD needs chdman (the mame-tools package); set CHDMAN or put it on PATH")
        work = os.path.join(root, "build", "disc")
        os.makedirs(work, exist_ok=True)
        cue, binary = os.path.join(work, "disc.cue"), os.path.join(work, "disc.bin")
        subprocess.run([chdman, "extractcd", "-f", "-i", chd, "-o", cue, "-ob", binary], check=True)
        try:
            return done(Volume(binary).read(NAME))
        finally:
            for p in (cue, binary):
                if os.path.exists(p):
                    os.remove(p)
    raise SystemExit("no dump found in %s: put %s, a disc image or a CHD there" % (folder, NAME))


if __name__ == "__main__":
    main()
