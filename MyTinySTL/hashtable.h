#ifndef MYTINYSTL_HASHTABLE_H
#define MYTINYSTL_HASHTABLE_H

// 这个头文件包含了一个模板类 hashtable
// hashtable : 哈希表，使用开链法处理冲突

#include <initializer_list>

#include "algo.h"
#include "functional.h"

#include "memory.h"
#include "vector.h"
#include "util.h"
#include "exceptdef.h"

namespace mystl
{
// hashtable 的节点定义
template <class T>
struct hashtable_node
{
    hashtable_node* next;   // 指向下一个节点
    T               value;  // 储存实值

    hashtable_node() = default;
    hashtable_node(const T& n):next(nullptr),value(n){}

    hashtable_node(const hashtable_node& node):next(node.next),value(node.value){}
    hashtable_node(hashtable_node&& node):next(node.next),value(mystl::move(node.value))
    {
        node.next = nullptr;
    }
};

// value traits
}
#endif //MYTINYSTL_HASHTABLE_H
