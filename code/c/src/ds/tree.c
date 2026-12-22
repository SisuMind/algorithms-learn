#include "algods/ds/tree.h"

#include <stdlib.h> /* malloc / free come from here */

void tree_init(Tree *t) {
    /* No memory is allocated, so an empty tree has root == NULL. */
    t->root = NULL;
    t->size = 0;
}

/*
 * Release the whole tree.
 *
 * This is where a tree differs most from an array: an array is a single block of
 * memory and one free finishes the job, but every tree node was malloc'ed on its
 * own, so we have to walk the tree and free them one at a time.
 *
 * Recursion is the natural shape here: "free this node" means "free its left
 * subtree, free its right subtree, then free the node itself". The order matters
 * only in that the node itself must be freed LAST -- reading left / right after
 * the free would mean reading freed memory (use-after-free), which the compiler
 * will not stop you from doing and which may crash at run time.
 */
static void free_subtree(TreeNode *node) {
    if (node == NULL) {
        return; /* an empty subtree owns nothing */
    }
    free_subtree(node->left);
    free_subtree(node->right);
    free(node);
}

void tree_free(Tree *t) {
    free_subtree(t->root);
    /* Null the pointer so a later stray use cannot touch the freed memory. */
    t->root = NULL;
    t->size = 0;
}

/*
 * Allocate one node. Returns NULL when memory runs out; the caller has to handle
 * that, because C has no automatic reclamation and no exceptions.
 */
static TreeNode *node_new(int value) {
    TreeNode *node = malloc(sizeof(TreeNode));
    if (node == NULL) {
        return NULL;
    }
    node->value = value;
    /* A brand new node is a leaf. Forgetting these two lines would leave the
       pointers holding whatever was in that memory before -- a very hard bug. */
    node->left = NULL;
    node->right = NULL;
    return node;
}

// region core
/*
 * Insert into the subtree hanging off *slot.
 *
 * `slot` is the address of the pointer the new node has to go into: either
 * &t->root or the left / right field of some node further down. Walking with a
 * pointer-to-pointer means we never need a "parent" pointer and never have to
 * special-case the root. Returns true when a new node was created.
 *
 * Recursion fits a tree perfectly: the part below a node is itself a tree, so
 * "insert into this subtree" is the very same problem one level down. The
 * invariant tells us which side to descend into, so we only ever recurse into ONE
 * child and never both -- that is why insert is O(h) and not O(n).
 */
static bool insert_into(TreeNode **slot, int value, size_t *size) {
    if (*slot == NULL) {
        TreeNode *node = node_new(value);
        if (node == NULL) {
            return false; /* out of memory: the tree is left exactly as it was */
        }
        *slot = node;
        (*size)++;
        return true;
    }
    if (value < (*slot)->value) {
        return insert_into(&(*slot)->left, value, size);
    }
    if (value > (*slot)->value) {
        return insert_into(&(*slot)->right, value, size);
    }
    /* value == (*slot)->value: already present. Doing nothing keeps duplicates
       out, and the size is left alone because no node was created. */
    return true;
}

bool tree_insert(Tree *t, int value) {
    return insert_into(&t->root, value, &t->size);
}

/*
 * At every node the invariant lets us throw away a whole subtree: smaller means
 * left, larger means right. A lookup therefore walks a single path from the root
 * downwards, which is at most h + 1 nodes.
 */
static bool find_in(const TreeNode *node, int value) {
    if (node == NULL) {
        return false; /* walked off the end of a branch */
    }
    if (value == node->value) {
        return true;
    }
    /* Only one of the two recursive calls is ever made, so the search follows a
       single root-to-leaf path instead of visiting every node. */
    if (value < node->value) {
        return find_in(node->left, value);
    }
    return find_in(node->right, value);
}

bool tree_find(const Tree *t, int value) {
    return find_in(t->root, value);
}

bool tree_min(const Tree *t, int *out) {
    if (t->root == NULL) {
        return false;
    }
    /* The smallest value is the leftmost node: the invariant says everything
       smaller than a node sits on its left, so keep going left until there is no
       left child. The right side never has to be looked at. */
    const TreeNode *curr = t->root;
    while (curr->left != NULL) {
        curr = curr->left;
    }
    *out = curr->value;
    return true;
}

bool tree_max(const Tree *t, int *out) {
    if (t->root == NULL) {
        return false;
    }
    /* Mirror image of min: keep going right until there is no right child. */
    const TreeNode *curr = t->root;
    while (curr->right != NULL) {
        curr = curr->right;
    }
    *out = curr->value;
    return true;
}

/*
 * The visiting order is "left subtree, this node, right subtree". By the
 * invariant every value on the left is smaller than this node and every value on
 * the right is larger, and the two recursive calls have already sorted their own
 * subtrees -- so the three pieces concatenate into one ascending run.
 *
 * `*n` is how many values have been written so far, and `cap` is how much room
 * out actually has. Checking `*n < cap` keeps a wrong-sized buffer from being
 * written past its end, which is a memory corruption bug in C.
 */
static void collect(const TreeNode *node, int *out, size_t cap, size_t *n) {
    if (node == NULL) {
        return; /* an empty subtree contributes nothing; this stops the recursion */
    }
    collect(node->left, out, cap, n); /* 1. everything smaller, already sorted */
    if (*n < cap) {
        out[(*n)++] = node->value; /* 2. this node, larger than all of the above */
    }
    collect(node->right, out, cap, n); /* 3. everything larger, already sorted */
}

size_t tree_in_order(const Tree *t, int *out, size_t cap) {
    size_t n = 0;
    collect(t->root, out, cap, &n);
    return n;
}

/*
 * The longest path through a node is the longer of the two paths below it, plus
 * the single edge joining the node to its child. Returning -1 for an empty
 * subtree is what makes the arithmetic come out right: a leaf's height is
 * max(-1, -1) + 1 = 0.
 */
static int height_of(const TreeNode *node) {
    if (node == NULL) {
        return -1;
    }
    int left = height_of(node->left);
    int right = height_of(node->right);
    return (left > right ? left : right) + 1;
}

int tree_height(const Tree *t) {
    return height_of(t->root);
}
// endregion core

bool tree_is_empty(const Tree *t) {
    return t->root == NULL;
}

size_t tree_size(const Tree *t) {
    return t->size;
}
