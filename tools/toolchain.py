"""Download the EE compiler into ROOT/toolchain/ee-gcc and check it against its pinned SHA256.

    python3 -I tools/toolchain.py ROOT

The binary names the compiler's build tree (/usr/local/sce/ee/gcc, gcc2_compiled) and no version, so the 2.95.2
release of the decomp.me compiler set is the working choice. The archive holds Windows programs: run them with wine
(CC in local.mk).
"""
import hashlib
import io
import os
import sys
import tarfile
import urllib.request

URL = "https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.95.2-273a.tar.gz"
SHA256 = "ee9d9a7fccb59aebfa78a5587f6f8059660b91f705acddbc292ad2243c8e562e"


def main():
    root = os.path.abspath(sys.argv[1])
    dest = os.path.join(root, "toolchain", "ee-gcc")
    data = urllib.request.urlopen(URL, timeout=120).read()
    if hashlib.sha256(data).hexdigest() != SHA256:
        raise SystemExit("the download does not match its pinned sha256")
    os.makedirs(dest, exist_ok=True)
    with tarfile.open(fileobj=io.BytesIO(data)) as t:
        t.extractall(dest, filter="data")
    print("toolchain: %s" % dest)


if __name__ == "__main__":
    main()
