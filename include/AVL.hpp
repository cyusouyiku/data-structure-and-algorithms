/**
 * 第8章 查找 - AVL平衡二叉搜索树
 * 大学数据结构与算法
 */
#ifndef AVL_HPP
#define AVL_HPP

#include "BinaryTree.hpp"
#include <algorithm>

template<typename T>
struct AVLNode {
    T data;
    AVLNode<T>* left;
    AVLNode<T>* right;
    int height;
    AVLNode(const T& val) : data(val), left(nullptr), right(nullptr), height(1) {}
};

template<typename T>
class AVL {
private:
    AVLNode<T>* root;

    int getHeight(AVLNode<T>* node) const {
        return node ? node->height : 0;
    }

    int getBalance(AVLNode<T>* node) const {
        return node ? getHeight(node->left) - getHeight(node->right) : 0;
    }

    AVLNode<T>* rotateRight(AVLNode<T>* y) {
        AVLNode<T>* x = y->left;
        AVLNode<T>* T2 = x->right;
        x->right = y;
        y->left = T2;
        y->height = 1 + std::max(getHeight(y->left), getHeight(y->right));
        x->height = 1 + std::max(getHeight(x->left), getHeight(x->right));
        return x;
    }

    AVLNode<T>* rotateLeft(AVLNode<T>* x) {
        AVLNode<T>* y = x->right;
        AVLNode<T>* T2 = y->left;
        y->left = x;
        x->right = T2;
        x->height = 1 + std::max(getHeight(x->left), getHeight(x->right));
        y->height = 1 + std::max(getHeight(y->left), getHeight(y->right));
        return y;
    }

    AVLNode<T>* insert(AVLNode<T>* node, const T& value) {
        if (!node) return new AVLNode<T>(value);
        if (value < node->data)
            node->left = insert(node->left, value);
        else if (value > node->data)
            node->right = insert(node->right, value);
        else return node;

        node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
        int balance = getBalance(node);

        if (balance > 1 && value < node->left->data)
            return rotateRight(node);
        if (balance < -1 && value > node->right->data)
            return rotateLeft(node);
        if (balance > 1 && value > node->left->data) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        if (balance < -1 && value < node->right->data) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
        return node;
    }

    void destroy(AVLNode<T>* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    AVL() : root(nullptr) {}
    ~AVL() { destroy(root); }

    void insert(const T& value) { root = insert(root, value); }

    bool search(const T& value) const {
        AVLNode<T>* cur = root;
        while (cur) {
            if (value == cur->data) return true;
            cur = value < cur->data ? cur->left : cur->right;
        }
        return false;
    }
};

#endif
