#!/usr/bin/env bash
set -euo pipefail
MACHIN="${MACHIN:-machin}"
"$MACHIN" encode bits.src lz.src huff.src emit.src deflate.src > deflate.mfl
"$MACHIN" build deflate.mfl -o machin-deflate
echo "built ./machin-deflate"
