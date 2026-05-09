#include "copy.h"

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void run_copy(Config *cfg)
{
    int in_fd;
    int out_fd;

    char *buffer;

    ssize_t bytes_read;
    ssize_t bytes_written;

    size_t blocks_copied = 0;

    in_fd = open(cfg->input_file, O_RDONLY);

    if (in_fd < 0) {
        perror("open input");
        exit(1);
    }

    out_fd = open(
        cfg->output_file,
        O_WRONLY | O_CREAT | O_TRUNC,
        0644
    );

    if (out_fd < 0) {
        perror("open output");
        close(in_fd);
        exit(1);
    }

    buffer = malloc(cfg->block_size);

    if (!buffer) {
        perror("malloc");
        close(in_fd);
        close(out_fd);
        exit(1);
    }

    while ((bytes_read = read(in_fd, buffer, cfg->block_size)) > 0) {

        if (cfg->count > 0 && blocks_copied >= cfg->count)
            break;

        bytes_written = write(out_fd, buffer, bytes_read);

        if (bytes_written < 0) {
            perror("write");
            free(buffer);
            close(in_fd);
            close(out_fd);
            exit(1);
        }

        blocks_copied++;
    }

    if (bytes_read < 0)
        perror("read");

    free(buffer);

    close(in_fd);
    close(out_fd);

    printf("Copied %zu blocks\n", blocks_copied);
}
