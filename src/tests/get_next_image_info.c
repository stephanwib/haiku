#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "Errors.h"
#include "image.h"

int
main(void)
{
    int32 cookie = 0;
    image_info info;
    status_t status;
    int count = 0;

    printf("Current PID: %ld\n", (long)getpid());
    puts("Enumerating images...\n");

    while (1) {
        status = _get_next_image_info(
            B_CURRENT_TEAM,
            &cookie,
            &info,
            sizeof(info));

        if (status != B_OK)
            break;

        printf("Image #%d\n", ++count);
        printf("  ID:        %ld\n", (long)info.id);
        printf("  Type:      %d\n", info.type);
        printf("  Name:      %s\n", info.name);
        printf("  Text:      %p\n", info.text);
        printf("  Text size: %zu\n",
            (size_t)info.text_size);
        printf("  Data:      %p\n", info.data);
        printf("  Data size: %zu\n",
            (size_t)info.data_size);
        putchar('\n');
    }

    printf("Enumeration finished with status %ld\n",
        (long)status);
    printf("Images found: %d\n", count);
    printf("Final cookie: %d\n", cookie);

    if (count == 0) {
        fprintf(stderr,
            "FAIL: no images were enumerated\n");
        return 1;
    }

    puts("PASS: image enumeration returned images");
    return 0;
}
