#ifndef FEATHERSQL_SCANNER_H
#define FEATHERSQL_SCANNER_H

#include <stddef.h>

typedef enum {
	// Single-character tokens.
	TOKEN_LEFT_PAREN, TOKEN_RIGHT_PAREN,
	TOKEN_LEFT_BRACE, TOKEN_RIGHT_BRACE,
	TOKEN_COMMA, TOKEN_DOT, TOKEN_MINUS, TOKEN_PLUS, TOKEN_AT,
	TOKEN_COLON, TOKEN_SEMICOLON, TOKEN_SLASH, TOKEN_STAR,
	// One or two character tokens.
	TOKEN_BANG, TOKEN_BANG_EQUAL,
	TOKEN_EQUAL, TOKEN_EQUAL_EQUAL,
	TOKEN_GREATER, TOKEN_GREATER_EQUAL,
	TOKEN_LESS, TOKEN_LESS_EQUAL,
	// Literals.
	TOKEN_IDENTIFIER, TOKEN_STRING, TOKEN_INTEGER,
	// Keywords.
    TOKEN_AND, TOKEN_FALSE, TOKEN_FROM, TOKEN_NULL,
    TOKEN_OR, TOKEN_SELECT, TOKEN_TRUE,
    TOKEN_CREATE, TOKEN_DATABASE, TOKEN_TABLE,
    TOKEN_F_INT, TOKEN_F_BOOL, TOKEN_F_VARCHAR,
    TOKEN_C_NOT_NULL, TOKEN_C_PKEY,
    // Special tokens.
	TOKEN_ERROR, TOKEN_EOF
} TokenType;

typedef struct {
    TokenType type;
    const char* start;
    size_t length;
    size_t line;
} Token;

void init_scanner(const char *source);
Token scan_token();

#endif // FEATHERSQL_SCANNER_H
