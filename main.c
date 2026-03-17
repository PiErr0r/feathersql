#include <stdio.h>
#include <stdbool.h>
#include "helpers.h"
#include "scanner.h"

#define CMD_MAX_SIZE (1024 + 1)

void usage(void) {
    fprintf(stderr, "Usage: feathersql [filename]\n");
}

void handle_input(char *command) {
    if (fgets(command, CMD_MAX_SIZE, stdin) == NULL) {
        printf("Error while handling input");
    }
}

void repl(void) {
    bool should_quit = false;
    char command[CMD_MAX_SIZE] = {0};
    while (!should_quit) {
        printf("fsql> ");
        handle_input(command);

        compile(command);

        init_scanner(command);

        Token token;
        do {
            token = scan_token();
            printf("[TOKEN] %.*s\n", (int)token.length, token.start);
        } while (token.type != TOKEN_EOF);
    }
}

void run_file(const char* filepath) {
    UNUSED(filepath);
    TODO(__func__);
}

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
