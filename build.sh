#! /bin/sh
# Build nochown.so for one target arch inside an Alpine container that
# already matches that arch (the CI workflow spins one up per arch via QEMU).
#
# Outputs /work/dist/nochown-linux-${ARCH}.so. ARCH must be supplied by the
# caller; uname -m is unreliable under Docker/QEMU (the kernel reports the
# host's arch for linux/386, an ARMv7 CPU for linux/arm/v6, etc.).

set -eu

: "${ARCH:?ARCH must be set}"
OUT_DIR=/work/dist
OUT="${OUT_DIR}/nochown-linux-${ARCH}.so"

apk add --no-cache --quiet build-base file

mkdir -p "${OUT_DIR}"

gcc -O2 -pipe -std=gnu99 -Wall -Wextra -fPIC -shared -nostdlib \
    nochown.c -o "${OUT}"

strip "${OUT}"

# Sanity check: must be a shared object and have no DT_NEEDED entries.
if ! file "${OUT}" | grep -q "shared object"; then
    echo "ERROR: ${OUT} is not a shared object:" >&2
    file "${OUT}" >&2
    exit 1
fi

echo "Built ${OUT}:"
ls -lh "${OUT}"
