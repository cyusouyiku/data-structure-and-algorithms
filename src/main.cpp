/**
 * 数据结构与算法 - C++ 完整实现
 * 大学数据结构与算法课程
 */
#include <iostream>
#include <vector>
#include "../include/Array.hpp"
#include "../include/LinkedList.hpp"
#include "../include/Stack.hpp"
#include "../include/Queue.hpp"
#include "../include/StringMatch.hpp"
#include "../include/BinaryTree.hpp"
#include "../include/BST.hpp"
#include "../include/AVL.hpp"
#include "../include/Heap.hpp"
#include "../include/HashTable.hpp"
#include "../include/Graph.hpp"
#include "../include/Sorting.hpp"
#include "../include/Searching.hpp"
#include "../include/Algorithms.hpp"

void testArray() {
    std::cout << "\n=== 第2章 顺序表 ===" << std::endl;
    Array<int> arr;
    arr.push_back(1);
    arr.push_back(2);
    arr.push_back(3);
    std::cout << "Array: ";
    for (size_t i = 0; i < arr.size(); ++i)
        std::cout << arr[i] << " ";
    std::cout << std::endl;
}

void testLinkedList() {
    std::cout << "\n=== 第2章 链表 ===" << std::endl;
    LinkedList<int> list;
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);
    std::cout << "LinkedList: ";
    for (size_t i = 0; i < list.size(); ++i)
        std::cout << list.at(i) << " ";
    std::cout << std::endl;
}

void testStack() {
    std::cout << "\n=== 第3章 栈 ===" << std::endl;
    Stack<int> stk;
    stk.push(1);
    stk.push(2);
    stk.push(3);
    std::cout << "Stack top: " << stk.top() << std::endl;
    stk.pop();
    std::cout << "After pop, top: " << stk.top() << std::endl;
}

void testQueue() {
    std::cout << "\n=== 第3章 队列 ===" << std::endl;
    Queue<int> q;
    q.push(1);
    q.push(2);
    q.push(3);
    std::cout << "Queue front: " << q.front() << std::endl;
}

void testKMP() {
    std::cout << "\n=== 第4章 KMP字符串匹配 ===" << std::endl;
    std::string text = "ABABDABACDABABCABAB";
    std::string pattern = "ABABCABAB";
    auto positions = StringMatch::kmp(text, pattern);
    std::cout << "Pattern found at: ";
    for (auto p : positions) std::cout << p << " ";
    std::cout << std::endl;
}

void testBinaryTree() {
    std::cout << "\n=== 第6章 二叉树 ===" << std::endl;
    BinaryTree<int> tree;
    auto* root = new TreeNode<int>(1);
    root->left = new TreeNode<int>(2);
    root->right = new TreeNode<int>(3);
    root->left->left = new TreeNode<int>(4);
    root->left->right = new TreeNode<int>(5);
    tree.setRoot(root);

    std::vector<int> result;
    tree.preorder(result);
    std::cout << "Preorder: ";
    for (int x : result) std::cout << x << " ";
    tree.inorder(result);
    std::cout << "\nInorder: ";
    for (int x : result) std::cout << x << " ";
    tree.levelorder(result);
    std::cout << "\nLevelorder: ";
    for (int x : result) std::cout << x << " ";
    std::cout << std::endl;
}

void testBST() {
    std::cout << "\n=== 第8章 二叉搜索树 ===" << std::endl;
    BST<int> bst;
    bst.insert(5);
    bst.insert(3);
    bst.insert(7);
    bst.insert(1);
    bst.insert(9);
    std::vector<int> result;
    bst.inorder(result);
    std::cout << "BST inorder: ";
    for (int x : result) std::cout << x << " ";
    std::cout << "\nSearch 7: " << (bst.search(7) ? "Found" : "Not found") << std::endl;
}

void testHeap() {
    std::cout << "\n=== 第9章 堆 ===" << std::endl;
    Heap<int, std::less<int>> maxHeap;  // std::less 为大顶堆
    maxHeap.push(3);
    maxHeap.push(1);
    maxHeap.push(4);
    maxHeap.push(2);
    std::cout << "Max heap top: " << maxHeap.top() << std::endl;

    Heap<int, std::greater<int>> minHeap;  // std::greater 为小顶堆
    minHeap.push(3);
    minHeap.push(1);
    minHeap.push(4);
    std::cout << "Min heap top: " << minHeap.top() << std::endl;
}

void testHashTable() {
    std::cout << "\n=== 第8章 哈希表 ===" << std::endl;
    HashTable<std::string, int> ht;
    ht.insert("apple", 1);
    ht.insert("banana", 2);
    ht.insert("cherry", 3);
    std::cout << "apple -> " << *ht.get("apple") << std::endl;
    std::cout << "Contains banana: " << (ht.contains("banana") ? "Yes" : "No") << std::endl;
}

void testGraph() {
    std::cout << "\n=== 第7章 图 ===" << std::endl;
    Graph g(5);
    g.addEdge(0, 1, 2);
    g.addEdge(0, 2, 4);
    g.addEdge(1, 2, 1);
    g.addEdge(1, 3, 7);
    g.addEdge(2, 3, 3);
    g.addEdge(3, 4, 1);

    std::vector<size_t> bfsResult;
    g.bfs(0, bfsResult);
    std::cout << "BFS: ";
    for (auto x : bfsResult) std::cout << x << " ";

    auto dist = g.dijkstra(0);
    std::cout << "\nDijkstra from 0: ";
    for (int d : dist) std::cout << d << " ";
    std::cout << "\nPrim MST weight: " << g.prim() << std::endl;
}

void testSorting() {
    std::cout << "\n=== 第9章 排序 ===" << std::endl;
    std::vector<int> arr = {64, 34, 25, 12, 22, 11, 90};
    std::vector<int> copy = arr;

    Sorting::quickSort(copy);
    std::cout << "QuickSort: ";
    for (int x : copy) std::cout << x << " ";

    copy = arr;
    Sorting::mergeSort(copy);
    std::cout << "\nMergeSort: ";
    for (int x : copy) std::cout << x << " ";
    std::cout << std::endl;
}

void testSearching() {
    std::cout << "\n=== 第8章 查找 ===" << std::endl;
    std::vector<int> arr = {1, 3, 5, 7, 9, 11};
    std::cout << "Binary search 7: " << Searching::binarySearch(arr, 7) << std::endl;
}

void testAlgorithms() {
    std::cout << "\n=== 第10章 算法设计 ===" << std::endl;
    std::cout << "Fibonacci(10): " << Algorithms::fibDP(10) << std::endl;
    std::cout << "LCS(\"ABCDGH\", \"AEDFHR\"): " << Algorithms::LCS("ABCDGH", "AEDFHR") << std::endl;

    std::vector<int> w = {10, 20, 30};
    std::vector<int> v = {60, 100, 120};
    std::cout << "0-1 Knapsack(W=50): " << Algorithms::knapsack01(w, v, 50) << std::endl;

    std::vector<int> nums = {1, 2, 3};
    auto perms = Algorithms::permute(nums);
    std::cout << "Permutations of [1,2,3]: " << perms.size() << " solutions" << std::endl;
}

int main() {
    std::cout << "========== 数据结构与算法 C++ 实现 ==========" << std::endl;
    testArray();
    testLinkedList();
    testStack();
    testQueue();
    testKMP();
    testBinaryTree();
    testBST();
    testHeap();
    testHashTable();
    testGraph();
    testSorting();
    testSearching();
    testAlgorithms();
    std::cout << "\n========== 全部测试完成 ==========" << std::endl;
    return 0;
}
