#!/usr/bin/env python3
"""Unpack a pbzx package payload in steps that each stop after a time limit.

  pkgstep.py IMAGE PKGPATH OUT SECONDS PREFIX...

Each run continues from the state in OUT.state and saves the state again
before it stops. It prints "done" when the payload ends. Use this when a
host stops background processes, so that one long run is not possible.
"""
import json, os, re, struct, sys, time, zlib
from multiprocessing import Pool

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import dmgfs


def _xz(data):
    """Decompress one pbzx chunk."""
    return dmgfs.pbzx_chunk(data)


def payload_start(f):
    """Return the offset of the pbzx Payload of the xar package F."""
    hdr = f.read(28)
    assert hdr[:4] == b"xar!"
    hsize, _, tclen, _ = struct.unpack(">HHQQ", hdr[4:24])
    f.seek(hsize)
    toc = zlib.decompress(f.read(tclen)).decode()
    for fe in re.finditer(r"<file id=\"\d+\">(.*?)</file>", toc, re.S):
        body = fe.group(1)
        if "<name>Payload</name>" in body and "<file " not in body:
            off = int(re.search(r"<offset>(\d+)</offset>", body).group(1))
            return hsize + tclen + off
    raise SystemExit("no Payload")


def main():
    """Run one step."""
    img, pkg, out, secs = sys.argv[1:5]
    prefixes = sys.argv[5:]
    stop = time.time() + float(secs)
    sfile, bfile = out + ".state", out + ".buf"
    state = json.load(open(sfile)) if os.path.exists(sfile) else {}
    if state.get("done"):
        print("done", state.get("count"))
        return
    hfs = dmgfs.HFS(dmgfs.UDIF(img))
    f = hfs.open(pkg)
    if "pos" not in state:
        start = payload_start(f)
        f.seek(start)
        assert f.read(4) == b"pbzx"
        state["pos"] = start + 12
    cp = dmgfs.Cpio(out, prefixes, state)
    if os.path.exists(bfile):
        cp.buf = bytearray(open(bfile, "rb").read())
    pos = state["pos"]
    total = f.fork[0]
    with Pool(4) as pool:
        while time.time() < stop and not cp.done:
            batch = []
            for _ in range(8):
                f.seek(pos)
                h = f.read(16)
                if len(h) < 16:
                    break
                size = struct.unpack(">QQ", h)[1]
                batch.append(f.read(size))
                pos += 16 + size
            if not batch:
                cp.done = True
                break
            for piece in pool.map(_xz, batch):
                cp.feed(piece)
    state.update(pos=pos, entry=cp.entry, count=cp.count, done=cp.done)
    with open(bfile, "wb") as g:
        g.write(cp.buf)
    json.dump(state, open(sfile, "w"))
    print("pos %d of %d (%.1f%%), %d Mach-O files%s" % (
        pos, total, 100.0 * pos / total, cp.count, ", done" if cp.done else ""))


if __name__ == "__main__":
    main()
