# 数据结构与算法 - C++ 实现

大学《数据结构与算法》课程完整 C++ 实现。

## 项目结构

```
数据结构与算法/
├── include/              # 头文件
│   ├── Array.hpp         # 第2章 顺序表（动态数组）
│   ├── LinkedList.hpp    # 第2章 单链表、双向链表
│   ├── Stack.hpp         # 第3章 栈
│   ├── Queue.hpp         # 第3章 队列、循环队列
│   ├── StringMatch.hpp   # 第4章 KMP字符串匹配
│   ├── BinaryTree.hpp    # 第6章 二叉树
│   ├── BST.hpp           # 第8章 二叉搜索树
│   ├── AVL.hpp           # 第8章 AVL平衡树
│   ├── Heap.hpp          # 第9章 堆（优先队列）
│   ├── HashTable.hpp     # 第8章 哈希表
│   ├── Graph.hpp         # 第7章 图（DFS/BFS/Dijkstra/Prim）
│   ├── Sorting.hpp       # 第9章 排序算法
│   ├── Searching.hpp     # 第8章 查找算法
│   ├── Algorithms.hpp    # 第10章 递归/分治/贪心/DP/回溯
│   └── Complexity.hpp    # 第1章 复杂度分析
├── src/
│   └── main.cpp          # 主程序及测试
├── CMakeLists.txt
└── README.md
```

## 内容概览

| 章节 | 内容 |
|------|------|
| 第1章 绪论 | 算法复杂度 O(1)、O(n)、O(log n)、O(n²) |
| 第2章 线性表 | 顺序表、单链表、双向链表 |
| 第3章 栈和队列 | 链式栈、链式队列、循环队列 |
| 第4章 串 | KMP 模式匹配 |
| 第6章 树 | 二叉树遍历（前/中/后/层序） |
| 第7章 图 | 邻接表、DFS、BFS、Dijkstra、Prim |
| 第8章 查找 | 顺序查找、二分查找、BST、AVL、哈希表 |
| 第9章 排序 | 冒泡、选择、插入、希尔、归并、快速、堆排序 |
| 第9章 优先队列 | 大顶堆/小顶堆 |
| 第10章 算法设计 | 递归、分治、贪心、动态规划、回溯 |

## 编译与运行

```bash
mkdir build
cd build
cmake ..
make
./main
```

或使用 GCC 直接编译：
```bash
g++ -std=c++17 -o main src/main.cpp -Iinclude
./main
```

## 依赖

- C++17 或更高
- CMake 3.10+（可选）
