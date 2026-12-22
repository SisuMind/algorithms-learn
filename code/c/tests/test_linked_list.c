#include "algods/ds/linked_list.h"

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
    LinkedList list;
    linked_list_init(&list);

    // region usage
    linked_list_push_front(&list, 1);
    linked_list_push_front(&list, 2);
    linked_list_push_front(&list, 3); /* 头插：3 -> 2 -> 1 */

    int v;
    linked_list_pop_front(&list, &v); /* v == 3，剩 2 -> 1 */

    linked_list_reverse(&list); /* 反转：1 -> 2 */
    // endregion usage

    CHECK(v == 3);
    CHECK(linked_list_len(&list) == 2);
    CHECK(linked_list_find(&list, 1) == 0);
    CHECK(linked_list_find(&list, 2) == 1);
    CHECK(linked_list_find(&list, 99) == -1);

    CHECK(linked_list_pop_front(&list, &v));
    CHECK(v == 1);
    CHECK(linked_list_pop_front(&list, &v));
    CHECK(v == 2);
    CHECK(linked_list_is_empty(&list));
    CHECK(!linked_list_pop_front(&list, &v));

    /* 空表和单节点表的反转都应该是空操作。 */
    linked_list_reverse(&list);
    CHECK(linked_list_is_empty(&list));

    linked_list_push_front(&list, 7);
    linked_list_reverse(&list);
    CHECK(linked_list_len(&list) == 1);
    CHECK(linked_list_find(&list, 7) == 0);

    /* 长链表：验证长度计数和反转后的顺序。 */
    linked_list_free(&list);
    linked_list_init(&list);
    for (int i = 0; i < 100; i++) {
        CHECK(linked_list_push_front(&list, i));
    }
    CHECK(linked_list_len(&list) == 100);
    linked_list_reverse(&list); /* 头插得到 99..0，反转后是 0..99 */
    for (int i = 0; i < 100; i++) {
        CHECK(linked_list_pop_front(&list, &v));
        CHECK(v == i);
    }
    CHECK(linked_list_is_empty(&list));

    linked_list_free(&list);
    printf("linked_list tests passed\n");
    return 0;
}
