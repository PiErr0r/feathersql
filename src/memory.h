#ifndef FEATHERSQL_MEMORY_H
#define FEATHERSQL_MEMORY_H

#include <stdbool.h>
#include <stddef.h>

#define STACK_SIZE 1024

#define AS_BOOL(value) (value)->as.boolean
#define AS_CHAR(value) (value)->as.character
#define AS_INT(value) (value)->as.integer
#define AS_STR(value) (value)->as.string

typedef struct {
    const char* value;
    size_t length;
} String;

typedef union {
    bool boolean;
    char character;
    int integer;
    String string;
} Type;

typedef enum {
    BOOL,
    CHAR,
    INT,
    STR,
    EMPTY,
} ValueType;

typedef struct {
    Type as;
    ValueType type;
} Value;

#define EMPTY_VALUE (Value){ .type = EMPTY }

Value peek(void);
Value pop(void);
bool push(Value value);

#endif // FEATHERSQL_MEMORY_H
