#include "algods/ds/linked_list.h"

#include <stdlib.h>

void linked_list_init(LinkedList *list) {
    list->head = NULL;
    list->len = 0;
}

/*
 * 释放整条链。
 *
 * 链表和数组最大的不同就在这里：数组是一整块内存，free 一次就完事；
 * 链表的每个节点是各自 malloc 出来的，必须顺着 next 一个一个 free。
 *
 * 循环里【必须】先把 curr->next 存进局部变量，再 free(curr)。
 * free 之后再读 curr->next 就是读已释放的内存（use-after-free），
 * 编译器不会拦你，运行时可能碰巧正常，也可能直接崩。
 */
void linked_list_free(LinkedList *list) {
    Node *curr = list->head;
    while (curr != NULL) {
        Node *next = curr->next;
        free(curr);
        curr = next;
    }
    list->head = NULL;
    list->len = 0;
}

// region core
bool linked_list_push_front(LinkedList *list, int value) {
    /* 每个节点都要单独申请内存。C 没有自动回收，忘了 free 就泄漏。 */
    Node *node = malloc(sizeof(Node));
    if (node == NULL) {
        return false; /* 内存不足：链表保持原样，调用方要处理这个失败 */
    }
    node->value = value;
    /* 第一步：新节点指向原来的头节点。顺序不能反，
       先改 list->head 就找不到原来那一串了。 */
    node->next = list->head;
    /* 第二步：头指针指向新节点。 */
    list->head = node;
    list->len++;
    return true;
}

bool linked_list_pop_front(LinkedList *list, int *out) {
    if (list->head == NULL) {
        return false;
    }
    Node *node = list->head;      /* 先抓住要移除的节点 */
    list->head = node->next;      /* 头指针后移，它就脱离链表了 */
    list->len--;
    *out = node->value;           /* 把值抄出来，因为下一行就要销毁节点了 */
    free(node);                   /* 必须在读完之后释放 */
    return true;
}

void linked_list_reverse(LinkedList *list) {
    Node *prev = NULL;
    Node *curr = list->head;
    while (curr != NULL) {
        /* 关键一步：改 curr->next 之前先把后继存下来，
           否则指针一改，后面的节点就再也找不到了。 */
        Node *next = curr->next;
        curr->next = prev; /* 指针掉头，指向前驱 */
        prev = curr;       /* prev 往前挪 */
        curr = next;       /* curr 往前挪 */
    }
    /* 循环结束时 curr 是 NULL，prev 停在原来的尾巴上，它就是新链表的头。 */
    list->head = prev;
}
// endregion core

int linked_list_find(const LinkedList *list, int value) {
    int index = 0;
    /* 链表没有下标访问，只能顺着 next 一个一个走，所以查找是 O(n)。 */
    for (Node *curr = list->head; curr != NULL; curr = curr->next, index++) {
        if (curr->value == value) {
            return index;
        }
    }
    return -1; /* 约定用 -1 表示没找到 */
}

bool linked_list_is_empty(const LinkedList *list) {
    return list->head == NULL;
}

size_t linked_list_len(const LinkedList *list) {
    return list->len;
}
