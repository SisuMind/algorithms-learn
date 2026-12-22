#include "algods/ds/linked_list.h"

#include <stdlib.h>

void linked_list_init(LinkedList *list) {
    list->head = NULL;
    list->len = 0;
}

/*
 * Free the whole chain.
 *
 * This is where a list differs most from an array: an array is a single block of memory
 * and one free finishes the job; every list node was malloc'ed on its own, so we have to
 * follow next and free them one at a time.
 *
 * Inside the loop we MUST save curr->next into a local variable before free(curr).
 * Reading curr->next after the free means reading freed memory (use-after-free); the
 * compiler will not stop you, and at run time it may happen to work or it may just crash.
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
    /* Every node needs its own allocation. C has no automatic reclamation, so forgetting to free leaks. */
    Node *node = malloc(sizeof(Node));
    if (node == NULL) {
        return false; /* out of memory: the list is left as it was, and the caller has to handle the failure */
    }
    node->value = value;
    /* Step one: the new node points at the old head. The order cannot be swapped --
       changing list->head first would lose the rest of the chain. */
    node->next = list->head;
    /* Step two: the head pointer moves to the new node. */
    list->head = node;
    list->len++;
    return true;
}

bool linked_list_pop_front(LinkedList *list, int *out) {
    if (list->head == NULL) {
        return false;
    }
    Node *node = list->head;      /* grab the node we are about to remove first */
    list->head = node->next;      /* move the head along; that node is now out of the list */
    list->len--;
    *out = node->value;           /* copy the value out, because the next line destroys the node */
    free(node);                   /* must be freed only after we have finished reading it */
    return true;
}

void linked_list_reverse(LinkedList *list) {
    Node *prev = NULL;
    Node *curr = list->head;
    while (curr != NULL) {
        /* The crucial step: save the successor before overwriting curr->next,
           otherwise once the pointer flips, the nodes behind it can never be found again. */
        Node *next = curr->next;
        curr->next = prev; /* turn the pointer around so it aims at the predecessor */
        prev = curr;       /* prev moves forward */
        curr = next;       /* curr moves forward */
    }
    /* When the loop ends curr is NULL and prev has stopped on what used to be the tail, which is the new head. */
    list->head = prev;
}
// endregion core

int linked_list_find(const LinkedList *list, int value) {
    int index = 0;
    /* A list has no indexed access; we can only walk next one node at a time, so lookup is O(n). */
    for (Node *curr = list->head; curr != NULL; curr = curr->next, index++) {
        if (curr->value == value) {
            return index;
        }
    }
    return -1; /* by convention -1 means "not found" */
}

bool linked_list_is_empty(const LinkedList *list) {
    return list->head == NULL;
}

size_t linked_list_len(const LinkedList *list) {
    return list->len;
}
