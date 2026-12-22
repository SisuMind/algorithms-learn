#include "algods/ds/queue.hpp"

#include <cstdio>
#include <stdexcept>
#include <string>

/*
 * Deliberately not <cassert>'s assert: a Release build defines NDEBUG and compiles
 * the assertions away entirely, which would turn these tests into an empty run.
 * So we define our own CHECK, which prints the location and returns 1 on failure.
 */
#define CHECK(cond)                                                                  \
    do {                                                                             \
        if (!(cond)) {                                                               \
            std::fprintf(stderr, "CHECK failed: %s (%s:%d)\n", #cond, __FILE__, __LINE__); \
            return 1;                                                                \
        }                                                                            \
    } while (0)

int main() {
    algods::Queue<int> q;

    // region usage
    /* Enqueue 1, 2, 3 in order. The front of the queue is the 1 that went in first. */
    q.enqueue(1);
    q.enqueue(2);
    q.enqueue(3);

    /* front only looks, it does not remove anything, so the front is still 1. */
    int front = q.front(); // 1

    /* dequeue takes the front off and returns it, in exactly the enqueue order: 1, 2, 3. */
    int v = q.dequeue(); // 1
    v = q.dequeue();     // 2
    v = q.dequeue();     // 3
    // endregion usage

    CHECK(front == 1);
    CHECK(v == 3);
    CHECK(q.empty());
    CHECK(q.size() == 0);

    /* dequeue / front on an empty queue must throw out_of_range rather than hand back
       a garbage value. */
    bool threw = false;
    try {
        q.dequeue();
    } catch (const std::out_of_range &) {
        threw = true;
    }
    CHECK(threw);

    threw = false;
    try {
        q.front();
    } catch (const std::out_of_range &) {
        threw = true;
    }
    CHECK(threw);

    /* Wrap-around: enqueue 5 and dequeue 5 so head sits at index 5 with every slot behind
       it free, then enqueue 5 more. Those writes land on indices 5, 6, 7 and then wrap to
       0 and 1, reusing the slots the dequeues freed. */
    for (int i = 0; i < 5; i++) {
        q.enqueue(i);
    }
    for (int i = 0; i < 5; i++) {
        CHECK(q.dequeue() == i);
    }
    CHECK(q.empty());

    for (int i = 100; i < 105; i++) {
        q.enqueue(i);
    }
    CHECK(q.size() == 5);
    for (int i = 100; i < 105; i++) {
        CHECK(q.dequeue() == i);
    }
    CHECK(q.empty());

    /* Growth: 100 elements need 8 -> 16 -> 32 -> 64 -> 128, so several grows happen. */
    for (int i = 0; i < 100; i++) {
        q.enqueue(i);
    }
    CHECK(q.size() == 100);
    for (int i = 0; i < 100; i++) {
        CHECK(q.dequeue() == i);
    }
    CHECK(q.empty());

    /* Template instantiation: the same code serving a different element type. */
    algods::Queue<std::string> names;
    names.enqueue("a");
    names.enqueue("b");
    CHECK(names.front() == "a");
    CHECK(names.dequeue() == "a");
    CHECK(names.size() == 1);

    std::printf("queue tests passed\n");
    return 0;
}
