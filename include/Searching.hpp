/**
 * 第8章 查找 - 顺序查找、二分查找
 * 大学数据结构与算法
 */
#ifndef SEARCHING_HPP
#define SEARCHING_HPP

#include <vector>

class Searching {
public:
    // 顺序查找/线性查找 O(n)
    static int sequentialSearch(const std::vector<int>& arr, int target) {
        for (size_t i = 0; i < arr.size(); ++i) {
            if (arr[i] == target) return (int)i;
        }
        return -1;
    }

    // 二分查找（迭代）O(log n)，要求数组有序
    static int binarySearch(const std::vector<int>& arr, int target) {
        int left = 0, right = (int)arr.size() - 1;
        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (arr[mid] == target) return mid;
            if (arr[mid] < target) left = mid + 1;
            else right = mid - 1;
        }
        return -1;
    }

    // 二分查找（递归）
    static int binarySearchRecursive(const std::vector<int>& arr, int target, int left, int right) {
        if (left > right) return -1;
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) return mid;
        if (arr[mid] < target) return binarySearchRecursive(arr, target, mid + 1, right);
        return binarySearchRecursive(arr, target, left, mid - 1);
    }
};

#endif
