#pragma once
/* #pragma once is the modern spelling; it does the same job as an include-guard
   macro: it guarantees this file is compiled only once. */

#include <cstddef>
#include <stdexcept>
#include <vector>

namespace algods {

// region type
/*
 * A binary search tree is made of nodes, and each node holds three things: a
 * value, a pointer to its left child and a pointer to its right child.
 *
 * The invariant that makes it a *search* tree: everything in a node's left
 * subtree is smaller than the node's value, and everything in its right subtree
 * is larger. Because of that rule a lookup never scans the whole tree -- it
 * compares once, throws away half of what is left, and repeats.
 *
 * The nodes are exclusively-owned raw pointers, so this class has to manage
 * memory by itself. Unlike a vector, a tree has no "one big block of memory" it
 * can hand to the library to free; the only option is a destructor that walks the
 * tree and deletes the nodes one by one.
 */
class Tree {
public:
    Tree() = default;

    /*
     * Copying is disabled. The default copy would duplicate the root_ pointer
     * as-is, leaving two trees pointing at the same nodes, and each destructor
     * would then delete them -- a double free, and an instant crash. With copying
     * disabled, any place that tries to copy fails to compile instead of leaving a
     * time bomb.
     */
    Tree(const Tree &) = delete;
    Tree &operator=(const Tree &) = delete;

    ~Tree();

    void insert(int value);
    bool find(int value) const;
    int min() const;
    int max() const;
    std::vector<int> in_order() const;
    int height() const;
    bool empty() const;
    std::size_t size() const;

private:
    struct Node {
        int value;
        Node *left;
        Node *right;
        /* Constructor: sets the value and makes the node a leaf in one go, at the
           moment the node is created. */
        Node(int v) : value(v), left(nullptr), right(nullptr) {}
    };

    /*
     * The recursive helpers take a reference to the pointer the new node has to go
     * into, rather than the node itself. That way the root needs no special case:
     * root_ is just another slot.
     */
    static bool insert_into(Node *&slot, int value);
    static bool contains(const Node *node, int value);
    static void collect(const Node *node, std::vector<int> &out);
    static int height_of(const Node *node);
    static void destroy(Node *node);

    Node *root_ = nullptr;
    std::size_t size_ = 0;
};
// endregion type

// region core
inline void Tree::destroy(Node *node) {
    if (node == nullptr) {
        return; /* an empty subtree owns nothing */
    }
    destroy(node->left);
    destroy(node->right);
    /* delete the node itself LAST: reading left / right after the delete would be
       reading freed memory. Note it is delete, not delete[] -- each node was
       produced by a plain new of a single object. */
    delete node;
}

inline Tree::~Tree() {
    /* Called automatically when the tree leaves scope -- this is RAII: no need to
       free anything by hand on every return path. */
    destroy(root_);
}

/*
 * Recursion fits a tree perfectly: the part below a node is itself a tree, so
 * "insert into this subtree" is the very same problem one level down. The
 * invariant tells us which side to descend into, so we only ever recurse into ONE
 * child and never both -- that is why insert is O(h) and not O(n).
 *
 * Returns true when a new node was created, so insert knows whether to bump the
 * size.
 */
inline bool Tree::insert_into(Node *&slot, int value) {
    if (slot == nullptr) {
        slot = new Node(value); /* allocate + initialise as a leaf in one step */
        return true;
    }
    if (value < slot->value) {
        return insert_into(slot->left, value);
    }
    if (value > slot->value) {
        return insert_into(slot->right, value);
    }
    /* value == slot->value: already present. Doing nothing keeps duplicates out,
       and returning false stops insert from bumping the size. */
    return false;
}

inline void Tree::insert(int value) {
    /* Inserting a value that is already present is a no-op: the tree keeps one
       node per distinct value, so size() does not change. */
    if (insert_into(root_, value)) {
        ++size_;
    }
}

/*
 * At every node the invariant lets us throw away a whole subtree: smaller means
 * left, larger means right. A lookup therefore walks a single path from the root
 * downwards, which is at most h + 1 nodes.
 */
inline bool Tree::contains(const Node *node, int value) {
    if (node == nullptr) {
        return false; /* walked off the end of a branch */
    }
    if (value == node->value) {
        return true;
    }
    /* Only one of the two recursive calls is ever made, so the search follows a
       single root-to-leaf path instead of visiting every node. */
    if (value < node->value) {
        return contains(node->left, value);
    }
    return contains(node->right, value);
}

inline bool Tree::find(int value) const {
    return contains(root_, value);
}

inline int Tree::min() const {
    if (root_ == nullptr) {
        /* C++ has exceptions, so an empty tree simply throws -- far harder to
           ignore than a returned bool. */
        throw std::out_of_range("min from empty tree");
    }
    /* The smallest value is the leftmost node: the invariant says everything
       smaller than a node sits on its left, so keep going left until there is no
       left child. The right side never has to be looked at. */
    const Node *curr = root_;
    while (curr->left != nullptr) {
        curr = curr->left;
    }
    return curr->value;
}

inline int Tree::max() const {
    if (root_ == nullptr) {
        throw std::out_of_range("max from empty tree");
    }
    /* Mirror image of min: keep going right until there is no right child. */
    const Node *curr = root_;
    while (curr->right != nullptr) {
        curr = curr->right;
    }
    return curr->value;
}

/*
 * The visiting order is "left subtree, this node, right subtree". By the
 * invariant every value on the left is smaller than this node and every value on
 * the right is larger, and the two recursive calls have already sorted their own
 * subtrees -- so the three pieces concatenate into one ascending run.
 */
inline void Tree::collect(const Node *node, std::vector<int> &out) {
    if (node == nullptr) {
        return; /* an empty subtree contributes nothing; this stops the recursion */
    }
    collect(node->left, out);      /* 1. everything smaller, already sorted */
    out.push_back(node->value);    /* 2. this node, larger than all of the above */
    collect(node->right, out);     /* 3. everything larger, already sorted */
}

inline std::vector<int> Tree::in_order() const {
    std::vector<int> out;
    collect(root_, out);
    return out;
}

/*
 * The longest path through a node is the longer of the two paths below it, plus
 * the single edge joining the node to its child. Returning -1 for an empty
 * subtree is what makes the arithmetic come out right: a leaf's height is
 * max(-1, -1) + 1 = 0.
 */
inline int Tree::height_of(const Node *node) {
    if (node == nullptr) {
        return -1;
    }
    const int left = height_of(node->left);
    const int right = height_of(node->right);
    return (left > right ? left : right) + 1;
}

inline int Tree::height() const {
    return height_of(root_);
}
// endregion core

inline bool Tree::empty() const {
    return root_ == nullptr;
}

inline std::size_t Tree::size() const {
    return size_;
}

} // namespace algods
