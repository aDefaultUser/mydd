#include "args.h"
#include "copy.h"

int main(int argc, char **argv)
{
    Config cfg;

    parse_args(argc, argv, &cfg);
    run_copy(&cfg);

    return 0;
}
