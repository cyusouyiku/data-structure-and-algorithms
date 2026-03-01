/**
 * 第2章 线性表 - 单链表、双向链表
 * 大学数据结构与算法
 */
#ifndef LINKEDLIST_HPP
#define LINKEDLIST_HPP

#include <stdexcept>

// 单链表节点
template<typename T>
struct ListNode {
    T data;
    ListNode<T>* next;
    ListNode(const T& val) : data(val), next(nullptr) {}
};

// 双向链表节点
template<typename T>
struct DoublyListNode {
    T data;
    DoublyListNode<T>* prev;
    DoublyListNode<T>* next;
    DoublyListNode(const T& val) : data(val), prev(nullptr), next(nullptr) {}
};

// 单链表
template<typename T>
class LinkedList {
private:
    ListNode<T>* head;
    size_t size_;

public:
    LinkedList() : head(nullptr), size_(0) {}
    ~LinkedList() {
        while (head) {
            ListNode<T>* temp = head;
            head = head->next;
            delete temp;
        }
    }

    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }

    void push_front(const T& value) {
        ListNode<T>* node = new ListNode<T>(value);
        node->next = head;
        head = node;
        ++size_;
    }

    void push_back(const T& value) {
        ListNode<T>* node = new ListNode<T>(value);
        if (!head) { head = node; ++size_; return; }
        ListNode<T>* cur = head;
        while (cur->next) cur = cur->next;
        cur->next = node;
        ++size_;
    }

    void insert(size_t index, const T& value) {
        if (index > size_) throw std::out_of_range("Index out of range");
        if (index == 0) { push_front(value); return; }
        ListNode<T>* cur = head;
        for (size_t i = 0; i < index - 1; ++i) cur = cur->next;
        ListNode<T>* node = new ListNode<T>(value);
        node->next = cur->next;
        cur->next = node;
        ++size_;
    }

    void erase(size_t index) {
        if (index >= size_) throw std::out_of_range("Index out of range");
        if (index == 0) {
            ListNode<T>* temp = head;
            head = head->next;
            delete temp;
        } else {
            ListNode<T>* cur = head;
            for (size_t i = 0; i < index - 1; ++i) cur = cur->next;
            ListNode<T>* temp = cur->next;
            cur->next = temp->next;
            delete temp;
        }
        --size_;
    }

    T& at(size_t index) {
        if (index >= size_) throw std::out_of_range("Index out of range");
        ListNode<T>* cur = head;
        for (size_t i = 0; i < index; ++i) cur = cur->next;
        return cur->data;
    }

    ListNode<T>* getHead() { return head; }
};

// 双向链表
template<typename T>
class DoublyLinkedList {
private:
    DoublyListNode<T>* head;
    DoublyListNode<T>* tail;
    size_t size_;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), size_(0) {}
    ~DoublyLinkedList() {
        while (head) {
            DoublyListNode<T>* temp = head;
            head = head->next;
            delete temp;
        }
    }

    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }

    void push_front(const T& value) {
        DoublyListNode<T>* node = new DoublyListNode<T>(value);
        node->next = head;
        if (head) head->prev = node;
        else tail = node;
        head = node;
        ++size_;
    }

    void push_back(const T& value) {
        DoublyListNode<T>* node = new DoublyListNode<T>(value);
        node->prev = tail;
        if (tail) tail->next = node;
        else head = node;
        tail = node;
        ++size_;
    }

    void pop_front() {
        if (!head) return;
        DoublyListNode<T>* temp = head;
        head = head->next;
        if (head) head->prev = nullptr;
        else tail = nullptr;
        delete temp;
        --size_;
    }

    void pop_back() {
        if (!tail) return;
        DoublyListNode<T>* temp = tail;
        tail = tail->prev;
        if (tail) tail->next = nullptr;
        else head = nullptr;
        delete temp;
        --size_;
    }

    DoublyListNode<T>* getHead() { return head; }
    DoublyListNode<T>* getTail() { return tail; }
};

#endif
