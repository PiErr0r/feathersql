#include "memory.h"

static Value stack[STACK_SIZE] = {0};
static size_t sp = 0;

Value peek(void)
{
    if (sp == 0) {
        return EMPTY_VALUE;
    }
    return stack[sp - 1];
}

Value pop(void)
{
    if (sp == 0) {
        return EMPTY_VALUE;
    }
    return stack[--sp];
}

bool push(Value value)
{
    if (sp == STACK_SIZE) {
        return false;
    }
    stack[sp++] = value;
    return true;
}
