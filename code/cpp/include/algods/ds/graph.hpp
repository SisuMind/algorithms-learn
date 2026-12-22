#pragma once
/* #pragma once is the modern spelling; it does the same job as an include-guard
   macro: it guarantees this file is compiled only once. */

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <vector>

namespace algods {

// region type
/*
 * A graph in C++ is a plain class. The whole layout is one line:
 *
 *   adjacency_  a vector of vectors — adjacency_[v] holds the ids of the vertices
 *               that v points at, in the order the edges were added. The vertex id
 *               is the index into the outer vector, so ids run 0, 1, 2, ... and are
 *               never reused.
 *   edge_count_ a counter, so edge_count() is O(1) instead of summing every list.
 *
 * std::vector grows and releases its own memory, which is why there is no destructor
 * and no copy constructor to delete here — nothing in this class owns a raw pointer.
 */
class Graph {
public:
    std::size_t add_vertex();
    void add_edge(int from, int to);
    bool has_edge(int from, int to) const;
    const std::vector<int> &neighbors(int v) const;
    std::size_t vertex_count() const;
    std::size_t edge_count() const;
    bool is_empty() const;

private:
    void check(int v) const;

    std::vector<std::vector<int>> adjacency_;
    std::size_t edge_count_ = 0;
};
// endregion type

inline void Graph::check(int v) const {
    /* v is a signed int so that a negative id can be rejected here. Comparing it against
       the size directly would convert it to a huge unsigned value and let it slip past. */
    if (v < 0 || static_cast<std::size_t>(v) >= adjacency_.size()) {
        throw std::out_of_range("vertex id out of range");
    }
}

// region core
inline std::size_t Graph::add_vertex() {
    /* The new vertex starts with an empty neighbour list; the id is simply
       "how many vertices existed before this call". */
    adjacency_.emplace_back();
    return adjacency_.size() - 1;
}

inline void Graph::add_edge(int from, int to) {
    check(from);
    check(to);

    /* De-duplicate. Without this check a repeated add_edge would store the same
       neighbour twice and every traversal would visit that vertex twice. */
    std::vector<int> &out = adjacency_[static_cast<std::size_t>(from)];
    if (std::find(out.begin(), out.end(), to) != out.end()) {
        return; /* already there: nothing to do, and edge_count_ must not move */
    }
    out.push_back(to);
    edge_count_++;
}

inline bool Graph::has_edge(int from, int to) const {
    check(from);
    check(to);

    /* A linear scan of one neighbour list — no index to jump to. That is the price an
       adjacency list pays for using O(V + E) memory instead of an O(V^2) matrix. */
    const std::vector<int> &out = adjacency_[static_cast<std::size_t>(from)];
    return std::find(out.begin(), out.end(), to) != out.end();
}

inline const std::vector<int> &Graph::neighbors(int v) const {
    check(v);

    /* A const reference, not a copy: the caller can read the neighbours but cannot
       modify them, so handing out the internal vector is safe and costs O(1). */
    return adjacency_[static_cast<std::size_t>(v)];
}
// endregion core

inline std::size_t Graph::vertex_count() const {
    return adjacency_.size();
}

inline std::size_t Graph::edge_count() const {
    return edge_count_;
}

inline bool Graph::is_empty() const {
    return adjacency_.empty();
}

} // namespace algods
