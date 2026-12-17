#!/usr/bin/env python3
"""Read files from an HFS+ partition in a UDIF (UDZO) disk image, and unpack
xar packages with pbzx or gzip payloads. Pure Python (zlib, bz2, lzma).

  dmgfs.py IMAGE ls PATH                 list a folder
  dmgfs.py IMAGE extract-pkg PKGPATH OUT PREFIX...
      unpack the Payload of the package at PKGPATH (in the image) into
      OUT, keeping only the entries whose path starts with a PREFIX and
      that are Mach-O files, symbolic links or folders.
"""
import bz2, lzma, plistlib, struct, sys, zlib, os, re, io


class UDIF:
    """Random access to one partition of a UDIF image."""

    def __init__(self, path, want="Apple_HFS"):
        """Open PATH and select the partition whose name contains WANT."""
        self.f = open(path, "rb")
        self.f.seek(-512, 2)
        k = self.f.read(512)
        assert k[:4] == b"koly"
        dfo = struct.unpack(">Q", k[0x18:0x20])[0]
        xoff, xlen = struct.unpack(">QQ", k[0xd8:0xe8])
        self.f.seek(xoff)
        pl = plistlib.loads(self.f.read(xlen))
        for b in pl["resource-fork"]["blkx"]:
            if want in b["Name"]:
                d = b["Data"]
                break
        else:
            raise SystemExit("no partition " + want)
        base = dfo + struct.unpack(">Q", d[24:32])[0]
        n = struct.unpack(">I", d[200:204])[0]
        self.chunks = []
        for i in range(n):
            t, _, sec, cnt, coff, clen = struct.unpack(">IIQQQQ", d[204 + 40 * i:244 + 40 * i])
            if t == 0xffffffff:
                break
            if t == 0x7ffffffe:
                continue
            self.chunks.append((sec * 512, cnt * 512, t, base + coff, clen))
        self.starts = [c[0] for c in self.chunks]
        self.cache = {}

    def _chunk(self, i):
        """Return the data of chunk I."""
        if i in self.cache:
            return self.cache[i]
        start, size, t, coff, clen = self.chunks[i]
        if t in (0, 2):
            data = bytes(size)
        else:
            self.f.seek(coff)
            raw = self.f.read(clen)
            if t == 1:
                data = raw
            elif t == 0x80000005:
                data = zlib.decompress(raw)
            elif t == 0x80000006:
                data = bz2.decompress(raw)
            else:
                raise SystemExit("chunk type %x" % t)
        if len(self.cache) > 64:
            self.cache.clear()
        self.cache[i] = data
        return data

    def read(self, off, n):
        """Read N bytes at offset OFF of the partition."""
        import bisect
        out = bytearray()
        while n > 0:
            i = bisect.bisect_right(self.starts, off) - 1
            start, size = self.chunks[i][0], self.chunks[i][1]
            data = self._chunk(i)
            p = off - start
            take = min(n, size - p)
            out += data[p:p + take]
            off += take
            n -= take
        return bytes(out)


class HFS:
    """A small read-only HFS+ reader (catalog and extents overflow B-trees)."""

    def __init__(self, dev):
        """Read the volume header of DEV (an object with read(off, n))."""
        self.dev = dev
        vh = dev.read(1024, 512)
        assert vh[:2] in (b"H+", b"HX"), vh[:2]
        self.bs = struct.unpack(">I", vh[40:44])[0]
        self.ext_fork = self._fork(vh[192:272])
        self.cat_fork = self._fork(vh[272:352])
        self.ext_overflow = {}
        self._load_overflow()

    @staticmethod
    def _fork(b):
        """Return (logical size, [(start block, count)]) of a fork record."""
        size = struct.unpack(">Q", b[0:8])[0]
        exts = [struct.unpack(">II", b[16 + 8 * i:24 + 8 * i]) for i in range(8)]
        return size, [e for e in exts if e[1]]

    def fork_read(self, fork, off, n, cnid=None, kind=0):
        """Read N bytes at OFF of a fork (size, extents)."""
        size, exts = fork
        if cnid is not None:
            exts = exts + self.ext_overflow.get((cnid, kind), [])
        n = min(n, size - off)
        out = bytearray()
        pos = 0
        for start, cnt in exts:
            elen = cnt * self.bs
            if off < pos + elen and n > 0:
                p = off - pos
                take = min(n, elen - p)
                out += self.dev.read(start * self.bs + p, take)
                off += take
                n -= take
            pos += elen
        assert n <= 0, "short read"
        return bytes(out)

    def _nodes(self, fork, cnid):
        """Yield the leaf nodes of a B-tree file."""
        hdr = self.fork_read(fork, 0, 512, cnid)
        nsize = struct.unpack(">H", hdr[14 + 18:14 + 20])[0]
        first_leaf = struct.unpack(">I", hdr[14 + 10:14 + 14])[0]
        node = first_leaf
        while node:
            data = self.fork_read(fork, node * nsize, nsize, cnid)
            flink, _, kind, _, nrec = struct.unpack(">IIbBH", data[:12])
            offs = [struct.unpack(">H", data[nsize - 2 * (i + 1):nsize - 2 * i])[0] for i in range(nrec + 1)]
            yield [data[offs[i]:offs[i + 1]] for i in range(nrec)]
            node = flink

    def _load_overflow(self):
        """Read every record of the extents overflow file."""
        if not self.ext_fork[0]:
            return
        for recs in self._nodes(self.ext_fork, 3):
            for r in recs:
                klen, ftype, _, fid, sblock = struct.unpack(">HBBII", r[:12])
                body = r[2 + klen:]
                exts = [struct.unpack(">II", body[8 * i:8 * i + 8]) for i in range(8)]
                self.ext_overflow.setdefault((fid, ftype), []).extend(e for e in exts if e[1])

    def catalog(self):
        """Return dict: parent CNID -> list of (name, kind, record)."""
        if hasattr(self, "_cat"):
            return self._cat
        cat = {}
        for recs in self._nodes(self.cat_fork, 4):
            for r in recs:
                klen = struct.unpack(">H", r[:2])[0]
                parent = struct.unpack(">I", r[2:6])[0]
                nlen = struct.unpack(">H", r[6:8])[0]
                name = r[8:8 + 2 * nlen].decode("utf-16-be")
                body = r[2 + klen:]
                rtype = struct.unpack(">h", body[:2])[0]
                if rtype in (1, 2):
                    cat.setdefault(parent, []).append((name, rtype, body))
        self._cat = cat
        return cat

    def lookup(self, path):
        """Return (kind, record) of PATH."""
        cnid = 2
        rec = None
        for part in [p for p in path.split("/") if p]:
            for name, kind, body in self.catalog().get(cnid, []):
                if name == part:
                    rec = (kind, body)
                    cnid = struct.unpack(">I", body[8:12])[0]
                    break
            else:
                raise SystemExit("not found: " + path)
        return rec, cnid

    def ls(self, path):
        """List the folder PATH."""
        _, cnid = self.lookup(path)
        for name, kind, body in sorted(self.catalog().get(cnid, [])):
            size = struct.unpack(">Q", body[88:96])[0] if kind == 2 else 0
            print("%s %12d %s" % ("d" if kind == 1 else "f", size, name))

    def open(self, path):
        """Return a file-like reader for the data fork of PATH."""
        (kind, body), cnid = self.lookup(path)
        assert kind == 2
        return ForkFile(self, self._fork(body[88:168]), cnid)


class ForkFile(io.RawIOBase):
    """A seekable read-only file over an HFS+ data fork."""

    def __init__(self, hfs, fork, cnid):
        """Read the FORK (size, extents) of the file CNID of the volume HFS."""
        self.hfs, self.fork, self.cnid, self.pos = hfs, fork, cnid, 0

    def readable(self):
        """Return True: the file can be read."""
        return True

    def seekable(self):
        """Return True: the file can seek."""
        return True

    def seek(self, off, whence=0):
        """Move to OFF from the start, the current position or the end (WHENCE 0, 1, 2)."""
        self.pos = off if whence == 0 else (self.pos + off if whence == 1 else self.fork[0] + off)
        return self.pos

    def tell(self):
        """Return the current position."""
        return self.pos

    def read(self, n=-1):
        """Read N bytes (all the rest when N is negative)."""
        if n < 0:
            n = self.fork[0] - self.pos
        d = self.hfs.fork_read(self.fork, self.pos, n, self.cnid)
        self.pos += len(d)
        return d

    def readinto(self, b):
        """Read into the buffer B and return the count of bytes read."""
        d = self.read(len(b))
        b[:len(d)] = d
        return len(d)


def pbzx_chunk(data):
    """Return the contents of one pbzx chunk (xz data, or stored data)."""
    return lzma.decompress(data) if data[:6] == b"\xfd7zXZ\x00" else data


def xar_payload(f):
    """Yield the decompressed bytes of the Payload of the xar package F, in pieces."""
    hdr = f.read(28)
    assert hdr[:4] == b"xar!", hdr[:4]
    hsize, ver, tclen, tulen = struct.unpack(">HHQQ", hdr[4:24])
    f.seek(hsize)
    toc = zlib.decompress(f.read(tclen)).decode()
    heap = hsize + tclen
    m = re.search(r"<name>Payload</name>", toc)
    if not m:
        # A file element can have <data> before <name>.
        pass
    # Find the <file> element of Payload.
    for fe in re.finditer(r"<file id=\"\d+\">(.*?)</file>", toc, re.S):
        body = fe.group(1)
        if re.search(r"<name>Payload</name>", body) and "<file " not in body:
            off = int(re.search(r"<offset>(\d+)</offset>", body).group(1))
            length = int(re.search(r"<length>(\d+)</length>", body).group(1))
            enc = re.search(r'<encoding style="([^"]+)"', body).group(1)
            break
    else:
        raise SystemExit("no Payload")
    f.seek(heap + off)
    head = f.read(4)
    f.seek(heap + off)
    if head == b"pbzx":
        f.read(12)
        while True:
            h = f.read(16)
            if len(h) < 16:
                return
            _, size = struct.unpack(">QQ", h)
            data = f.read(size)
            yield pbzx_chunk(data)
    else:
        remaining = length
        d = zlib.decompressobj(16 + zlib.MAX_WBITS) if head[:2] == b"\x1f\x8b" else None
        if d is None and "bzip2" in enc:
            d = bz2.BZ2Decompressor()
        while remaining > 0:
            chunk = f.read(min(remaining, 1 << 22))
            remaining -= len(chunk)
            yield d.decompress(chunk) if d else chunk


MACHO = (b"\xfe\xed\xfa\xce", b"\xce\xfa\xed\xfe", b"\xfe\xed\xfa\xcf", b"\xcf\xfa\xed\xfe",
         b"\xca\xfe\xba\xbe")


class Cpio:
    """An odc cpio reader that takes data in pieces and keeps selected entries."""

    def __init__(self, out, prefixes, state):
        """Set the output folder, the prefixes and the saved STATE."""
        self.out, self.prefixes = out, prefixes
        self.buf = bytearray()
        self.entry = state.get("entry")
        self.count = state.get("count", 0)
        self.done = False

    def _finish(self, e, data):
        """Write the entry E with contents DATA when it is a kept file."""
        dest = os.path.join(self.out, e["rel"])
        kind = e["mode"] & 0o170000
        if kind == 0o040000:
            os.makedirs(dest, exist_ok=True)
        elif kind == 0o120000:
            os.makedirs(os.path.dirname(dest), exist_ok=True)
            if os.path.lexists(dest):
                os.remove(dest)
            os.symlink(data.decode(), dest)
        elif kind == 0o100000 and data[:4] in MACHO:
            os.makedirs(os.path.dirname(dest), exist_ok=True)
            with open(dest, "wb") as g:
                g.write(data)
            self.count += 1

    def feed(self, piece):
        """Process as much of the stream as PIECE makes complete."""
        self.buf += piece
        while not self.done:
            if self.entry is None:
                if len(self.buf) < 76:
                    return
                h = bytes(self.buf[:76])
                assert h[:6] == b"070707", h[:6]
                nlen = int(h[59:65], 8)
                if len(self.buf) < 76 + nlen:
                    return
                name = bytes(self.buf[76:76 + nlen - 1]).decode("utf-8", "replace")
                del self.buf[:76 + nlen]
                if name == "TRAILER!!!":
                    self.done = True
                    return
                rel = name[2:] if name.startswith("./") else name
                keep = any(rel.startswith(p) for p in self.prefixes)
                self.entry = {"rel": rel, "mode": int(h[18:24], 8),
                              "size": int(h[65:76], 8), "keep": keep}
            e = self.entry
            if e["keep"]:
                if len(self.buf) < e["size"]:
                    return
                self._finish(e, bytes(self.buf[:e["size"]]))
                del self.buf[:e["size"]]
            else:
                take = min(e["size"], len(self.buf))
                del self.buf[:take]
                e["size"] -= take
                if e["size"]:
                    return
            self.entry = None


def unpack_cpio(pieces, out, prefixes):
    """Unpack the odc cpio stream PIECES into OUT, keeping PREFIXES."""
    cp = Cpio(out, prefixes, {})
    for piece in pieces:
        cp.feed(piece)
        if cp.done:
            break
    print("wrote %d Mach-O files" % cp.count)


def main():
    """Run the command line."""
    img, cmd = sys.argv[1], sys.argv[2]
    hfs = HFS(UDIF(img))
    if cmd == "ls":
        hfs.ls(sys.argv[3])
    elif cmd == "extract-pkg":
        f = io.BufferedReader(hfs.open(sys.argv[3]), 1 << 20)
        unpack_cpio(xar_payload(f), sys.argv[4], sys.argv[5:])


if __name__ == "__main__":
    main()
