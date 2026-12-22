#include "algods/ds/stack.h"

#include <stdio.h>

/*
 * 不用 <assert.h> 的 assert：Release 构建会定义 NDEBUG，把断言整个编译掉，
 * 那时测试就变成空跑了。这里自己定义一个 CHECK，失败时打印位置并返回 1。
 */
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
    /* 依次入栈 1、2、3。栈顶是最后放进去的 3。 */
    stack_push(&s, 1);
    stack_push(&s, 2);
    stack_push(&s, 3);

    /* C 没有返回值直接带出的写法，函数用 bool 表示成败，结果通过指针参数带回。 */
    int top;
    stack_peek(&s, &top); /* top 现在是 3。注意 peek 不改变栈。 */

    int v;
    stack_pop(&s, &v); /* v 是 3 */
    stack_pop(&s, &v); /* v 是 2 */
    stack_pop(&s, &v); /* v 是 1 */
    // endregion usage

    CHECK(top == 3);
    CHECK(v == 1);
    CHECK(stack_is_empty(&s));
    CHECK(stack_len(&s) == 0);

    /* 空栈上操作必须返回 false，不能乱写 *out。 */
    CHECK(!stack_pop(&s, &v));
    CHECK(!stack_peek(&s, &top));

    /* 压入 100 个元素，强制触发几次扩容（初始容量 8，翻倍到 16/32/64/128）。 */
    for (int i = 0; i < 100; i++) {
        CHECK(stack_push(&s, i));
    }
    CHECK(stack_len(&s) == 100);

    /* 后进先出：弹出的顺序应当是 99、98、...、0。 */
    for (int i = 99; i >= 0; i--) {
        CHECK(stack_pop(&s, &v));
        CHECK(v == i);
    }

    stack_free(&s); /* 忘了这一句就内存泄漏 */
    printf("stack tests passed\n");
    return 0;
}
