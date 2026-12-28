#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#include "Errors.h"
#include "image.h"

int
main(int argc, char **argv)
{
    const char *child_argv[] = {
        argv[0],
        "--child",
        "hello-from-parent",
        NULL
    };

    const char *child_envp[] = {
        "LIBROOT_TEST=1",
        "LIBROOT_ORIGIN=parent",
        NULL
    };

    thread_id child;
    int status;

    if (argc >= 2 && strcmp(argv[1], "--child") == 0) {
        printf("Child process started!\n");
        printf("PID: %ld\n", (long)getpid());

        if (argc >= 3)
            printf("Argument: %s\n", argv[2]);

        printf("LIBROOT_TEST=%s\n",
            getenv("LIBROOT_TEST"));
        printf("LIBROOT_ORIGIN=%s\n",
            getenv("LIBROOT_ORIGIN"));

        return 42;
    }

    printf("Parent PID: %ld\n", (long)getpid());
    puts("Calling load_image()...");

    child = load_image(3, child_argv, child_envp);

    if (child < 0) {
        fprintf(stderr,
            "FAIL: load_image returned %ld\n",
            (long)child);
        return 1;
    }

    printf("load_image returned thread_id: %ld\n",
        (long)child);

    if (waitpid((pid_t)child, &status, 0) < 0) {
        perror("waitpid");
        return 1;
    }

    if (WIFEXITED(status)) {
        printf("Child exit status: %d\n",
            WEXITSTATUS(status));

        if (WEXITSTATUS(status) != 42) {
            fprintf(stderr,
                "FAIL: unexpected child exit status\n");
            return 1;
        }
    } else {
        fprintf(stderr,
            "FAIL: child did not exit normally\n");
        return 1;
    }

    puts("PASS: load_image() test completed");
    return 0;
}
