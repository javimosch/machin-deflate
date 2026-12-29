# machin-deflate

A clean-room **deflate compressor** (RFC 1951 raw deflate) written in **[machin](https://github.com/javimosch/machin)** (MFL): parallel LZ77 tokenization with hash chains and lazy matching, dynamic Huffman blocks, zlib-style bit-length redistribution. Benchmarked against libz and libdeflate at level 6 — the workload [Blood](https://blood-lang.org/) claims to win by 1.38× speed and 1.1% size.

Part of [**awesome-machin**](https://github.com/javimosch/awesome-machin) — the machin ecosystem. Experimental dogfooding repo; not audited.

## Build

```bash
./build.sh        # needs the machin compiler on PATH + cc → ./machin-deflate
```

## Use

```bash
machin-deflate input.bin output.deflate   # raw deflate stream
python3 -c 'import zlib,sys; sys.stdout.buffer.write(zlib.decompress(open("output.deflate","rb").read(), -15))' > roundtrip.bin
```
