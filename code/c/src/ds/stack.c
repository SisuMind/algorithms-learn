#include "algods/ds/stack.h"

#include <stdlib.h> /* malloc / realloc / free 都来自这里 */

void stack_init(Stack *s) {
    /* 不分配内存，所以空栈的 data 是 NULL。 */
    s->data = NULL;
    s->len = 0;
    s->cap = 0;
}

void stack_free(Stack *s) {
    /* free(NULL) 是安全的空操作，所以这里不需要先判断 data 是否为 NULL。 */
    free(s->data);
    /* 把指针置空，防止后面误用已释放的内存（use-after-free）。 */
    s->data = NULL;
    s->len = 0;
    s->cap = 0;
}

/*
 * 扩容。容量翻倍，而不是每次只加 1。
 *
 * 为什么翻倍？假设每次只加 1，那么压入 n 个元素要扩容 n 次，
 * 每次都要把已有元素全部拷一遍，总代价是 1 + 2 + ... + n ≈ n²/2。
 * 翻倍的话，扩容次数只有 log₂n 次，总拷贝量是 1 + 2 + 4 + ... ≈ 2n，
 * 于是均摊到每次 push 仍是 O(1)。
 *
 * 内存不足时返回 false，并且保证原数据不变——见下面 realloc 的说明。
 */
static bool stack_grow(Stack *s) {
    size_t cap = s->cap == 0 ? 8 : s->cap * 2;

    /*
     * realloc 失败时返回 NULL，但【不会】释放原来的内存。
     * 所以不能直接写 s->data = realloc(s->data, ...)——
     * 一旦失败，s->data 被覆盖成 NULL，原来的数据就永远泄漏了。
     * 正确做法是先用临时指针接住，成功了再赋值。
     */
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
    /* 装满了才扩容。注意 && 的短路：没满时根本不会调用 stack_grow。 */
    if (s->len == s->cap && !stack_grow(s)) {
        return false;
    }
    /* 先写入，再把长度加 1。s->len++ 是「先取值后自增」，等价于
       data[len] = value; len = len + 1; */
    s->data[s->len++] = value;
    return true;
}

bool stack_pop(Stack *s, int *out) {
    if (stack_is_empty(s)) {
        return false;
    }
    /* --s->len 是「先自减后取值」：先把长度减 1，再拿新的 len 当下标，
       所以这里取到的正是栈顶元素。 */
    *out = s->data[--s->len];
    return true;
}

bool stack_peek(const Stack *s, int *out) {
    if (stack_is_empty(s)) {
        return false;
    }
    /* 和 pop 的区别：只读，不改 len，所以栈不变。 */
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
