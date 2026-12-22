#ifndef ALGODS_DS_STACK_H
#define ALGODS_DS_STACK_H

#include <stdbool.h>
#include <stddef.h>

// region type
typedef struct {
    int *data;
    size_t len;
    size_t cap;
} Stack;

void stack_init(Stack *s);
void stack_free(Stack *s);
bool stack_push(Stack *s, int value);
bool stack_pop(Stack *s, int *out);
bool stack_peek(const Stack *s, int *out);
bool stack_is_empty(const Stack *s);
size_t stack_len(const Stack *s);
// endregion type

#endif /* ALGODS_DS_STACK_H */
