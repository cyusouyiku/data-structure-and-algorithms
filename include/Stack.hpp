/**
 * 第3章 栈
 * 大学数据结构与算法
 */
#ifndef STACK_HPP
#define STACK_HPP

#include <stdexcept>

template<typename T>
class Stack {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& val) : data(val), next(nullptr) {}
    };
    Node* top_;
    size_t size_;

public:
    Stack() : top_(nullptr), size_(0) {}
    ~Stack() {
        while (top_) {
            Node* temp = top_;
            top_ = top_->next;
            delete temp;
        }
    }

    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }

    void push(const T& value) {
        Node* node = new Node(value);
        node->next = top_;
        top_ = node;
        ++size_;
    }

    void pop() {
        if (empty()) throw std::runtime_error("Stack underflow");
        Node* temp = top_;
        top_ = top_->next;
        delete temp;
        --size_;
    }

    T& top() {
        if (empty()) throw std::runtime_error("Stack is empty");
        return top_->data;
    }

    const T& top() const {
        if (empty()) throw std::runtime_error("Stack is empty");
        return top_->data;
    }
};

#endif
