#include "algods/ds/stack.h"

#include <stdlib.h>

void stack_init(Stack *s) {
    s->data = NULL;
    s->len = 0;
    s->cap = 0;
}

void stack_free(Stack *s) {
    free(s->data);
    s->data = NULL;
    s->len = 0;
    s->cap = 0;
}

/* 容量翻倍；内存不足时返回 false，原数据保持不变。 */
static bool stack_grow(Stack *s) {
    size_t cap = s->cap == 0 ? 8 : s->cap * 2;
    int *data = realloc(s->data, cap * sizeof(int));
    if (data == NULL) {
        return false;
    }
    s->data = data;
    s->cap = cap;
    return true;
}

// region core
bool stack_push(Stack *s, int value) {
    if (s->len == s->cap && !stack_grow(s)) {
        return false;
    }
    s->data[s->len++] = value;
    return true;
}

bool stack_pop(Stack *s, int *out) {
    if (stack_is_empty(s)) {
        return false;
    }
    *out = s->data[--s->len];
    return true;
}

bool stack_peek(const Stack *s, int *out) {
    if (stack_is_empty(s)) {
        return false;
    }
    *out = s->data[s->len - 1];
    return true;
}
// endregion core

bool stack_is_empty(const Stack *s) {
    return s->len == 0;
}

size_t stack_len(const Stack *s) {
    return s->len;
}
