#ifndef MYTINYSTL_ALGO_RB_TREE_H
#define MYTINYSTL_ALGO_RB_TREE_H

#include "util.h"

namespace mystl
{

// rb tree 节点颜色
typedef bool rb_tree_color_type;

static constexpr rb_tree_color_type rb_tree_red = false;
static constexpr rb_tree_color_type rb_tree_black = true;

    // tree algorithm
template <class NodePtr>
NodePtr rb_tree_min(NodePtr x) noexcept
{
    while (x->left != nullptr)
        x = x->left;

    return x;
}

template <class NodePtr>
NodePtr rb_tree_max(NodePtr x) noexcept
{
    while (x->right != nullptr)
        x = x->right;
    return x;
}

template <class NodePtr>
bool rb_tree_is_lchild( NodePtr node) noexcept
{
    return node == node->parent->left;
}

template <class NodePtr>
bool rb_tree_is_red(NodePtr node) noexcept
{
    return node->color == rb_tree_red;
}

template <class NodePtr>
void rb_tree_set_black(NodePtr& node) noexcept
{
    node->color = rb_tree_black;
}

template <class NodePtr>
void rb_tree_set_red(NodePtr& node) noexcept
{
    node->color = rb_tree_red;
}

template<class NodePtr>
NodePtr rb_tree_next(NodePtr node) noexcept
{
    if(node->right != nullptr)
        return rb_tree_min(node->right);
    while (!rb_tree_is_lchild(node))
        node = node->parent;
    return node->parent;
}

/*---------------------------------------*\
|       p                         p       |
|      / \                       / \      |
|     x   d    rotate left      y   d     |
|    / \       ===========>    / \        |
|   a   y                     x   c       |
|      / \                   / \          |
|     b   c                 a   b         |
\*---------------------------------------*/
// 左旋，参数一为左旋点，参数二为根节点
template <class NodePtr>
void rb_tree_rotate_left(NodePtr x,NodePtr& root) noexcept
{
    auto y = x->right;      // y 为 x 的右子节点
    x->right = y->left;
    if(y->left != nullptr)
        y->left->parent = x;
    y->parent = x->parent;

    if(x == root)
    {
        // 如果 x 为根节点， 让 y 顶替 x 成为根节点
        root = y;
    }
    else if(rb_tree_is_lchild(x))
    {
        // 如果 x 是左子节点
        x->parent->left = y;
    }
    else
    {
        // 如果 x 是右子节点
        x->parent->right =y;
    }
    // 调整 x 与 y 的关系
    y->left = x;
    x->parent = y;
}
/*----------------------------------------*\
|     p                         p          |
|    / \                       / \         |
|   d   x      rotate right   d   y        |
|      / \     ===========>      / \       |
|     y   a                     b   x      |
|    / \                           / \     |
|   b   c                         c   a    |
\*----------------------------------------*/
// 右旋，参数一为右旋点，参数二为根节点
template <class NodePtr>
void rb_tree_rotate_right(NodePtr x,NodePtr& root) noexcept
{
    auto y = x->left;
    x->left = y->right;
    if(y->right)
        y->right->parent = x;
    y->parent = x->parent;

    if(x==root)
    {
        // 如果 x 为根节点，让 y 顶替 x 成为 根节点
        root = y;
    }
    else if(rb_tree_is_lchild(x))
    {
        // 如果 x 是 右子节点
        x->parent->left = y;
    }
    else
    {
        // 如果 x 是左子节点
        x->parent->right = y;
    }

    // 调整 x 与 y 的关系
    y->right = x;
    x->parent = y;
}

// 插入节点后使 rb tree 重新平衡，参数一为新增节点，参数二为根节点
//
// case 1: 新增节点位于根节点，令新增节点为黑
// case 2: 新增节点的父节点为黑，没有破坏平衡，直接返回
// case 3: 父节点和叔叔节点都为红，令父节点和叔叔节点为黑，祖父节点为红，
//         然后令祖父节点为当前节点，继续处理
// case 4: 父节点为红，叔叔节点为 NIL 或黑色，父节点为左（右）孩子，当前节点为右（左）孩子，
//         让父节点成为当前节点，再以当前节点为支点左（右）旋
// case 5: 父节点为红，叔叔节点为 NIL 或黑色，父节点为左（右）孩子，当前节点为左（右）孩子，
//         让父节点变为黑色，祖父节点变为红色，以祖父节点为支点右（左）旋
//
// 参考博客: http://blog.csdn.net/v_JULY_v/article/details/6105630
//          http://blog.csdn.net/v_JULY_v/article/details/6109153
template <class NodePtr>
void rb_tree_insert_rebalance(NodePtr x,NodePtr& root) noexcept
{
    rb_tree_set_red(x);     // 新增节点为红色
    while(x!=root && rb_tree_is_red(x->parent))
    {
        if(rb_tree_is_lchild(x->parent))
        {
            // 如果父节点是左子节点
            auto uncle = x->parent->parent->right;
            if(uncle != nullptr && rb_tree_is_red(uncle))
            {
                // case 3: 父节点 和叔叔节点都为红
                rb_tree_set_black(x->parent);
                rb_tree_set_black(uncle);
                x = x->parent->parent;
                rb_tree_set_red(x);
            }
            else
            {
                // 无叔叔节点或叔叔节点为黑
                if(!rb_tree_is_lchild(x))
                {
                    // case4 当前节点 x 为右子节点
                    x = x->parent;
                    rb_tree_rotate_left(x,root);
                }
                // 都转成case 5: 当前节点为左子节点
                rb_tree_set_black(x->parent);
                rb_tree_set_red(x->parent->parent);
                rb_tree_rotate_right(x->parent->parent,root);
                break;
            }
        }
        else
        {
            // 如果父节点是右子节点，对称处理
            auto uncle = x->parent->parent->left;
            if(uncle != nullptr && rb_tree_is_red(uncle))
            {
                // case3： 父节点 和 叔叔节点都为红
                rb_tree_set_black(x->parent);
                rb_tree_set_black(uncle);
                x = x->parent->parent;
                rb_tree_set_red(x);
                // 此时祖父节点为红，可能会破坏红黑树的性质，令当前节点为祖父节点，继续处理
            }
            else
            {
                // 无叔叔节点或叔叔节点为黑
                if(rb_tree_is_lchild(x))
                {
                    // case4: 当前节点 x 为左子节点
                    x = x->parent;
                    rb_tree_rotate_right(x,root);
                }
                // 反转成 case 5: 当前节点为左子节点
                rb_tree_set_black(x->parent);
                rb_tree_set_red(x->parent->parent);
                rb_tree_rotate_left(x->parent->parent,root);
                break;
            }
        }
    }
    rb_tree_set_black(root);        // 根节点永远为黑色
}
// 删除节点后使 rb tree 重新平衡，参数一为要删除的节点，参数二为根节点，参数三为最小节点，参数四为最大节点
//
// 参考博客: http://blog.csdn.net/v_JULY_v/article/details/6105630
//          http://blog.csdn.net/v_JULY_v/article/details/6109153
template <class NodePtr>
NodePtr rb_tree_erase_reblance(NodePtr z,NodePtr& root,NodePtr& leftmost,NodePtr& rightmost)
{
    // y 是可能的替换节点，指向最终要删除的节点
    auto y = (z->left == nullptr || z->right == nullptr) ? z: rb_tree_next(z);
    // x 是 y 的一个独子节点 或 NIL节点
    auto x = y->left != nullptr ? y->left:y->right;

    // xp 为 x 的父节点
    NodePtr xp = nullptr;

    // y != x 说明 z 有两个非空子节点，此时 y 指向 z 右子树的最左节点，x 指向 y的子节点
    // 用 y 顶替 z 的位置，用 x 顶替 y 的位置，最后用 y 指向 x;
    if( y != z)
    {
        z->left->parent = y;
        y->left = z->left;

        // 如果 y 不是 z 的右子节点, 那么 z 的右子节点 一定有左孩子
        if(y!=z->right)
        {
            // x 替换 y 的位置
            xp = y->parent;
            if(x != nullptr)
                x->parent = y ->parent;
            y->parent->left = x;
            y->right = z->right;
            z->right->parent = y;
        }
        else
        {
            xp = y;
        }

        // 连接 y 与 z 的父节点
        if(root == z)
            root = y;
        else if(rb_tree_is_lchild(z))
            z->parent->left = y;
        else
            z->parent->right = y;
        y->parent = z->parent;
        mystl::swap(y->color,z->color);
        y=z;
    }
    // y == z 说明 至多只有一个孩子
    else
    {
        xp = y->parent;
        if(x)
            x->parent = y->parent;

        // 连接 x 与 z 的父节点
        if(root == z)
            root = x;
        else if(rb_tree_is_lchild(z))
            z->parent->left = x;
        else
            z->parent->right = x;

        // 此时 z 有可能是最左节点或最右节点，更新数据
        if(leftmost == z)
            leftmost = x == nullptr ? xp: rb_tree_min(x);
        if(rightmost == z)
            rightmost = x == nullptr? xp: rb_tree_max(x);

    }

    // 此时，y 指向要删除的节点，x 为替代节点，从 x 节点开始调整。
    // 如果删除的节点为红色，树的性质没有被破坏，否则按照以下情况调整（x 为左子节点为例）：
    // case 1: 兄弟节点为红色，令父节点为红，兄弟节点为黑，进行左（右）旋，继续处理
    // case 2: 兄弟节点为黑色，且两个子节点都为黑色或 NIL，令兄弟节点为红，父节点成为当前节点，继续处理
    // case 3: 兄弟节点为黑色，左子节点为红色或 NIL，右子节点为黑色或 NIL，
    //         令兄弟节点为红，兄弟节点的左子节点为黑，以兄弟节点为支点右（左）旋，继续处理
    // case 4: 兄弟节点为黑色，右子节点为红色，令兄弟节点为父节点的颜色，父节点为黑色，兄弟节点的右子节点
    //         为黑色，以父节点为支点左（右）旋，树的性质调整完成，算法结束

    if(!rb_tree_is_red(y))
    {
        // x 为黑色时，调整，否则直接将 x 变为黑色即可
        while(x!=root && (x == nullptr || !rb_tree_is_red(x)))
        {
            if(x== xp->left)
            {
                // 如果 x 为左子节点
                auto brother = xp->right;
                if(rb_tree_is_red(brother))
                {
                    // case 1
                    rb_tree_set_black(brother);
                    rb_tree_set_red(xp);
                    rb_tree_rotate_left(xp,root);
                    brother = xp->right;
                }
                // case 1 转为了 case 2,3,4 中的一种
                if((brother->left == nullptr || !rb_tree_is_red(brother->left)) &&
                        (brother->right == nullptr || !rb_tree_is_red(brother->right)))
                {
                    // case 2
                    rb_tree_set_red(brother);
                    x = xp;
                    xp = xp->parent;
                }
                else
                {
                    if(brother->right == nullptr || !rb_tree_is_red(brother->right))
                    {
                        // case3
                        if(brother->left != nullptr)
                            rb_tree_set_black(brother->left);
                        rb_tree_set_red(brother);
                        rb_tree_rotate_right(brother,root);
                        brother = xp ->right;
                    }

                    // 转为 case 4
                    brother->color = xp->color;
                    rb_tree_set_black(xp);
                    if(brother->right != nullptr)
                        rb_tree_set_black(brother->right);
                    rb_tree_rotate_left(xp,root);
                    break;
                }
            }
            else
            {
                // x 为右子节点，对称处理
                auto brother = xp->left;
                if(rb_tree_is_red(brother))
                {
                    // case 1
                    rb_tree_set_black(brother);
                    rb_tree_set_red(xp);
                    rb_tree_rotate_right(xp,root);
                    brother = xp->left;
                }

                if((brother->left == nullptr || !rb_tree_is_red(brother->left))&&
                        (brother->right == nullptr || !rb_tree_is_red(brother->right)))
                {
                    // case 2
                    rb_tree_set_red(brother);
                    x = xp;
                    xp = xp->parent;
                }
                else
                {
                    if(brother->left == nullptr || !rb_tree_is_red(brother->left))
                    {
                        // case3
                        if(brother->right != nullptr)
                            rb_tree_set_black(brother->right);
                        rb_tree_set_red(brother);
                        rb_tree_rotate_left(brother,root);
                        brother = xp->left;
                    }

                    // 转为 case 4
                    brother->color = xp->color;
                    rb_tree_set_black(xp);
                    if(brother->left != nullptr)
                        rb_tree_set_black(brother->left);
                    rb_tree_rotate_right(xp,root);
                    break;
                }
            }
        }
        if(x!= nullptr)
            rb_tree_set_black(x);
    }
    return y;
}

}


#endif //MYTINYSTL_ALGO_RB_TREE_H
