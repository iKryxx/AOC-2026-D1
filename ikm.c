#define IKM_IMPLEMENTATION
#define IKM_STRIP_PREFIXES
#include "ikm.h"

IKM_BUILD(argc, argv) {
    (void)argc;
    (void)argv;

    Cmd cmd = {0};
    command_append(&cmd, "gcc", "-o", "main", "main.c");
    if (!command_run(&cmd))
        return 1;
    cmd.count = 0;

    command_append(&cmd, "./main");
    if (!command_run(&cmd))
        return 1;
    return 0;
}
