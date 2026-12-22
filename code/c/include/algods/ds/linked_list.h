#ifndef ALGODS_DS_LINKED_LIST_H
#define ALGODS_DS_LINKED_LIST_H

#include <stdbool.h>
#include <stddef.h>

// region type
/*
 * A linked list is a chain of "nodes", and each node holds two things: a value, and a
 * pointer to the next node.
 *
 * Note that the node writes `struct Node *next` rather than `Node *next`.
 * Why: the typedef only takes effect once this line ends, so at this point the name
 * `Node` does not exist yet and the struct keyword is required. C++ would not need it.
 */
typedef struct Node {
    int value;
    struct Node *next; /* points at the next node; the last node's next is NULL */
} Node;

/*
 * The list itself only needs a head pointer.
 * len is stored separately so that "how long is it" is O(1) instead of O(n);
 * the price is that every insertion or removal has to update it in step.
 */
typedef struct {
    Node *head; /* the first node; NULL for an empty list */
    size_t len;
} LinkedList;

void linked_list_init(LinkedList *list);

/* Free the whole chain. A list is not one block of memory the way an array is, so we must follow next and free node by node. */
void linked_list_free(LinkedList *list);

/* Insert at the front. Returns true on success; if malloc fails it returns false and the list is left as it was. */
bool linked_list_push_front(LinkedList *list, int value);

/* Remove the head: writes the head node's value into *out and drops that node. Returns false on an empty list. */
bool linked_list_pop_front(LinkedList *list, int *out);

/* Reverse the whole chain in place. */
void linked_list_reverse(LinkedList *list);

/* Returns the index of the first node equal to value, or -1 when there is none. */
int linked_list_find(const LinkedList *list, int value);

bool linked_list_is_empty(const LinkedList *list);
size_t linked_list_len(const LinkedList *list);
// endregion type

#endif /* ALGODS_DS_LINKED_LIST_H */
