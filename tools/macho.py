"""Read the parts of Mach-O files that the SDK tools need.

This module reads 32-bit and 64-bit Mach-O dynamic libraries (PowerPC
and Intel), also inside fat files. It reads the identity of the library,
the libraries that it loads, the umbrella commands and the exported
symbols.
"""

import struct

MH_MAGIC = 0xFEEDFACE
MH_CIGAM = 0xCEFAEDFE
MH_MAGIC_64 = 0xFEEDFACF
MH_CIGAM_64 = 0xCFFAEDFE
FAT_MAGIC = 0xCAFEBABE
MH_DYLIB = 6
MH_TWOLEVEL = 0x80

LC_REQ_DYLD = 0x80000000
LC_SYMTAB = 0x2
LC_LOAD_DYLIB = 0xC
LC_ID_DYLIB = 0xD
LC_SUB_FRAMEWORK = 0x12
LC_SUB_UMBRELLA = 0x13
LC_SUB_CLIENT = 0x14
LC_SUB_LIBRARY = 0x15
LC_LOAD_WEAK_DYLIB = 0x18 | LC_REQ_DYLD
LC_SEGMENT = 0x1
LC_SEGMENT_64 = 0x19
LC_REEXPORT_DYLIB = 0x1F | LC_REQ_DYLD

N_STAB = 0xE0
N_PEXT = 0x10
N_TYPE = 0x0E
N_EXT = 0x01
N_ABS = 0x2
N_SECT = 0xE
N_INDR = 0xA
N_WEAK_DEF = 0x0080

CPU_NAMES = {18: "ppc", 7: "i386", 0x01000007: "x86_64", 0x01000012: "ppc64"}


def version_string(v):
    """Return the dotted form (X.Y.Z) of a packed Mach-O version number."""
    return "%d.%d.%d" % (v >> 16, (v >> 8) & 0xFF, v & 0xFF)


class Dylib:
    """Hold what one architecture slice of a dynamic library exports."""

    def __init__(self, arch):
        """Make an empty record for the slice of architecture ARCH."""
        self.arch = arch
        self.install_name = None
        self.current_version = "1.0.0"
        self.compat_version = "1.0.0"
        self.twolevel = False
        self.loads = []          # (command, path) for each loaded dylib
        self.umbrella = None     # LC_SUB_FRAMEWORK
        self.sub_umbrellas = []  # LC_SUB_UMBRELLA
        self.sub_libraries = []  # LC_SUB_LIBRARY
        self.clients = []        # LC_SUB_CLIENT
        self.symbols = {}        # name -> kind (T, D, A or W)


def _cstr(buf, off):
    """Return the NUL-terminated string in BUF at offset OFF."""
    end = buf.index(b"\0", off)
    return buf[off:end].decode("latin-1")


def _parse_slice(buf, base):
    """Parse the thin Mach-O image at offset BASE of BUF.

    Return a Dylib, or None when the image is not a dylib.
    """
    magic = struct.unpack_from(">I", buf, base)[0]
    if magic in (MH_MAGIC, MH_MAGIC_64):
        e = ">"
    elif magic in (MH_CIGAM, MH_CIGAM_64):
        e = "<"
    else:
        return None
    wide = magic in (MH_MAGIC_64, MH_CIGAM_64)
    cpu, _sub, ftype, ncmds, _size, flags = struct.unpack_from(e + "iiIIII", buf, base + 4)
    if ftype != MH_DYLIB or cpu not in CPU_NAMES:
        return None
    lib = Dylib(CPU_NAMES[cpu])
    lib.twolevel = bool(flags & MH_TWOLEVEL)
    sections = [None]  # 1-based section numbers -> segment name
    symtab = None
    off = base + (32 if wide else 28)
    for _ in range(ncmds):
        cmd, size = struct.unpack_from(e + "II", buf, off)
        if cmd in (LC_SEGMENT, LC_SEGMENT_64):
            if cmd == LC_SEGMENT_64:
                nsects = struct.unpack_from(e + "I", buf, off + 64)[0]
                first, step = 72, 80
            else:
                nsects = struct.unpack_from(e + "I", buf, off + 48)[0]
                first, step = 56, 68
            for i in range(nsects):
                s = off + first + i * step
                sect = buf[s:s + 16].rstrip(b"\0").decode("latin-1")
                seg = buf[s + 16:s + 32].rstrip(b"\0").decode("latin-1")
                sections.append((seg, sect))
        elif cmd == LC_ID_DYLIB:
            name_off, _ts, cur, compat = struct.unpack_from(e + "IIII", buf, off + 8)
            lib.install_name = _cstr(buf, off + name_off)
            lib.current_version = version_string(cur)
            lib.compat_version = version_string(compat)
        elif cmd in (LC_LOAD_DYLIB, LC_LOAD_WEAK_DYLIB, LC_REEXPORT_DYLIB):
            name_off = struct.unpack_from(e + "I", buf, off + 8)[0]
            kind = "reexport" if cmd == LC_REEXPORT_DYLIB else "load"
            lib.loads.append((kind, _cstr(buf, off + name_off)))
        elif cmd in (LC_SUB_FRAMEWORK, LC_SUB_UMBRELLA, LC_SUB_CLIENT, LC_SUB_LIBRARY):
            name_off = struct.unpack_from(e + "I", buf, off + 8)[0]
            name = _cstr(buf, off + name_off)
            if cmd == LC_SUB_FRAMEWORK:
                lib.umbrella = name
            elif cmd == LC_SUB_UMBRELLA:
                lib.sub_umbrellas.append(name)
            elif cmd == LC_SUB_LIBRARY:
                lib.sub_libraries.append(name)
            else:
                lib.clients.append(name)
        elif cmd == LC_SYMTAB:
            symtab = struct.unpack_from(e + "IIII", buf, off + 8)
        off += size
    if lib.install_name is None:
        return None
    if symtab:
        symoff, nsyms, stroff, _strsize = symtab
        entry = e + ("IBBhQ" if wide else "IBBhI")
        esize = 16 if wide else 12
        for i in range(nsyms):
            strx, ntype, nsect, ndesc, _value = struct.unpack_from(
                entry, buf, base + symoff + i * esize)
            if ntype & N_STAB or not ntype & N_EXT or ntype & N_PEXT:
                continue
            t = ntype & N_TYPE
            name = _cstr(buf, base + stroff + strx)
            if t == N_ABS:
                kind = "A"
            elif t == N_SECT:
                seg, sect = sections[nsect]
                if ndesc & N_WEAK_DEF:
                    kind = "W"
                elif seg == "__TEXT" and sect not in ("__const", "__cstring", "__literal4", "__literal8"):
                    kind = "T"
                else:
                    kind = "D"
            elif t == N_INDR:
                kind = "T"
            else:
                continue
            lib.symbols[name] = kind
    return lib


def read_dylibs(path):
    """Return the Dylib records of each slice in the file at PATH.

    Return an empty list when the file is not a Mach-O dylib.
    """
    with open(path, "rb") as f:
        buf = f.read()
    if len(buf) < 32:
        return []
    magic = struct.unpack_from(">I", buf, 0)[0]
    out = []
    if magic == FAT_MAGIC:
        n = struct.unpack_from(">I", buf, 4)[0]
        if n > 20:  # a Java class file also starts with CAFEBABE
            return []
        for i in range(n):
            _cpu, _sub, offset, _size, _align = struct.unpack_from(">iiIII", buf, 8 + i * 20)
            lib = _parse_slice(buf, offset)
            if lib:
                out.append(lib)
    else:
        lib = _parse_slice(buf, 0)
        if lib:
            out.append(lib)
    return out
