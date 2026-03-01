/**
 * 第9章 排序 - 各种排序算法
 * 大学数据结构与算法
 */
#ifndef SORTING_HPP
#define SORTING_HPP

#include <vector>
#include <algorithm>

class Sorting {
public:
    // 冒泡排序 O(n^2)
    static void bubbleSort(std::vector<int>& arr) {
        size_t n = arr.size();
        for (size_t i = 0; i < n - 1; ++i) {
            bool swapped = false;
            for (size_t j = 0; j < n - 1 - i; ++j) {
                if (arr[j] > arr[j + 1]) {
                    std::swap(arr[j], arr[j + 1]);
                    swapped = true;
                }
            }
            if (!swapped) break;
        }
    }

    // 选择排序 O(n^2)
    static void selectionSort(std::vector<int>& arr) {
        size_t n = arr.size();
        for (size_t i = 0; i < n - 1; ++i) {
            size_t minIdx = i;
            for (size_t j = i + 1; j < n; ++j) {
                if (arr[j] < arr[minIdx]) minIdx = j;
            }
            std::swap(arr[i], arr[minIdx]);
        }
    }

    // 插入排序 O(n^2)
    static void insertionSort(std::vector<int>& arr) {
        size_t n = arr.size();
        for (size_t i = 1; i < n; ++i) {
            int key = arr[i];
            int j = (int)i - 1;
            while (j >= 0 && arr[j] > key) {
                arr[j + 1] = arr[j];
                --j;
            }
            arr[j + 1] = key;
        }
    }

    // 希尔排序 O(n^1.3)
    static void shellSort(std::vector<int>& arr) {
        size_t n = arr.size();
        for (size_t gap = n / 2; gap > 0; gap /= 2) {
            for (size_t i = gap; i < n; ++i) {
                int key = arr[i];
                int j = (int)i;
                while (j >= (int)gap && arr[j - gap] > key) {
                    arr[j] = arr[j - gap];
                    j -= gap;
                }
                arr[j] = key;
            }
        }
    }

    // 归并排序 O(n log n)
    static void mergeSort(std::vector<int>& arr) {
        mergeSortHelper(arr, 0, arr.size() - 1);
    }
    static void mergeSortHelper(std::vector<int>& arr, size_t left, size_t right) {
        if (left >= right) return;
        size_t mid = left + (right - left) / 2;
        mergeSortHelper(arr, left, mid);
        mergeSortHelper(arr, mid + 1, right);

        std::vector<int> temp(right - left + 1);
        size_t i = left, j = mid + 1, k = 0;
        while (i <= mid && j <= right) {
            if (arr[i] <= arr[j]) temp[k++] = arr[i++];
            else temp[k++] = arr[j++];
        }
        while (i <= mid) temp[k++] = arr[i++];
        while (j <= right) temp[k++] = arr[j++];
        for (size_t p = 0; p < temp.size(); ++p)
            arr[left + p] = temp[p];
    }

    // 快速排序 O(n log n)
    static void quickSort(std::vector<int>& arr) {
        quickSortHelper(arr, 0, arr.size() - 1);
    }
    static void quickSortHelper(std::vector<int>& arr, size_t low, size_t high) {
        if (low >= high) return;
        size_t pivotIdx = partition(arr, low, high);
        if (pivotIdx > 0) quickSortHelper(arr, low, pivotIdx - 1);
        quickSortHelper(arr, pivotIdx + 1, high);
    }
    static size_t partition(std::vector<int>& arr, size_t low, size_t high) {
        int pivot = arr[high];
        size_t i = low;
        for (size_t j = low; j < high; ++j) {
            if (arr[j] <= pivot) {
                std::swap(arr[i], arr[j]);
                ++i;
            }
        }
        std::swap(arr[i], arr[high]);
        return i;
    }

    // 堆排序 O(n log n)
    static void heapSort(std::vector<int>& arr) {
        size_t n = arr.size();
        for (int i = (int)n / 2 - 1; i >= 0; --i)
            heapify(arr, n, i);
        for (int i = (int)n - 1; i > 0; --i) {
            std::swap(arr[0], arr[i]);
            heapify(arr, i, 0);
        }
    }
    static void heapify(std::vector<int>& arr, size_t n, size_t i) {
        size_t largest = i;
        size_t left = 2 * i + 1;
        size_t right = 2 * i + 2;
        if (left < n && arr[left] > arr[largest]) largest = left;
        if (right < n && arr[right] > arr[largest]) largest = right;
        if (largest != i) {
            std::swap(arr[i], arr[largest]);
            heapify(arr, n, largest);
        }
    }
};

#endif
