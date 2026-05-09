#include "util.h"

#include <stdlib.h>

size_t parse_size(const char *s)
{
    char *end;

    size_t val = strtoul(s, &end, 10);

    if (*end == 'K' || *end == 'k')
        val *= 1024;

    else if (*end == 'M' || *end == 'm')
        val *= 1024 * 1024;

    else if (*end == 'G' || *end == 'g')
        val *= 1024 * 1024 * 1024;

    return val;
}
