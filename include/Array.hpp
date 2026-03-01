/**
 * 第2章 线性表 - 顺序表（动态数组）
 * 大学数据结构与算法
 */
#ifndef ARRAY_HPP
#define ARRAY_HPP

#include <stdexcept>
#include <algorithm>

template<typename T>
class Array {
private:
    T* data;
    size_t capacity;
    size_t size_;

    void resize(size_t newCapacity) {
        T* newData = new T[newCapacity];
        for (size_t i = 0; i < size_; ++i)
            newData[i] = data[i];
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    Array(size_t cap = 16) : capacity(cap), size_(0) {
        data = new T[capacity];
    }

    ~Array() { delete[] data; }

    Array(const Array& other) : capacity(other.capacity), size_(other.size_) {
        data = new T[capacity];
        for (size_t i = 0; i < size_; ++i)
            data[i] = other.data[i];
    }

    Array& operator=(const Array& other) {
        if (this != &other) {
            delete[] data;
            capacity = other.capacity;
            size_ = other.size_;
            data = new T[capacity];
            for (size_t i = 0; i < size_; ++i)
                data[i] = other.data[i];
        }
        return *this;
    }

    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }

    T& operator[](size_t index) {
        if (index >= size_) throw std::out_of_range("Index out of range");
        return data[index];
    }

    const T& operator[](size_t index) const {
        if (index >= size_) throw std::out_of_range("Index out of range");
        return data[index];
    }

    void push_back(const T& value) {
        if (size_ >= capacity) resize(capacity * 2);
        data[size_++] = value;
    }

    void insert(size_t index, const T& value) {
        if (index > size_) throw std::out_of_range("Index out of range");
        if (size_ >= capacity) resize(capacity * 2);
        for (size_t i = size_; i > index; --i)
            data[i] = data[i - 1];
        data[index] = value;
        ++size_;
    }

    void erase(size_t index) {
        if (index >= size_) throw std::out_of_range("Index out of range");
        for (size_t i = index; i < size_ - 1; ++i)
            data[i] = data[i + 1];
        --size_;
    }

    void clear() { size_ = 0; }
};

#endif
