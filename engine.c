#include <stdbool.h>
#include "engine.h"
#include "scanner.h"

typedef struct {
    Token previous;
    Token current;
    bool had_error;
    bool panic;
} Parser;

Parser parser = {0};

void init_connection(const char *conn) {
}

static void error_at(void) {
}

static void error_at_current(const char *message) {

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

static void command() {

}

static void statement() {
    switch (parser.previous.type) {
        case TOKEN_SELECT:
            break;
        default:
            error_at();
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
        resolve();
    }
}
