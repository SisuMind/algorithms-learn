#include "algods/ds/linked_list.hpp"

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
    algods::LinkedList<int> list;

    // region usage
    list.push_front(1);
    list.push_front(2);
    list.push_front(3); // 头插：3 -> 2 -> 1

    int v = list.pop_front(); // 3，剩 2 -> 1

    list.reverse(); // 反转：1 -> 2
    // endregion usage

    CHECK(v == 3);
    CHECK(list.size() == 2);
    CHECK(list.find(1) == 0);
    CHECK(list.find(2) == 1);
    CHECK(list.find(99) == -1);

    CHECK(list.pop_front() == 1);
    CHECK(list.pop_front() == 2);
    CHECK(list.empty());

    bool threw = false;
    try {
        list.pop_front();
    } catch (const std::out_of_range &) {
        threw = true;
    }
    CHECK(threw);

    // 空表反转是空操作
    list.reverse();
    CHECK(list.empty());

    // 模板实例化：同一份代码用于另一种元素类型
    algods::LinkedList<std::string> names;
    names.push_front("a");
    names.push_front("b");
    names.reverse(); // b -> a 反转成 a -> b
    CHECK(names.pop_front() == "a");
    CHECK(names.size() == 1);

    // 离开作用域时 ~LinkedList 逐个 delete 节点
    std::printf("linked_list tests passed\n");
    return 0;
}
