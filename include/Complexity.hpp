/**
 * 第1章 绪论 - 算法复杂度分析
 * 大学数据结构与算法
 */
#ifndef COMPLEXITY_HPP
#define COMPLEXITY_HPP

#include <utility>

/**
 * 常见时间复杂度示例：
 * O(1)    - 常数：访问数组元素、哈希查找
 * O(log n)- 对数：二分查找、平衡树操作
 * O(n)    - 线性：顺序查找、遍历
 * O(n log n) - 线性对数：归并排序、快速排序
 * O(n^2)  - 平方：冒泡排序、插入排序
 * O(2^n)  - 指数： naive斐波那契
 */
class Complexity {
public:
    // O(1) 示例
    static int constantTime(int* arr, size_t index) {
        return arr[index];
    }

    // O(n) 示例 - 线性查找
    static int linearTime(int* arr, size_t n, int target) {
        for (size_t i = 0; i < n; ++i)
            if (arr[i] == target) return (int)i;
        return -1;
    }

    // O(log n) 示例 - 二分查找
    static int logTime(int* arr, size_t n, int target) {
        int left = 0, right = (int)n - 1;
        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (arr[mid] == target) return mid;
            if (arr[mid] < target) left = mid + 1;
            else right = mid - 1;
        }
        return -1;
    }

    // O(n^2) 示例 - 冒泡排序
    static void quadraticTime(int* arr, size_t n) {
        for (size_t i = 0; i < n - 1; ++i)
            for (size_t j = 0; j < n - 1 - i; ++j)
                if (arr[j] > arr[j + 1])
                    std::swap(arr[j], arr[j + 1]);
    }
};

#endif
