/**
 * 第9章 优先队列 - 堆（大顶堆/小顶堆）
 * 大学数据结构与算法
 */
#ifndef HEAP_HPP
#define HEAP_HPP

#include <vector>
#include <stdexcept>
#include <functional>

template<typename T, typename Compare = std::less<T>>
class Heap {
private:
    std::vector<T> data;
    Compare comp;

    void heapifyUp(size_t i) {
        while (i > 0) {
            size_t parent = (i - 1) / 2;
            if (!comp(data[parent], data[i])) break;
            std::swap(data[parent], data[i]);
            i = parent;
        }
    }

    void heapifyDown(size_t i) {
        size_t n = data.size();
        while (true) {
            size_t largest = i;
            size_t left = 2 * i + 1;
            size_t right = 2 * i + 2;

            if (left < n && comp(data[largest], data[left]))
                largest = left;
            if (right < n && comp(data[largest], data[right]))
                largest = right;
            if (largest == i) break;

            std::swap(data[i], data[largest]);
            i = largest;
        }
    }

public:
    Heap() : comp(Compare()) {}
    explicit Heap(const Compare& c) : comp(c) {}

    size_t size() const { return data.size(); }
    bool empty() const { return data.empty(); }

    void push(const T& value) {
        data.push_back(value);
        heapifyUp(data.size() - 1);
    }

    T top() const {
        if (empty()) throw std::runtime_error("Heap is empty");
        return data[0];
    }

    void pop() {
        if (empty()) throw std::runtime_error("Heap is empty");
        data[0] = data.back();
        data.pop_back();
        if (!empty()) heapifyDown(0);
    }

    const std::vector<T>& getData() const { return data; }
};

#endif
