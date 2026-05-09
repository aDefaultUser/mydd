#ifndef ARGS_H
#define ARGS_H

#include <stddef.h>

typedef struct {
    char *input_file;
    char *output_file;
    size_t block_size;
    size_t count;
} Config;

void parse_args(int argc, char **argv, Config *cfg);

#endif
