/*
 * nochown.so: an LD_PRELOAD-able shared object that no-ops every chown
 * variant. Useful inside an unprivileged user namespace where the host
 * UID/GID range is restricted to a single mapping (e.g. via
 * `unshare --map-root-user`), so any call that would attempt to set
 * ownership to a UID/GID outside the mapping would otherwise fail with
 * EINVAL or EPERM. Tools like apt and debootstrap routinely chown files;
 * intercepting those calls lets them run to completion.
 *
 * Built with `-nostdlib -shared -fPIC` so the resulting object pulls in
 * no libc, no startup stubs, and works regardless of the libc used by
 * the host being LD_PRELOAD'd into.
 */

#include <sys/types.h>

int chown(const char *pathname, uid_t owner, gid_t group) {
    (void)pathname; (void)owner; (void)group;
    return 0;
}

int fchown(int fd, uid_t owner, gid_t group) {
    (void)fd; (void)owner; (void)group;
    return 0;
}

int lchown(const char *pathname, uid_t owner, gid_t group) {
    (void)pathname; (void)owner; (void)group;
    return 0;
}

int fchownat(int dirfd, const char *pathname,
             uid_t owner, gid_t group, int flags) {
    (void)dirfd; (void)pathname; (void)owner; (void)group; (void)flags;
    return 0;
}
