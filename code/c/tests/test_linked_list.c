#include "algods/ds/linked_list.h"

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
    LinkedList list;
    linked_list_init(&list);

    // region usage
    /* 头插三次。头指针始终指向最新插入的节点，所以链表是 3 -> 2 -> 1。 */
    linked_list_push_front(&list, 1);
    linked_list_push_front(&list, 2);
    linked_list_push_front(&list, 3);

    /* 弹出头节点：v 得到 3，链表剩下 2 -> 1。 */
    int v;
    linked_list_pop_front(&list, &v);

    /* 原地反转：2 -> 1 变成 1 -> 2。 */
    linked_list_reverse(&list);
    // endregion usage

    CHECK(v == 3);
    CHECK(linked_list_len(&list) == 2);
    CHECK(linked_list_find(&list, 1) == 0);
    CHECK(linked_list_find(&list, 2) == 1);
    CHECK(linked_list_find(&list, 99) == -1); /* 找不到返回 -1 */

    CHECK(linked_list_pop_front(&list, &v));
    CHECK(v == 1);
    CHECK(linked_list_pop_front(&list, &v));
    CHECK(v == 2);
    CHECK(linked_list_is_empty(&list));
    CHECK(!linked_list_pop_front(&list, &v)); /* 空链表弹出必须返回 false */

    /* 空表和单节点表的反转都应该是安全的空操作。 */
    linked_list_reverse(&list);
    CHECK(linked_list_is_empty(&list));

    linked_list_push_front(&list, 7);
    linked_list_reverse(&list);
    CHECK(linked_list_len(&list) == 1);
    CHECK(linked_list_find(&list, 7) == 0);

    /* 长链表：头插得到 99..0，反转后应当正好是 0..99。 */
    linked_list_free(&list);
    linked_list_init(&list);
    for (int i = 0; i < 100; i++) {
        CHECK(linked_list_push_front(&list, i));
    }
    CHECK(linked_list_len(&list) == 100);
    linked_list_reverse(&list);
    for (int i = 0; i < 100; i++) {
        CHECK(linked_list_pop_front(&list, &v));
        CHECK(v == i);
    }
    CHECK(linked_list_is_empty(&list));

    linked_list_free(&list); /* 逐个释放节点，忘了就内存泄漏 */
    printf("linked_list tests passed\n");
    return 0;
}
