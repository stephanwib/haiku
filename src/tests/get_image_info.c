#include <stdio.h>
#include <stdlib.h>

#include "Errors.h"
#include "image.h"

int
main(int argc, char **argv)
{
    image_id id;
    image_info info;
    status_t status;

    if (argc != 2) {
        fprintf(stderr,
            "Usage: %s /path/to/library.so\n",
            argv[0]);
        return 1;
    }

    printf("Loading: %s\n", argv[1]);

    id = load_add_on(argv[1]);

    if (id < 0) {
        fprintf(stderr,
            "FAIL: load_add_on() returned %ld\n",
            (long)id);
        return 1;
    }

    printf("Image ID: %ld\n", (long)id);

    status = _get_image_info(id, &info, sizeof(info));

    if (status != B_OK) {
        fprintf(stderr,
            "FAIL: _get_image_info() returned %ld\n",
            (long)status);
        unload_add_on(id);
        return 1;
    }

    puts("\nImage information:");
    printf("  id:        %ld\n", (long)info.id);
    printf("  type:      %d\n", info.type);
    printf("  name:      %s\n", info.name);
    printf("  text:      %p\n", info.text);
    printf("  text_size: %zu\n", (size_t)info.text_size);
    printf("  data:      %p\n", info.data);
    printf("  data_size: %zu\n", (size_t)info.data_size);

    status = unload_add_on(id);

    if (status != B_OK) {
        fprintf(stderr,
            "FAIL: unload_add_on() returned %ld\n",
            (long)status);
        return 1;
    }

    puts("\nPASS: _get_image_info() test completed");
    return 0;
}
