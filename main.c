#include "feathersql.h"

int main(int argc, const char **argv) {
    if (argc == 1) {
        repl();
    } else if (argc == 2) {
        run_file(argv[1]);
    } else {
        usage();
    }
    return 0;
}
