#include "algods/ds/linked_list.hpp"

#include <cstdio>
#include <stdexcept>
#include <string>

/*
 * 不用 <cassert> 的 assert：Release 构建会定义 NDEBUG，把断言整个编译掉，
 * 那时测试就变成空跑了。这里自己定义一个 CHECK，失败时打印位置并返回 1。
 */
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
    /* 头插三次。头指针始终指向最新插入的节点，所以链表是 3 -> 2 -> 1。 */
    list.push_front(1);
    list.push_front(2);
    list.push_front(3);

    /* 弹出头节点：v 得到 3，链表剩下 2 -> 1。 */
    int v = list.pop_front(); // 3

    /* 原地反转：2 -> 1 变成 1 -> 2。 */
    list.reverse();
    // endregion usage

    CHECK(v == 3);
    CHECK(list.size() == 2);
    CHECK(list.find(1) == 0);
    CHECK(list.find(2) == 1);
    CHECK(list.find(99) == -1); /* 找不到返回 -1 */

    CHECK(list.pop_front() == 1);
    CHECK(list.pop_front() == 2);
    CHECK(list.empty());

    /* 空链表弹出必须抛 out_of_range，而不是返回垃圾值。 */
    bool threw = false;
    try {
        list.pop_front();
    } catch (const std::out_of_range &) {
        threw = true;
    }
    CHECK(threw);

    /* 空表反转是空操作。 */
    list.reverse();
    CHECK(list.empty());

    /* 模板实例化：同一份代码用于另一种元素类型。 */
    algods::LinkedList<std::string> names;
    names.push_front("a");
    names.push_front("b");
    names.reverse(); /* b -> a 反转成 a -> b */
    CHECK(names.pop_front() == "a");
    CHECK(names.size() == 1);

    /* 离开作用域时 ~LinkedList 逐个 delete 节点，不需要手动释放。 */
    std::printf("linked_list tests passed\n");
    return 0;
}
