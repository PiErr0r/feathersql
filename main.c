#include <stdio.h>
#include <stdbool.h>
#include "engine.h"
#include "helpers.h"

#define CMD_MAX_SIZE (1024 + 1)

void usage(void) {
    fprintf(stderr, "Usage: feathersql [filename]\n");
}

void handle_input(char *command) {
    if (fgets(command, CMD_MAX_SIZE, stdin) == NULL) {
        printf("Error while handling input");
    }
}

void repl(const char *db_file) {
    if (db_file != NULL) {
        init_connection(db_file);
    }
    bool should_quit = false;
    char command[CMD_MAX_SIZE] = {0};
    while (!should_quit) {
        printf("fsql> ");
        handle_input(command);

        run(command);

    }
}

void run_file(const char* db_file, const char *sql_file) {
    UNUSED(db_file);
    UNUSED(sql_file);
    TODO(__func__);
}

int main(int argc, const char **argv) {
    if (argc == 1) {
        repl(NULL);
    } else if (argc == 2) {
        repl(argv[1]);
    } else if (argc == 3) {
        run_file(argv[1], argv[2]);
    } else {
        usage();
    }
    return 0;
}
