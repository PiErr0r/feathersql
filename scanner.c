#include <stdbool.h>
#include <string.h>
#include "scanner.h"

typedef struct {
    const char *start;
    const char *current;
    size_t line;
} Scanner;

static Scanner scanner;

void init_scanner(const char* source) {
    scanner.start = source;
    scanner.current = source;
    scanner.line = 1;
}

static bool is_digit(char c) {
    return '0' <= c && c <= '9';
}

static bool is_alpha(char c) {
    return c == '_'
        || 'a' <= c && c <= 'z'
        || 'A' <= c && c <= 'Z';
}

static char advance() {
    ++scanner.current;
    return scanner.current[-1];
}

static bool is_at_end() {
    return scanner.current[-1] == '\0';
}

static char peek() {
    return *scanner.current;
}

static char peekNext() {
    if (is_at_end()) return '\0';
    return scanner.current[1];
}

static bool match(char expected) {
    if (!is_at_end() && peek() == expected) {
        advance();
        return true;
    } else {
        return false;
    }
}

static Token make_token(TokenType type) {
    Token token = {
        .type = type,
        .start = scanner.start,
        .length = scanner.current - scanner.start,
        .line = scanner.line,
    };
    return token;
}

static Token error_token(const char* message) {
    Token token = {
        .type = TOKEN_ERROR,
        .start = message,
        .length = strlen(message),
        .line = scanner.line,
    };
    return token;
}

static TokenType check_keyword(size_t start, size_t length, const char *rest, TokenType type) {
    if (start + length == scanner.current - scanner.start && memcmp(scanner.start + start, rest, length) == 0) {
        return type;
    }
    return TOKEN_IDENTIFIER;
}

static TokenType identifier_type() {
    switch (scanner.start[0]) {
        case 'a': return check_keyword(1, 2, "nd", TOKEN_AND);
        case 'f':
            if (scanner.current - scanner.start > 1) {
                switch (scanner.start[1]) {
                    case 'a': return check_keyword(2, 3, "lse", TOKEN_FALSE);
                    case 'r': return check_keyword(2, 1, "om",  TOKEN_FROM);
                }
            }
            break;
        case 'n': return check_keyword(1, 3, "ull",   TOKEN_NULL);
        case 'o': return check_keyword(1, 1, "r",     TOKEN_OR);
        case 's': return check_keyword(1, 5, "elect", TOKEN_SELECT);
        case 't': return check_keyword(1, 3, "rue",   TOKEN_TRUE);
    }

    return TOKEN_IDENTIFIER;
}

static Token identifier() {
    while (is_digit(peek()) || is_alpha(peek())) {
        advance();
    }
    return make_token(identifier_type());
}

static Token number() {
    while (is_digit(peek())) {
        advance();
    }
    return make_token(TOKEN_INTEGER);
}

static Token string(char apostrophe) {
    while (!is_at_end() && peek() != apostrophe) {
        char c = advance();
        if (c == '\n') {
            scanner.line++;
        }
    }

    if (is_at_end()) {
        return error_token("Undetermined string");
    }

    advance();
    return make_token(TOKEN_STRING);
}

static void skip_whitespace() {
    while (true) {
        char c = peek();
        switch (c) {
            case ' ':  /* fallthrough */
            case '\t': /* fallthrough */
            case '\r':
                advance();
                break;
            case '\n':
                scanner.line++;
                advance();
                break;
            case '-':
               if (peekNext() == '-') {
                   while (peek() != '\n' && !is_at_end())
                       advance();
               } else {
                   return;
               }
               break;
            default:
                return;
        }
    }
}

Token scan_token() {
    skip_whitespace();
    scanner.start = scanner.current;

    char c = advance();

    if (is_digit(c)) {
        return number();
    }
    if (is_alpha(c)) {
        return identifier();
    }

    switch (c) {
        case '(': return make_token(TOKEN_LEFT_PAREN);
        case ')': return make_token(TOKEN_RIGHT_PAREN);
        case ',': return make_token(TOKEN_COMMA);
        case '.': return make_token(TOKEN_DOT);
        case '-': return make_token(TOKEN_MINUS);
        case '+': return make_token(TOKEN_PLUS);
        case '@': return make_token(TOKEN_AT);
        case ':': return make_token(TOKEN_COLON);
        case ';': return make_token(TOKEN_SEMICOLON);
        case '/': return make_token(TOKEN_SLASH);
        case '*': return make_token(TOKEN_STAR);
        case '!': return make_token(match('=') ? TOKEN_BANG_EQUAL : TOKEN_BANG);
        case '=': return make_token(match('=') ? TOKEN_EQUAL_EQUAL : TOKEN_EQUAL);
        case '>': return make_token(match('=') ? TOKEN_GREATER_EQUAL : TOKEN_GREATER);
        case '<': return make_token(match('=') ? TOKEN_LESS_EQUAL : TOKEN_LESS);
        case '"': /* fallthrough */
        case '\'': return string(c);
    }

    if (is_at_end()) {
        return make_token(TOKEN_EOF);
    }

    return error_token("Unrecognized token");
}

