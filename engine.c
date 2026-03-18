#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "engine.h"
#include "memory.h"
#include "scanner.h"

typedef struct {
    Token previous;
    Token current;
    bool had_error;
    bool panic;
} Parser;

Parser parser = {0};

typedef void (*Callable)(size_t);

typedef struct {
    const char *name;
    Callable f;
    size_t arg_num;
    ValueType args[3]; // at most 3 arguments
    size_t opt_arg_num;
    ValueType opt_args[3]; // at most 3 arguments
    const char *help;
} Command;

void help(size_t argc);

static Command commands[] = {
    { .name = "help", .f = &help, .arg_num = 0, .opt_arg_num = 1, .opt_args = { STR }, .help = "Help function" },
    { .name = "_" },
};

Command *find_command(const char *name, size_t length) {
    for (size_t i = 0;; ++i) {
        if (commands[i].name[0] == '_') {
            return NULL;
        }
        if (memcmp(name, commands[i].name, length) == 0) {
            return &commands[i];
        }
    }
}

void init_connection(const char *conn) {
}

static void error_at(const char *message) {
    printf("ERROR %s: %s\n", __func__, message);
}

static void error_at_current(const char *message) {
    printf("ERROR %s:%s\n", __func__, message);
}
void help_all() {
    printf("Help all\n");
}

void help(size_t argc) {
    if (argc == 0) {
        help_all();
        return;
    }

    Value search = pop();
    if (search.type == EMPTY) {
        error_at_current("Stack is empty");
    }

    Command *cmd = find_command(AS_STR(&search).value, AS_STR(&search).length);
    if (cmd == NULL) {
        error_at("Unknown help search");
    } else {
        printf("HELP: %s\n", cmd->help);
    }
}


static void advance() {
    parser.previous = parser.current;

    while (true) {
        parser.current = scan_token();
        if (parser.current.type != TOKEN_ERROR) {
            break;
        }
        error_at_current(parser.current.start);
    }
}

static bool check(TokenType type) {
    return parser.current.type == type;
}

static bool match(TokenType type) {
    if (!check(type)) return false;
    advance();
    return true;
}

static Value token_to_value(Token token, ValueType type) {
    Value value = { .type = type };
    switch (type) {
        case BOOL: break;
        case CHAR: break;
        case INT:  break;
        case STR: {
            String s = { .value = token.start, .length = token.length };
            value.as.string = s;
        }
        case EMPTY: break;
    }
    return value;
}

static void push_argument(ValueType type) {
    advance();
    Value value = token_to_value(parser.previous, type);
    if (!push(value)) {
        error_at("Too many arguments");
    }
}

static void command() {
    advance();
    Command *cmd = find_command(parser.previous.start, parser.previous.length);
    if (cmd == NULL) {
        error_at_current("Command not found");
        return;
    }

    size_t arg_cnt = 0;
    for (size_t i = 0; i < cmd->arg_num; ++i) {
        if (match(TOKEN_EOF)) {
            error_at_current("Incorrect number of parameters");
        }
        push_argument(cmd->args[i]);
        ++arg_cnt;
    }

    if (!match(TOKEN_EOF) && cmd->opt_arg_num != 0) {
        for (size_t i = 0;; ++i) {
            if (match(TOKEN_EOF)) {
                break;
            }
            if (i >= cmd->opt_arg_num) {
                error_at("Too many arguments provided");
            }
            push_argument(cmd->opt_args[i]);
            ++arg_cnt;
        }
    }

    if (parser.previous.type != TOKEN_EOF) {
        error_at_current("Unrecognized argument");
    }

    cmd->f(arg_cnt);
}

static void statement() {
    switch (parser.previous.type) {
        case TOKEN_SELECT:
            break;
        default:
            error_at("Unreachable");
    }
}

static void resolve() {
    if (parser.previous.type == TOKEN_DOT) {
        command();
    } else {
        statement();
    }
}

void run(const char *source) {
    init_scanner(source);
    init_connection(NULL);

    advance();
    while (!match(TOKEN_EOF)) {
        advance();
        resolve();
    }
}
