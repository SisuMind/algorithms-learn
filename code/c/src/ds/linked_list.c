#include "algods/ds/linked_list.h"

#include <stdlib.h>

void linked_list_init(LinkedList *list) {
    list->head = NULL;
    list->len = 0;
}

/* 逐个释放节点。链表没有「整体一块内存」，只能顺着 next 一路 free 下去。 */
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
    Node *node = malloc(sizeof(Node));
    if (node == NULL) {
        return false; /* 内存不足，链表保持原样 */
    }
    node->value = value;
    node->next = list->head;
    list->head = node;
    list->len++;
    return true;
}

bool linked_list_pop_front(LinkedList *list, int *out) {
    if (list->head == NULL) {
        return false;
    }
    Node *node = list->head;
    list->head = node->next;
    list->len--;
    *out = node->value;
    free(node); /* 弹出后节点不再属于链表，必须立即归还 */
    return true;
}

void linked_list_reverse(LinkedList *list) {
    Node *prev = NULL;
    Node *curr = list->head;
    while (curr != NULL) {
        Node *next = curr->next; /* 先存住后继，否则改 next 就找不到路了 */
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    list->head = prev;
}
// endregion core

int linked_list_find(const LinkedList *list, int value) {
    int index = 0;
    for (Node *curr = list->head; curr != NULL; curr = curr->next, index++) {
        if (curr->value == value) {
            return index;
        }
    }
    return -1;
}

bool linked_list_is_empty(const LinkedList *list) {
    return list->head == NULL;
}

size_t linked_list_len(const LinkedList *list) {
    return list->len;
}
