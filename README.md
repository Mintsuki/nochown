# nochown

A tiny LD_PRELOAD-able shared object that no-ops every `chown` variant
(`chown`, `fchown`, `lchown`, `fchownat`). Built with `-nostdlib`, so the
output `.so` has no library dependencies and works regardless of the libc
used by the host being LD_PRELOAD'd into.

## Why

Inside an unprivileged user namespace (e.g. one created via
`unshare --map-root-user`), the host UID/GID range is restricted to a
single mapped UID. Any call attempting to set ownership to a UID/GID
outside that mapping fails with `EINVAL` or `EPERM`. Tools like `apt`
and `debootstrap` routinely call `chown`, which breaks them in that
environment. Preloading this object turns every such call into a no-op
that returns success.

## What it produces

Each push to `trunk` (or a manual `workflow_dispatch`) creates a
timestamp-tagged GitHub Release containing one shared object per
supported arch:

```
nochown-linux-x86_64.so
nochown-linux-aarch64.so
nochown-linux-armv7l.so
nochown-linux-armv6l.so
nochown-linux-i686.so
nochown-linux-ppc64le.so
nochown-linux-riscv64.so
nochown-linux-s390x.so
```

Arch naming follows `uname -m` on a system natively running that arch,
so consumers can pick the right file with no translation. (`armel` and
`mips64el` are not covered: no Alpine container image on Docker Hub.)

## How it works

`.github/workflows/build.yml` runs a fan-out matrix of one job per arch.
Each job spins up an `alpine:latest` container for the target platform
under QEMU emulation, runs `build.sh` inside it to produce
`nochown-linux-${ARCH}.so`, and uploads it as a workflow artifact. A
final `release` job downloads every artifact and publishes them all to
one GitHub Release tagged with the UTC timestamp of the run.

## Reproducing locally

```
docker run --rm --platform=linux/arm64 \
    -v "$PWD:/work" -w /work \
    -e ARCH=aarch64 \
    alpine:latest \
    sh /work/build.sh
ls dist/
```
