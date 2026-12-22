#include "algods/ds/stack.h"

#include <stdio.h>

/* 不用 assert：Release 构建会定义 NDEBUG 把断言整个编译掉。 */
#define CHECK(cond)                                                              \
    do {                                                                         \
        if (!(cond)) {                                                           \
            fprintf(stderr, "CHECK failed: %s (%s:%d)\n", #cond, __FILE__, __LINE__); \
            return 1;                                                            \
        }                                                                        \
    } while (0)

int main(void) {
    Stack s;
    stack_init(&s);

    // region usage
    stack_push(&s, 1);
    stack_push(&s, 2);
    stack_push(&s, 3);

    int top;
    stack_peek(&s, &top); /* top == 3 */

    int v;
    stack_pop(&s, &v); /* v == 3 */
    stack_pop(&s, &v); /* v == 2 */
    stack_pop(&s, &v); /* v == 1 */
    // endregion usage

    CHECK(top == 3);
    CHECK(v == 1);
    CHECK(stack_is_empty(&s));
    CHECK(stack_len(&s) == 0);
    CHECK(!stack_pop(&s, &v));
    CHECK(!stack_peek(&s, &top));

    /* 触发一次扩容：默认初始容量 8，压入 100 个元素。 */
    for (int i = 0; i < 100; i++) {
        CHECK(stack_push(&s, i));
    }
    CHECK(stack_len(&s) == 100);
    for (int i = 99; i >= 0; i--) {
        CHECK(stack_pop(&s, &v));
        CHECK(v == i);
    }

    stack_free(&s);
    printf("stack tests passed\n");
    return 0;
}
