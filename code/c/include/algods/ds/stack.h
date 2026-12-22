#ifndef ALGODS_DS_STACK_H
#define ALGODS_DS_STACK_H

/* 头文件保护：防止同一个头文件被 #include 两次导致重复定义。 */
#include <stdbool.h>
#include <stddef.h>

// region type
/*
 * C 没有类，也没有泛型，所以栈在这里就是一个结构体加一组函数。
 * 它的本质是「一块连续内存 + 当前长度」：
 *
 *   data:  指向堆上的一块连续内存，元素从 data[0] 摆到 data[len-1]
 *   len:   当前栈里有几个元素。栈顶就是 data[len - 1]
 *   cap:   data 这块内存最多能装几个元素（容量 ≥ 长度）
 *
 * C 的动态数组必须自己记容量，因为要自己决定什么时候扩容、扩到多大。
 */
typedef struct {
    int *data;
    size_t len;
    size_t cap;
} Stack;

/* 初始化：指针置空，长度和容量置 0。注意这一步不分配内存。 */
void stack_init(Stack *s);

/* 释放：把 data 还给系统。调用后这个 Stack 不能再用，除非重新 init。 */
void stack_free(Stack *s);

/* 入栈。成功返回 true；内存不足返回 false，此时栈保持原样不变。 */
bool stack_push(Stack *s, int value);

/*
 * 出栈：把栈顶元素写进 *out，然后把它从栈里移除。
 * 栈空时返回 false，*out 不会被修改。
 *
 * C 没有异常，错误只能靠返回值传递，所以每个可能失败的操作都返回 bool。
 */
bool stack_pop(Stack *s, int *out);

/* 查看栈顶：写进 *out 但不移除。栈空时返回 false。 */
bool stack_peek(const Stack *s, int *out);

bool stack_is_empty(const Stack *s);
size_t stack_len(const Stack *s);
// endregion type

#endif /* ALGODS_DS_STACK_H */
