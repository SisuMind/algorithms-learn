#ifndef ALGODS_DS_TREE_H
#define ALGODS_DS_TREE_H

/* Header guard: it stops the same header being #included twice, which would define everything twice. */
#include <stdbool.h>
#include <stddef.h>

// region type
/*
 * A binary search tree is made of nodes, and each node holds three things: a
 * value, a pointer to its left child and a pointer to its right child.
 *
 * The invariant that makes it a *search* tree: everything in a node's left
 * subtree is smaller than the node's value, and everything in its right subtree
 * is larger. Because of that rule, a lookup never scans the whole tree -- it
 * compares once, throws away half of what is left, and repeats.
 *
 * As in the linked list, the node writes `struct TreeNode *left` rather than
 * `TreeNode *left`: the typedef only takes effect once this line ends, so at
 * this point the name `TreeNode` does not exist yet.
 */
typedef struct TreeNode {
    int value;
    struct TreeNode *left;  /* everything below here is smaller; NULL when there is nothing */
    struct TreeNode *right; /* everything below here is larger; NULL when there is nothing */
} TreeNode;

/*
 * The tree itself only needs a root pointer.
 * size is stored separately so that "how many nodes" is O(1) instead of O(n);
 * the price is that every insertion has to keep it up to date.
 */
typedef struct {
    TreeNode *root; /* the top node; NULL for an empty tree */
    size_t size;
} Tree;

/* Init: the root is set to NULL and the size to 0. This step allocates no memory. */
void tree_init(Tree *t);

/*
 * Free every node. A tree is not one block of memory the way an array is, so we
 * have to walk it and free node by node. After this the Tree must not be used
 * again unless it is re-initialised.
 */
void tree_free(Tree *t);

/*
 * Insert. Returns true on success; when memory runs out it returns false and the
 * tree is left exactly as it was.
 *
 * Inserting a value that is already present is a no-op and still returns true:
 * the tree keeps one node per distinct value, so tree_size does not change.
 */
bool tree_insert(Tree *t, int value);

/* Whether the value is in the tree. */
bool tree_find(const Tree *t, int value);

/*
 * Smallest / largest value, written into *out. Returns false on an empty tree
 * and leaves *out untouched.
 *
 * C has no exceptions, so an error can only be signalled through a return value;
 * that is why every operation that can fail returns bool.
 */
bool tree_min(const Tree *t, int *out);
bool tree_max(const Tree *t, int *out);

/*
 * In-order walk: writes the values in ascending order into out, which must have
 * room for at least tree_size(t) ints. Returns how many values were written.
 *
 * C cannot return a growable array, so the caller sizes the buffer and the
 * function reports how much of it was used.
 */
size_t tree_in_order(const Tree *t, int *out, size_t cap);

/*
 * Height: the number of edges on the longest root-to-leaf path. An empty tree
 * has height -1, a single node has height 0.
 */
int tree_height(const Tree *t);

bool tree_is_empty(const Tree *t);
size_t tree_size(const Tree *t);
// endregion type

#endif /* ALGODS_DS_TREE_H */
