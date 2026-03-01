/**
 * 第8章 查找 - 二叉搜索树(BST)
 * 大学数据结构与算法
 */
#ifndef BST_HPP
#define BST_HPP

#include "BinaryTree.hpp"
#include <vector>

template<typename T>
class BST {
private:
    TreeNode<T>* root;

    TreeNode<T>* insert(TreeNode<T>* node, const T& value) {
        if (!node) return new TreeNode<T>(value);
        if (value < node->data)
            node->left = insert(node->left, value);
        else if (value > node->data)
            node->right = insert(node->right, value);
        return node;
    }

    TreeNode<T>* findMin(TreeNode<T>* node) {
        while (node && node->left) node = node->left;
        return node;
    }

    TreeNode<T>* remove(TreeNode<T>* node, const T& value) {
        if (!node) return nullptr;
        if (value < node->data)
            node->left = remove(node->left, value);
        else if (value > node->data)
            node->right = remove(node->right, value);
        else {
            if (!node->left) {
                TreeNode<T>* temp = node->right;
                delete node;
                return temp;
            }
            if (!node->right) {
                TreeNode<T>* temp = node->left;
                delete node;
                return temp;
            }
            TreeNode<T>* temp = findMin(node->right);
            node->data = temp->data;
            node->right = remove(node->right, temp->data);
        }
        return node;
    }

    void destroy(TreeNode<T>* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BST() : root(nullptr) {}
    ~BST() { destroy(root); }

    void insert(const T& value) { root = insert(root, value); }
    void remove(const T& value) { root = remove(root, value); }

    bool search(const T& value) const {
        TreeNode<T>* cur = root;
        while (cur) {
            if (value == cur->data) return true;
            cur = value < cur->data ? cur->left : cur->right;
        }
        return false;
    }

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
};

#endif
