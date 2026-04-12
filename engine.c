#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "engine.h"
#include "helpers.h"
#include "logger.h"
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

typedef enum {
    FTYPE_INT,
    FTYPE_BOOL,
    FTYPE_VARCHAR,
    COUNT_FTYPE,
} FieldType;

typedef enum {
    FCONSTR_NONE,
    FCONSTR_PKEY,
    FCONSTR_NOT_NULL,
    COUNT_FCONSTR,
} FieldConstraint;

typedef struct {
    const char *name;
    size_t offset;
    FieldType type;
    FieldConstraint constraint;
} Field;

typedef struct {
    Field *items;
    size_t count;
    size_t capacity;
} Fields;

typedef struct {
    int index;
} Row;

typedef struct Node {
    Row *data;
    struct Node* left;
    struct Node* right;
} Node;

typedef struct {
    const char *name;
    Fields fields;
    Node *data;
} Table;

typedef struct {
    Table *items;
    size_t count;
    size_t capacity;
} Tables;

typedef struct {
    const char *name;
    Tables tables;
} DBContext;

DBContext context = { .name = "", .tables = {0} };

bool context_empty() {
    return context.name[0] == '\0';
}

void help(size_t argc);
void list_tables(size_t argc);

static Command commands[] = {
    { .name = "help", .f = &help, .arg_num = 0, .opt_arg_num = 1, .opt_args = { STR }, .help = "Help" },
    { .name = "tables", .f = &list_tables, .arg_num = 0, .opt_arg_num = 0, .help = "Lists all tables in context" },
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

static void error_at(Token *token, const char *message) {
    if (parser.panic) return;
    parser.panic = true;

    fprintf(stderr, "line %d: Error", (int)token->line);
    if (token->type == TOKEN_EOF) {
        fprintf(stderr, " at end");
    } else if (token->type == TOKEN_ERROR) {
        // do nothing
    } else {
        fprintf(stderr, " at %*.s", (int)token->length, token->start);
    }

    fprintf(stderr, ": %s\n", message);
    parser.had_error = true;
}

static void error_at_current(const char *message) {
    error_at(&parser.current, message);
}

static void runtime_error(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    fputs("\n", stderr);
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
        fsql_log(LOG_ERROR, "Expect at least one argument to `help` function");
    }

    Command *cmd = find_command(AS_STR(&search).value, AS_STR(&search).length);
    if (cmd == NULL) {
        const char *value = strndup(AS_STR(&search).value, AS_STR(&search).length);
        runtime_error("Unrecognized function `%s`", value);
        return;
    } else {
        printf("HELP: %s\n", cmd->help);
    }
}

void list_tables(size_t argc) {
    if (argc != 0) {
        help_all();
        return;
    }
    if (context_empty()) {
        TODO("Log that context is empty");
        return;
    }
    da_foreach(&context.tables, Table, table) {
        TODO("Logger");
        printf("Table: %s\n", table->name);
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

static void consume(TokenType type, const char *message) {
    if (check(type)) {
        advance();
        return;
    }
    error_at_current(message);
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
        runtime_error("Stack overflow! Too many arguments provided to a function");
        return;
    }
}

static void command() {
    advance();
    Command *cmd = find_command(parser.previous.start, parser.previous.length);
    if (cmd == NULL) {
        const char *value = strndup(parser.previous.start, parser.previous.length);
        runtime_error("Unrecognized command: %s", value);
        return;
    }

    size_t arg_cnt = 0;
    for (size_t i = 0; i < cmd->arg_num; ++i) {
        if (match(TOKEN_EOF)) {
            runtime_error("Too many arguments provided. Expected at most %d but got more", cmd->arg_num);
            return;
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
                runtime_error("Too many optional arguments provided. Expected at most %d but got more",
                              cmd->opt_arg_num);
                return;
            }
            push_argument(cmd->opt_args[i]);
            ++arg_cnt;
        }
    }

    consume(TOKEN_EOF, "Expected end of command");
    cmd->f(arg_cnt);
}

static void create_database(const char *db_name, size_t length) {
    if (context_empty()) {
        context.name = strndup(db_name, length);
    } else if (strncmp(context.name, db_name, length) == 0) {
        const char *name = strndup(db_name, length);
        runtime_error("Database `%s` already exists", name);
        return;
    } else {
        runtime_error("Database already open");
        return;
    }
}

static void stmt_create_database() {
   advance();
   create_database(parser.previous.start, parser.previous.length);
}

static void create_table(const char *table_name, size_t length, Fields fields) {
    if (context_empty()) {
       runtime_error("Cannot create table in empty database");
       return;
    }

    Table table = {
        .name = strndup(table_name, length),
        .fields = fields,
        .data = NULL
    };
    da_append(&context.tables, table);
}

static size_t consume_field(Fields *fields, size_t offset) {
    Field field = {0};
    advance();
    field.name = strndup(parser.previous.start, parser.previous.length);
    field.offset = offset;
    size_t field_size = 0;
    if (match(TOKEN_F_INT)) {
        field.type = FTYPE_INT;
        field_size = 4;
    } else if (match(TOKEN_F_BOOL)) {
        field.type = FTYPE_BOOL;
        field_size = 1;
    } else if (match(TOKEN_F_VARCHAR)) {
        field.type = FTYPE_VARCHAR;
        TODO("VARCHAR field size");
    } else {
        runtime_error("Unrecognized field type for field: %s", field.name);
        return 0;
    }

    if (check(TOKEN_COMMA) || check(TOKEN_RIGHT_PAREN)) {
        field.constraint = FCONSTR_NONE;
        goto f_end;
    };

    if (match(TOKEN_C_NOT_NULL)) {
        field.constraint = FCONSTR_NOT_NULL;
    } else if (match(TOKEN_C_PKEY)) {
        field.constraint = FCONSTR_PKEY;
    } else {
        runtime_error("Unrecognized constraint for field: %s", field.name);
        return 0;
    }

f_end:
    return field_size;
}

static void stmt_create_table() {
    advance();
    consume(TOKEN_LEFT_PAREN, "Expected '(' when creating table");
    Fields fields = {0};
    bool has_pkey = false;
    size_t offset = 0;
    do {
        size_t doffset = consume_field(&fields, offset);
        offset += doffset;
        if (fields.items[fields.count - 1].constraint == FCONSTR_PKEY) {
            has_pkey = true;
        }
    } while (match(TOKEN_COMMA));
    if (!has_pkey) {
        runtime_error("No primary key found! One field in table must be a primary key");
        return;
    }
    consume(TOKEN_RIGHT_PAREN, "Expected ')' after field definitions");

    create_table(parser.previous.start, parser.previous.length, fields);
}

static void stmt_create() {
    advance();
    switch (parser.previous.type) {
        case TOKEN_DATABASE:
            stmt_create_database();
            break;
        case TOKEN_TABLE:
            stmt_create_table();
            break;
        default:
            UNREACHABLE(__func__);
    }
    consume(TOKEN_SEMICOLON, "Expect ';' after statement");
    consume(TOKEN_EOF, "TODO");
}

static void statement() {
    switch (parser.previous.type) {
        case TOKEN_CREATE:
            stmt_create();
            break;
        case TOKEN_SELECT:
            break;
        default:
            UNREACHABLE(__func__);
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
