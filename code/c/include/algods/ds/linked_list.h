#ifndef ALGODS_DS_LINKED_LIST_H
#define ALGODS_DS_LINKED_LIST_H

#include <stdbool.h>
#include <stddef.h>

// region type
typedef struct Node {
    int value;
    struct Node *next; /* 指向下一个节点；末尾节点为 NULL */
} Node;

typedef struct {
    Node *head;
    size_t len;
} LinkedList;

void linked_list_init(LinkedList *list);
void linked_list_free(LinkedList *list);
bool linked_list_push_front(LinkedList *list, int value);
bool linked_list_pop_front(LinkedList *list, int *out);
void linked_list_reverse(LinkedList *list);
int linked_list_find(const LinkedList *list, int value);
bool linked_list_is_empty(const LinkedList *list);
size_t linked_list_len(const LinkedList *list);
// endregion type

#endif /* ALGODS_DS_LINKED_LIST_H */
