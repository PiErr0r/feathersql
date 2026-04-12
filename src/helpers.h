#ifndef FEATHERSQL_HELPERS_H
#define FEATHERSQL_HELPERS_H

#include <stdlib.h>

#define UNUSED(x) (void)(x)
#define TODO(message) do { fprintf(stderr, "%s:%d TODO: %s\n", __FILE__, __LINE__, message);} while (0)
#define UNREACHABLE(message) do { fprintf(stderr, "%s:%d UNREACHABLE: %s\n", __FILE__, __LINE__, message); abort(); } while (0)
#define da_realloc(da)\
            (da)->items = \
                realloc((da)->items, (da)->capacity * sizeof(*(da)->items))

#define DA_INIT_CAPACITY 256
#define da_append(da, item)\
    do {\
        if ((da)->capacity == 0) {\
            (da)->capacity = DA_INIT_CAPACITY;\
        } else if ((da)->count + 1 > (da)->capacity) {\
            (da)->capacity *= 2;\
        }\
        da_realloc(da);\
        (da)->items[(da)->count++] = (item);\
    } while (0)

#define da_last(da) (da)->items[(da)->count-1]
#define da_pop(da)\
    do {\
        (da)->count--;\
    } while (0)

#define da_remove(da, idx)\
    do {\
        for (size_t index = (idx); index + 1 < (da)->count; ++index) {\
            (da)->items[index] = (da)->items[index + 1];\
        }\
        --(da)->count;\
    } while (0)
#define da_remove_unordered(da, i)\
    do {\
        size_t j = (i);\
        (da)->items[j] = (da)->items[--(da)->count];\
    } while(0)

#define da_foreach(da, Type, it)\
    for (Type *it = (da)->items; it < (da)->items + (da)->count; ++it)

#define da_copy(da_a, da_b) \
    do {\
        (da_a)->capacity = (da_b)->capacity; \
        (da_a)->count = (da_b)->count; \
        da_realloc((da_a)); \
        memcpy((da_a)->items, (da_b)->items, (da_a)->count); \
    } while (0)

#endif // FEATHERSQL_HELPERS_H
