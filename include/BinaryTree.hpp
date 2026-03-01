/**
 * 第6章 树和二叉树
 * 大学数据结构与算法
 */
#ifndef BINARY_TREE_HPP
#define BINARY_TREE_HPP

#include <vector>
#include <queue>
#include <functional>

template<typename T>
struct TreeNode {
    T data;
    TreeNode<T>* left;
    TreeNode<T>* right;
    TreeNode(const T& val) : data(val), left(nullptr), right(nullptr) {}
};

template<typename T>
class BinaryTree {
private:
    TreeNode<T>* root;
    size_t count;

    void destroy(TreeNode<T>* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

    TreeNode<T>* copy(TreeNode<T>* node) {
        if (!node) return nullptr;
        TreeNode<T>* newNode = new TreeNode<T>(node->data);
        newNode->left = copy(node->left);
        newNode->right = copy(node->right);
        return newNode;
    }

public:
    BinaryTree() : root(nullptr), count(0) {}
    ~BinaryTree() { destroy(root); }

    BinaryTree(const BinaryTree& other) : root(copy(other.root)), count(other.count) {}
    BinaryTree& operator=(const BinaryTree& other) {
        if (this != &other) {
            destroy(root);
            root = copy(other.root);
            count = other.count;
        }
        return *this;
    }

    void setRoot(TreeNode<T>* node) { root = node; }
    TreeNode<T>* getRoot() { return root; }
    bool empty() const { return root == nullptr; }

    // 前序遍历
    void preorder(std::vector<T>& result) const {
        result.clear();
        std::function<void(TreeNode<T>*)> dfs = [&](TreeNode<T>* node) {
            if (!node) return;
            result.push_back(node->data);
            dfs(node->left);
            dfs(node->right);
        };
        dfs(root);
    }

    // 中序遍历
    void inorder(std::vector<T>& result) const {
        result.clear();
        std::function<void(TreeNode<T>*)> dfs = [&](TreeNode<T>* node) {
            if (!node) return;
            dfs(node->left);
            result.push_back(node->data);
            dfs(node->right);
        };
        dfs(root);
    }

    // 后序遍历
    void postorder(std::vector<T>& result) const {
        result.clear();
        std::function<void(TreeNode<T>*)> dfs = [&](TreeNode<T>* node) {
            if (!node) return;
            dfs(node->left);
            dfs(node->right);
            result.push_back(node->data);
        };
        dfs(root);
    }

    // 层序遍历
    void levelorder(std::vector<T>& result) const {
        result.clear();
        if (!root) return;
        std::queue<TreeNode<T>*> q;
        q.push(root);
        while (!q.empty()) {
            TreeNode<T>* node = q.front();
            q.pop();
            result.push_back(node->data);
            if (node->left) q.push(node->left);
            if (node->right) q.push(node->right);
        }
    }

    // 获取树的高度
    size_t height(TreeNode<T>* node) const {
        if (!node) return 0;
        return 1 + std::max(height(node->left), height(node->right));
    }
};

#endif
