#include <stdio.h>
#include <stdlib.h>

extern int __libc_argc;
extern char **__libc_argv;

int
main(int argc, char **argv)
{
    int i;

    printf("main() argc:       %d\n", argc);
    printf("main() argv:       %p\n", (void *)argv);
    printf("__libc_argc:       %d\n", __libc_argc);
    printf("__libc_argv:       %p\n", (void *)__libc_argv);

    if (__libc_argv == NULL) {
        fprintf(stderr, "FAIL: __libc_argv is NULL\n");
        return 1;
    }

    if (__libc_argc < 0) {
        fprintf(stderr, "FAIL: invalid __libc_argc\n");
        return 1;
    }

    for (i = 0; i < __libc_argc; i++) {
        if (__libc_argv[i] == NULL) {
            fprintf(stderr, "FAIL: argv[%d] is NULL\n", i);
            return 1;
        }

        printf("__libc_argv[%d] = \"%s\"\n",
            i, __libc_argv[i]);
    }

    if (__libc_argv[__libc_argc] != NULL) {
        fprintf(stderr,
            "FAIL: argv[argc] is not NULL\n");
        return 1;
    }

    if (__libc_argc != argc) {
        fprintf(stderr,
            "FAIL: argc mismatch (%d != %d)\n",
            __libc_argc, argc);
        return 1;
    }

    for (i = 0; i < argc; i++) {
        if (argv[i] == NULL || __libc_argv[i] == NULL
            || strcmp(argv[i], __libc_argv[i]) != 0) {
            fprintf(stderr,
                "FAIL: argument %d differs\n", i);
            return 1;
        }
    }

    puts("PASS: libc argument symbols look correct");
    return 0;
}
