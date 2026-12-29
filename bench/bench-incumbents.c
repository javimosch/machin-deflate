// Baseline harness: compress a file at level 6 with libz and libdeflate.
// Usage: bench-incumbents <file> <reps>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <zlib.h>
#include <libdeflate.h>

static long now_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000L + ts.tv_nsec / 1000000L;
}

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: %s file reps\n", argv[0]); return 2; }
    FILE *f = fopen(argv[1], "rb");
    if (!f) { perror("open"); return 1; }
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    unsigned char *in = malloc(n);
    if (fread(in, 1, n, f) != (size_t)n) { perror("read"); return 1; }
    fclose(f);
    int reps = atoi(argv[2]);

    // zlib raw deflate level 6 (windowBits -15 = raw deflate, no zlib header)
    uLong bound = compressBound(n);
    unsigned char *out = malloc(bound);
    unsigned long best_sz = 0; long best_ms = 1L << 60;
    for (int i = 0; i < reps; i++) {
        z_stream zs; memset(&zs, 0, sizeof zs);
        deflateInit2(&zs, 6, Z_DEFLATED, -15, 8, Z_DEFAULT_STRATEGY);
        long t0 = now_ms();
        zs.next_in = in; zs.avail_in = n;
        zs.next_out = out; zs.avail_out = bound;
        deflate(&zs, Z_FINISH);
        unsigned long sz = zs.total_out;
        deflateEnd(&zs);
        long ms = now_ms() - t0;
        if (ms < best_ms) { best_ms = ms; best_sz = sz; }
    }
    printf("zlib-l6-raw:   %ldms  %lu bytes (%.4f ratio)\n", best_ms, best_sz, (double)best_sz / n);

    // libdeflate level 6
    struct libdeflate_compressor *c = libdeflate_alloc_compressor(6);
    size_t lbound = libdeflate_deflate_compress_bound(c, n);
    if (lbound > bound) { free(out); out = malloc(lbound); }
    best_ms = 1L << 60; size_t lbest = 0;
    for (int i = 0; i < reps; i++) {
        long t0 = now_ms();
        size_t sz = libdeflate_deflate_compress(c, in, n, out, lbound);
        long ms = now_ms() - t0;
        if (ms < best_ms) { best_ms = ms; lbest = sz; }
    }
    printf("libdeflate-l6: %ldms  %zu bytes (%.4f ratio)\n", best_ms, lbest, (double)lbest / n);
    printf("input: %ld bytes\n", n);
    return 0;
}
