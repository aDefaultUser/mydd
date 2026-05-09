#include "args.h"
#include "util.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void parse_args(int argc, char **argv, Config *cfg) {
    cfg->input_file = NULL;
    cfg->output_file = NULL;
    cfg->block_size = 512;
    cfg->count = 0;

    for (int i = 1; i < argc; i++) {
        if (strncmp(argv[i], "if=", 3) == 0)
            cfg->input_file = argv[i] + 3;
        else if (strncmp(argv[i], "of=", 3) == 0)
            cfg->output_file = argv[i] + 3;
        else if (strncmp(argv[i], "bs=", 3) == 0)
            cfg->block_size = parse_size(argv[i] + 3);
        else if (strncmp(argv[i], "count=", 6) == 0)
            cfg->count = strtoul(argv[i] + 6, NULL, 10);
        else {
            fprintf(stderr, "Unknown option: %s\n", argv[i]);
            exit(1);
        }
    }

    if (!cfg->input_file || !cfg->output_file) {
        fprintf(stderr, "Usage: ./mydd if=<input> of=<output> [bs=<size>] [count=<n>]\n");
        exit(1);
    }
}
