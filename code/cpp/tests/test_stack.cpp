#include "algods/ds/stack.hpp"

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
    algods::Stack<int> s;

    // region usage
    /* 依次入栈 1、2、3。栈顶是最后放进去的 3。 */
    s.push(1);
    s.push(2);
    s.push(3);

    /* peek 只看不动，栈顶还是 3。 */
    int top = s.peek(); // 3

    /* pop 把栈顶拿出来并返回。顺序正好和 push 相反：3、2、1。 */
    int v = s.pop(); // 3
    v = s.pop();     // 2
    v = s.pop();     // 1
    // endregion usage

    CHECK(top == 3);
    CHECK(v == 1);
    CHECK(s.empty());
    CHECK(s.size() == 0);

    /* 空栈上 pop / peek 必须抛 out_of_range，而不是返回垃圾值。 */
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

    /* 模板实例化：同一份代码用于另一种元素类型。 */
    algods::Stack<std::string> names;
    names.push("a");
    names.push("b");
    CHECK(names.pop() == "b");
    CHECK(names.size() == 1);

    std::printf("stack tests passed\n");
    return 0;
}
