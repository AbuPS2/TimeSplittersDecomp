"""Minimal reader for 32 bit little endian ELF files: header, program headers and sections."""
import os
import struct


def find_rom(root, config, version):
    """Resolve the dump ELF path for a version, with legacy root fallback for us-2.0."""
    disc_id = config["version"][version]["disc_id"]
    path = os.path.join(root, "roms", version, disc_id)
    if os.path.isfile(path):
        return path
    if version == "us-2.0":
        legacy = os.path.join(root, "roms", disc_id)
        if os.path.isfile(legacy):
            return legacy
    return path


class Elf:
    def __init__(self, data):
        if data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 1:
            raise ValueError("not a 32 bit little endian ELF file")
        self.data = data
        (self.type, self.machine, _v, self.entry, self.phoff, self.shoff, self.flags, _eh, _phs, self.phnum,
         _shs, self.shnum, self.shstrndx) = struct.unpack_from("<HHIIIIIHHHHHH", data, 16)
        raw = [struct.unpack_from("<IIIIIIIIII", data, self.shoff + 40 * i) for i in range(self.shnum)]
        names = raw[self.shstrndx]
        self.sections = []
        for r in raw:
            end = data.index(b"\0", names[4] + r[0])
            name = data[names[4] + r[0]:end].decode("latin-1")
            self.sections.append(Section(name, *r[1:]))
        self.by_name = {}
        for s in self.sections:
            self.by_name.setdefault(s.name, s)

    def contents(self, section):
        if section.type == 8:
            return b""
        return self.data[section.offset:section.offset + section.size]


class Section:
    def __init__(self, name, type_, flags, addr, offset, size, link, info, align, entsize):
        self.name = name
        self.type = type_
        self.flags = flags
        self.addr = addr
        self.offset = offset
        self.size = size
        self.link = link
        self.info = info
        self.align = align
        self.entsize = entsize
