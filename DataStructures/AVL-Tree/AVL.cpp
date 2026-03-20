#include <iostream>
#include <algorithm>
#include <stdexcept>
using namespace std;

/**
 * AVL树是一种自平衡二叉搜索树，每个节点的左右子树高度差不超过1。
 * 该实现支持插入、删除、查找等基本操作，同时支持顺序统计查询（如第k小元素）。
 */
template <typename T>
class AVLTree
{
private:
    /**
     * 树的节点结构
     * key: 存储的键值
     * height: 当前节点的高度（用于平衡计算）
     * size: 以该节点为根的子树的节点总数（用于顺序统计）
     * left, right: 左右子节点指针
     */
    struct Node
    {
        T key;
        int height;
        int size;
        Node *left;
        Node *right;

        Node(T k) : key(k), height(0), size(1), left(nullptr), right(nullptr) {}
    };

    Node *root; // 根节点指针

    // 获取节点高度，空节点高度为-1
    int getHeight(Node *node)
    {
        return node ? node->height : -1;
    }

    // 更新节点的高度和子树大小
    void update(Node *node)
    {
        node->height = max(getHeight(node->left), getHeight(node->right)) + 1;
        node->size = 1 + (node->left ? node->left->size : 0) + (node->right ? node->right->size : 0);
    }

    // 左旋操作，返回旋转后的新根节点
    Node *rotateLeft(Node *x)
    {
        Node *y = x->right;
        x->right = y->left;
        y->left = x;
        update(x); // 先更新子节点
        update(y); // 再更新新根节点
        return y;
    }

    // 右旋操作，返回旋转后的新根节点
    Node *rotateRight(Node *y)
    {
        Node *x = y->left;
        y->left = x->right;
        x->right = y;
        update(y); // 先更新子节点
        update(x); // 再更新新根节点
        return x;
    }

    // 计算节点的平衡因子（左子树高度 - 右子树高度）
    int balanceFactor(Node *node)
    {
        return getHeight(node->left) - getHeight(node->right);
    }

    // 平衡指定节点，处理四种不平衡情况
    Node *balance(Node *node)
    {
        if (balanceFactor(node) == 2)
        {                                        // 左子树过高
            if (balanceFactor(node->left) == -1) // 左右情况
                node->left = rotateLeft(node->left);
            return rotateRight(node); // 统一右旋
        }
        else if (balanceFactor(node) == -2)
        {                                        // 右子树过高
            if (balanceFactor(node->right) == 1) // 右左情况
                node->right = rotateRight(node->right);
            return rotateLeft(node); // 统一左旋
        }
        return node; // 已经平衡
    }

    // 插入操作（递归实现）
    Node *insert(Node *node, T key)
    {
        if (!node)
            return new Node(key); // 找到插入位置

        if (key < node->key)
            node->left = insert(node->left, key);
        else
            node->right = insert(node->right, key);

        update(node);         // 更新节点信息
        return balance(node); // 保持树的平衡
    }

    // 删除操作（递归实现）
    Node *erase(Node *node, T key)
    {
        if (!node)
            return nullptr; // 键不存在

        if (key < node->key)
            node->left = erase(node->left, key);
        else if (key > node->key)
            node->right = erase(node->right, key);
        else
        { // 找到要删除的节点
            if (!node->left || !node->right)
            { // 叶子节点或只有一个子节点
                Node *temp = node->left ? node->left : node->right;
                delete node;
                return temp;
            }
            // 有两个子节点的情况：用右子树的最小节点替代
            Node *successor = node->right;
            while (successor->left)
                successor = successor->left;
            node->key = successor->key;
            node->right = erase(node->right, successor->key); // 删除替代节点
        }

        update(node);         // 更新节点信息
        return balance(node); // 保持树的平衡
    }

    // 查找最小节点
    Node *findMin(Node *node) const
    {
        while (node && node->left)
            node = node->left;
        return node;
    }

    // 查找最大节点
    Node *findMax(Node *node) const
    {
        while (node && node->right)
            node = node->right;
        return node;
    }

    // 顺序统计：查找第k小的节点（k范围为1到node->size）
    Node *select(Node *node, int k) const
    {
        int leftSize = node->left ? node->left->size : 0;
        if (k <= leftSize)
            return select(node->left, k); // 在左子树
        if (k == leftSize + 1)
            return node;                              // 当前节点即为第k小
        return select(node->right, k - leftSize - 1); // 在右子树
    }

    // 查找指定键值的节点
    Node *find(Node *node, T key) const
    {
        if (!node)
            return nullptr;
        if (key < node->key)
            return find(node->left, key);
        else if (key > node->key)
            return find(node->right, key);
        else
            return node; // 找到节点
    }

public:
    AVLTree() : root(nullptr) {} // 构造函数

    // 插入键值
    void insert(T key) { root = insert(root, key); }

    // 删除键值
    void erase(T key) { root = erase(root, key); }

    // 判断键值是否存在
    bool contains(T key) const { return find(root, key) != nullptr; }

    // 返回最小值
    T findMin() const
    {
        if (!root)
            throw underflow_error("Tree is empty");
        return findMin(root)->key;
    }

    // 返回最大值
    T findMax() const
    {
        if (!root)
            throw underflow_error("Tree is empty");
        return findMax(root)->key;
    }

    // 返回第k小的键值
    T select(int k) const
    {
        int totalSize = size();
        if (k <= 0 || k > totalSize)
            throw out_of_range("Invalid rank");
        return select(root, k)->key;
    }

    // 返回树的高度
    int height() const { return getHeight(root); }

    // 返回树的节点总数
    int size() const { return root ? root->size : 0; }

    // 中序遍历（空实现，需用户自定义访问函数）
    void inOrder(void (*visit)(T)) const
    {
        // 中序遍历实现
    }
};

// 测试主函数
int main()
{
    try
    {
        AVLTree<int> tree;

        // 测试插入和select功能
        tree.insert(5);
        tree.insert(3);
        tree.insert(7);
        tree.insert(2);
        tree.insert(4);
        tree.insert(6);
        tree.insert(8);

        cout << "树的高度: " << tree.height() << endl;
        cout << "树的大小: " << tree.size() << endl;

        // 测试select (从小到大排序后的第k个元素)
        for (int k = 1; k <= tree.size(); k++)
        {
            cout << "第" << k << "小的元素: " << tree.select(k) << endl;
        }

        // 测试查找功能
        cout << "是否包含元素5: " << (tree.contains(5) ? "是" : "否") << endl;
        cout << "是否包含元素10: " << (tree.contains(10) ? "是" : "否") << endl;

        // 测试删除功能
        tree.erase(3);
        cout << "删除元素3后，是否包含元素3: " << (tree.contains(3) ? "是" : "否") << endl;
        cout << "删除元素3后，树的大小: " << tree.size() << endl;

        // 测试极值查询
        cout << "最小值: " << tree.findMin() << endl;
        cout << "最大值: " << tree.findMax() << endl;

        // 测试异常处理
        cout << "尝试查询不存在的第10小的元素: ";
        try
        {
            tree.select(10);
        }
        catch (const out_of_range &e)
        {
            cout << "捕获异常: " << e.what() << endl;
        }

        cout << "测试完成！！！！！" << endl;
    }
    catch (const exception &e)
    {
        cerr << "错误: " << e.what() << endl;
        return 1;
    }

    return 0;
}