#ifndef ALGODS_DS_LINKED_LIST_H
#define ALGODS_DS_LINKED_LIST_H

#include <stdbool.h>
#include <stddef.h>

// region type
/*
 * 链表由「节点」串成，每个节点有两样东西：一个值，一个指向下一个节点的指针。
 *
 * 注意节点里的写法是 `struct Node *next` 而不是 `Node *next`。
 * 原因：typedef 要到这一行结束才生效，此时 `Node` 这个名字还不存在，
 * 所以必须带上 struct 关键字。C++ 里不需要这么写。
 */
typedef struct Node {
    int value;
    struct Node *next; /* 指向下一个节点；最后一个节点的 next 是 NULL */
} Node;

/*
 * 链表本身只需要一个头指针。
 * len 单独存一份，是为了让「求长度」是 O(1) 而不是 O(n)；
 * 代价是每次增删节点都必须同步更新它。
 */
typedef struct {
    Node *head; /* 第一个节点；空链表时为 NULL */
    size_t len;
} LinkedList;

void linked_list_init(LinkedList *list);

/* 释放整条链。链表不像数组是一整块内存，必须顺着 next 逐个 free。 */
void linked_list_free(LinkedList *list);

/* 头插。成功返回 true；malloc 失败返回 false，链表保持原样。 */
bool linked_list_push_front(LinkedList *list, int value);

/* 头删：把头节点的值写进 *out 并移除该节点。空链表返回 false。 */
bool linked_list_pop_front(LinkedList *list, int *out);

/* 原地反转整条链。 */
void linked_list_reverse(LinkedList *list);

/* 返回第一个等于 value 的节点的下标，找不到返回 -1。 */
int linked_list_find(const LinkedList *list, int value);

bool linked_list_is_empty(const LinkedList *list);
size_t linked_list_len(const LinkedList *list);
// endregion type

#endif /* ALGODS_DS_LINKED_LIST_H */
