#include "algods/ds/stack.hpp"

#include <cstdio>
#include <stdexcept>
#include <string>

#define CHECK(cond)                                                                  \
    do {                                                                             \
        if (!(cond)) {                                                               \
            std::fprintf(stderr, "CHECK failed: %s (%s:%d)\n", #cond, __FILE__, __LINE__); \
            return 1;                                                                \
        }                                                                            \
    } while (0)

int main() {
    algods::Stack<int> s;

    // region usage
    s.push(1);
    s.push(2);
    s.push(3);

    int top = s.peek(); // 3
    int v = s.pop();    // 3
    v = s.pop();        // 2
    v = s.pop();        // 1
    // endregion usage

    CHECK(top == 3);
    CHECK(v == 1);
    CHECK(s.empty());
    CHECK(s.size() == 0);

    bool threw = false;
    try {
        s.pop();
    } catch (const std::out_of_range &) {
        threw = true;
    }
    CHECK(threw);

    threw = false;
    try {
        s.peek();
    } catch (const std::out_of_range &) {
        threw = true;
    }
    CHECK(threw);

    // 模板实例化：同一份代码用于另一种元素类型
    algods::Stack<std::string> names;
    names.push("a");
    names.push("b");
    CHECK(names.pop() == "b");
    CHECK(names.size() == 1);

    std::printf("stack tests passed\n");
    return 0;
}
