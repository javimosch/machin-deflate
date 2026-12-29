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

## Benchmark — honest numbers vs the Blood claim

[Blood](https://blood-lang.org/) claims its deflate is **1.38× faster than libdeflate at level 6 and 1.1% smaller**. This repo is the clean-room machin entry (issue `machin-iid.4`). Corpus: 52.5 MB of real source code (`src50mb.txt` from machin-words). pve2 CT 203 (i5-13400T, 8 cores, quiet), best of 3–5.

| program | time | output size | note |
|---|---|---|---|
| zlib level 6 (raw) | 1041ms | 9,824,544 | reference implementation |
| libdeflate level 6 | **422ms** | 9,872,455 | the incumbent Blood beats |
| **machin-deflate** | **~530ms** | **9,844,606** | clean-room MFL |

Reading:

- **vs libdeflate: 1.26× slower, but 0.28% smaller output.** Blood claims both faster and smaller — that claim stands.
- **vs zlib: 1.96× faster, 0.2% larger.**
- One of the three columns goes machin's way: machin-deflate produces the *smallest* stream of the three measured against libdeflate, and it is nearly 2× faster than the zlib reference implementation. It does not beat libdeflate on speed.

How it's built:

1. **Parallel LZ77 tokenization** — one worker per core over contiguous byte ranges; matches may cross worker boundaries back into earlier input (single stream semantics), token counts and frequencies reported per worker.
2. **Hash chains + lazy matching** (32 KB circular window, chain depth 128) — zlib level-6-like parsing.
3. **Dynamic Huffman blocks** — O(n²)-merge tree build (cheap at ≤286 symbols), frequency-scaling when depth exceeds 15 bits (exact Kraft sum by construction), canonical codes pre-reversed so the emission loop is plain LSB-first bit writes.

Correctness: roundtrip-verified byte-identical against zlib inflate (`bench/roundtrip.py`), including the full 52.5 MB corpus.

## Caveats

- Single dynamic block per stream — no flushing/streaming API; memory usage is several× the input (token arrays). This is a benchmark artifact, not a general-purpose compression library.
- The ratio/time tradeoff sits between zlib and libdeflate — tune chain depth in `lz.src` if you want to shift it.
