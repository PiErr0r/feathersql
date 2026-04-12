#ifndef FEATHERSQL_ENGINE_H
#define FEATHERSQL_ENGINE_H

#include <stdbool.h>

void init_connection(const char *conn);
bool run(const char *source);

#endif // FEATHERSQL_ENGINE_H
