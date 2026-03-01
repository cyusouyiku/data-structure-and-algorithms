/**
 * 第3章 队列、循环队列
 * 大学数据结构与算法
 */
#ifndef QUEUE_HPP
#define QUEUE_HPP

#include <stdexcept>

// 链式队列
template<typename T>
class Queue {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& val) : data(val), next(nullptr) {}
    };
    Node* front_;
    Node* rear_;
    size_t size_;

public:
    Queue() : front_(nullptr), rear_(nullptr), size_(0) {}
    ~Queue() {
        while (front_) {
            Node* temp = front_;
            front_ = front_->next;
            delete temp;
        }
    }

    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }

    void push(const T& value) {
        Node* node = new Node(value);
        if (empty()) front_ = rear_ = node;
        else { rear_->next = node; rear_ = node; }
        ++size_;
    }

    void pop() {
        if (empty()) throw std::runtime_error("Queue underflow");
        Node* temp = front_;
        front_ = front_->next;
        if (!front_) rear_ = nullptr;
        delete temp;
        --size_;
    }

    T& front() {
        if (empty()) throw std::runtime_error("Queue is empty");
        return front_->data;
    }

    const T& front() const {
        if (empty()) throw std::runtime_error("Queue is empty");
        return front_->data;
    }
};

// 循环队列（基于数组）
template<typename T>
class CircularQueue {
private:
    T* data;
    size_t capacity;
    size_t size_;
    size_t head;
    size_t tail;

public:
    CircularQueue(size_t cap = 16) : capacity(cap), size_(0), head(0), tail(0) {
        data = new T[capacity];
    }
    ~CircularQueue() { delete[] data; }

    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }
    bool full() const { return size_ == capacity; }

    void push(const T& value) {
        if (full()) throw std::runtime_error("Queue is full");
        data[tail] = value;
        tail = (tail + 1) % capacity;
        ++size_;
    }

    void pop() {
        if (empty()) throw std::runtime_error("Queue underflow");
        head = (head + 1) % capacity;
        --size_;
    }

    T& front() {
        if (empty()) throw std::runtime_error("Queue is empty");
        return data[head];
    }

    const T& front() const {
        if (empty()) throw std::runtime_error("Queue is empty");
        return data[head];
    }
};

#endif
