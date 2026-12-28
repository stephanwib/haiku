#define _DEFAULT_SOURCE

#include <sys/types.h>
#include <sys/statvfs.h>

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <string.h>
#include <errno.h>

static void
dump_string(const char *label, const char *value)
{
    printf("  %-20s: \"%s\"\n",
        label, value ? value : "(null)");
}

static void
dump_statvfs(const struct statvfs *vfs, int index)
{
    printf("\n");
    printf("==================================================\n");
    printf(" Mount #%d\n", index);
    printf("==================================================\n");

    printf("  %-20s: %p\n",
        "struct address", (const void *)vfs);

    /* Filesystem identification */

    dump_string("f_fstypename", vfs->f_fstypename);
    dump_string("f_mntonname", vfs->f_mntonname);
    dump_string("f_mntfromname", vfs->f_mntfromname);

    printf("\n  [Filesystem statistics]\n");

    printf("  %-20s: %" PRIu64 "\n",
        "f_bsize", (uint64_t)vfs->f_bsize);

    printf("  %-20s: %" PRIu64 "\n",
        "f_frsize", (uint64_t)vfs->f_frsize);

    printf("  %-20s: %" PRIu64 "\n",
        "f_iosize", (uint64_t)vfs->f_iosize);

    printf("  %-20s: %" PRIu64 "\n",
        "f_blocks", (uint64_t)vfs->f_blocks);

    printf("  %-20s: %" PRIu64 "\n",
        "f_bfree", (uint64_t)vfs->f_bfree);

    printf("  %-20s: %" PRIu64 "\n",
        "f_bavail", (uint64_t)vfs->f_bavail);

    printf("  %-20s: %" PRIu64 "\n",
        "f_bresvd", (uint64_t)vfs->f_bresvd);

    printf("  %-20s: %" PRIu64 "\n",
        "f_files", (uint64_t)vfs->f_files);

    printf("  %-20s: %" PRIu64 "\n",
        "f_ffree", (uint64_t)vfs->f_ffree);

    printf("  %-20s: %" PRIu64 "\n",
        "f_favail", (uint64_t)vfs->f_favail);

    printf("  %-20s: %" PRIu64 "\n",
        "f_fsid", (uint64_t)vfs->f_fsid);

    printf("  %-20s: %" PRIu64 "\n",
        "f_namemax", (uint64_t)vfs->f_namemax);

    printf("\n  [Mount flags]\n");

    printf("  %-20s: 0x%016" PRIx64 "\n",
        "f_flag", (uint64_t)vfs->f_flag);

    printf("    ST_RDONLY:        %s\n",
        (vfs->f_flag & ST_RDONLY) ? "yes" : "no");

#ifdef ST_NOEXEC
    printf("    ST_NOEXEC:        %s\n",
        (vfs->f_flag & ST_NOEXEC) ? "yes" : "no");
#endif

#ifdef ST_NOSUID
    printf("    ST_NOSUID:        %s\n",
        (vfs->f_flag & ST_NOSUID) ? "yes" : "no");
#endif

#ifdef ST_NODEV
    printf("    ST_NODEV:         %s\n",
        (vfs->f_flag & ST_NODEV) ? "yes" : "no");
#endif

#ifdef ST_SYNCHRONOUS
    printf("    ST_SYNCHRONOUS:   %s\n",
        (vfs->f_flag & ST_SYNCHRONOUS) ? "yes" : "no");
#endif

#ifdef ST_ASYNC
    printf("    ST_ASYNC:         %s\n",
        (vfs->f_flag & ST_ASYNC) ? "yes" : "no");
#endif

#ifdef ST_NOATIME
    printf("    ST_NOATIME:       %s\n",
        (vfs->f_flag & ST_NOATIME) ? "yes" : "no");
#endif

#ifdef ST_RELATIME
    printf("    ST_RELATIME:      %s\n",
        (vfs->f_flag & ST_RELATIME) ? "yes" : "no");
#endif

    printf("\n  [Raw structure]\n");
    printf("  sizeof(struct statvfs): %zu\n", sizeof(*vfs));
}

int
main(int argc, char **argv)
{
    struct statvfs *mntbuf = NULL;
    int count;
    int i;
    int flags = ST_NOWAIT;

    if (argc > 1 && strcmp(argv[1], "-w") == 0)
        flags = ST_WAIT;

    printf("getmntinfo() diagnostic tool\n");
    printf("Flags: %s\n",
        flags == ST_NOWAIT ? "ST_NOWAIT" : "ST_WAIT");

    errno = 0;
    count = getmntinfo(&mntbuf, flags);

    if (count == 0) {
        fprintf(stderr,
            "getmntinfo() failed: %s (errno=%d)\n",
            strerror(errno), errno);
        return EXIT_FAILURE;
    }

    if (mntbuf == NULL) {
        fprintf(stderr,
            "getmntinfo() returned NULL buffer\n");
        return EXIT_FAILURE;
    }

    printf("\nMounts found: %d\n", count);
    printf("Buffer address: %p\n", (void *)mntbuf);
    printf("Entry size: %zu bytes\n", sizeof(*mntbuf));
    printf("Total buffer size: %zu bytes\n",
        (size_t)count * sizeof(*mntbuf));

    for (i = 0; i < count; i++)
        dump_statvfs(&mntbuf[i], i);

    printf("\n==================================================\n");
    printf("Finished. %d mount(s) dumped.\n", count);
    printf("==================================================\n");

    /*
     * Do NOT free(mntbuf)!
     * getmntinfo() owns this static buffer.
     */

    return EXIT_SUCCESS;
}
