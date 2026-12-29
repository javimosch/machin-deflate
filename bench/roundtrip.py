#!/usr/bin/env python3
"""Compress with machin-deflate, decompress with zlib raw, compare."""
import subprocess, sys, zlib, os

def check(binary, src, tag):
    tmp_in = f"/tmp/rt-{tag}.bin"
    tmp_out = f"/tmp/rt-{tag}.def"
    open(tmp_in, "wb").write(src)
    subprocess.run([binary, tmp_in, tmp_out], check=True, capture_output=True)
    try:
        out = zlib.decompress(open(tmp_out, "rb").read(), -15)
    except Exception as e:
        print(f"{tag}: DECOMPRESS ERR {e} ({os.path.getsize(tmp_out)} bytes def)")
        return False
    ok = out == src
    print(f"{tag}: {'OK' if ok else 'MISMATCH'} in={len(src)} def={os.path.getsize(tmp_out)}")
    return ok

if __name__ == "__main__":
    binary = sys.argv[1] if len(sys.argv) > 1 else "./machin-deflate"
    import random
    random.seed(1)
    check(binary, b"hello hello hello world world abcabcabc", "small")
    check(binary, bytes(random.randrange(256) for _ in range(100)), "rand100")
    check(binary, b"a" * 100, "rep100")
    check(binary, b"abc" * 1000, "abc3000")
    check(binary, open("/etc/passwd", "rb").read(), "passwd")
    big = open(sys.argv[2], "rb").read() if len(sys.argv) > 2 else None
    if big:
        check(binary, big, "big")
