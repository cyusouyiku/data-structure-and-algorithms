/**
 * 第10章 算法设计 - 递归、分治、贪心、动态规划、回溯
 * 大学数据结构与算法
 */
#ifndef ALGORITHMS_HPP
#define ALGORITHMS_HPP

#include <vector>
#include <algorithm>
#include <limits>
#include <cmath>
#include <cstdint>
#include <string>

class Algorithms {
public:
    // 递归 - 斐波那契
    static long long fibonacci(int n) {
        if (n <= 1) return n;
        return fibonacci(n - 1) + fibonacci(n - 2);
    }

    // 递归 - 阶乘
    static long long factorial(int n) {
        if (n <= 1) return 1;
        return n * factorial(n - 1);
    }

    // 分治 - 最大子数组和 ( Kadane思路也可，这里用分治)
    static int maxSubArray(const std::vector<int>& nums) {
        return maxSubArrayHelper(nums, 0, nums.size() - 1);
    }
    static int maxSubArrayHelper(const std::vector<int>& nums, int left, int right) {
        if (left > right) return INT32_MIN;
        if (left == right) return nums[left];
        int mid = left + (right - left) / 2;
        int leftMax = maxSubArrayHelper(nums, left, mid);
        int rightMax = maxSubArrayHelper(nums, mid + 1, right);

        int leftSum = 0, leftBest = INT32_MIN;
        for (int i = mid; i >= left; --i) {
            leftSum += nums[i];
            leftBest = std::max(leftBest, leftSum);
        }
        int rightSum = 0, rightBest = INT32_MIN;
        for (int i = mid + 1; i <= right; ++i) {
            rightSum += nums[i];
            rightBest = std::max(rightBest, rightSum);
        }
        int crossMax = leftBest + rightBest;
        return std::max({leftMax, rightMax, crossMax});
    }

    // 贪心 - 找零钱（硬币数量最少）
    static int coinChangeGreedy(std::vector<int>& coins, int amount) {
        std::sort(coins.rbegin(), coins.rend());
        int count = 0;
        for (int c : coins) {
            count += amount / c;
            amount %= c;
        }
        return amount == 0 ? count : -1;
    }

    // 贪心 - 活动选择（最多不重叠活动）
    static int activitySelection(std::vector<std::pair<int, int>>& activities) {
        if (activities.empty()) return 0;
        std::sort(activities.begin(), activities.end(), [](const auto& a, const auto& b) {
            return a.second < b.second;
        });
        int count = 1, lastEnd = activities[0].second;
        for (size_t i = 1; i < activities.size(); ++i) {
            if (activities[i].first >= lastEnd) {
                ++count;
                lastEnd = activities[i].second;
            }
        }
        return count;
    }

    // 动态规划 - 斐波那契（记忆化）
    static long long fibDP(int n) {
        if (n <= 1) return n;
        std::vector<long long> dp(n + 1);
        dp[0] = 0; dp[1] = 1;
        for (int i = 2; i <= n; ++i)
            dp[i] = dp[i - 1] + dp[i - 2];
        return dp[n];
    }

    // 动态规划 - 最长公共子序列(LCS)
    static int LCS(const std::string& s1, const std::string& s2) {
        size_t m = s1.size(), n = s2.size();
        std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1, 0));
        for (size_t i = 1; i <= m; ++i) {
            for (size_t j = 1; j <= n; ++j) {
                if (s1[i - 1] == s2[j - 1])
                    dp[i][j] = dp[i - 1][j - 1] + 1;
                else
                    dp[i][j] = std::max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
        return dp[m][n];
    }

    // 动态规划 - 0-1背包
    static int knapsack01(const std::vector<int>& weights, const std::vector<int>& values, int W) {
        size_t n = weights.size();
        std::vector<std::vector<int>> dp(n + 1, std::vector<int>(W + 1, 0));
        for (size_t i = 1; i <= n; ++i) {
            for (int w = 0; w <= W; ++w) {
                if (weights[i - 1] <= w)
                    dp[i][w] = std::max(dp[i - 1][w], dp[i - 1][w - weights[i - 1]] + values[i - 1]);
                else
                    dp[i][w] = dp[i - 1][w];
            }
        }
        return dp[n][W];
    }

    // 回溯 - 全排列
    static std::vector<std::vector<int>> permute(std::vector<int>& nums) {
        std::vector<std::vector<int>> result;
        std::vector<int> path;
        std::vector<bool> used(nums.size(), false);
        permuteHelper(nums, path, used, result);
        return result;
    }
    static void permuteHelper(std::vector<int>& nums, std::vector<int>& path, std::vector<bool>& used, std::vector<std::vector<int>>& result) {
        if (path.size() == nums.size()) {
            result.push_back(path);
            return;
        }
        for (size_t i = 0; i < nums.size(); ++i) {
            if (used[i]) continue;
            used[i] = true;
            path.push_back(nums[i]);
            permuteHelper(nums, path, used, result);
            path.pop_back();
            used[i] = false;
        }
    }

    // 回溯 - N皇后
    static std::vector<std::vector<std::string>> solveNQueens(int n) {
        std::vector<std::vector<std::string>> result;
        std::vector<std::string> board(n, std::string(n, '.'));
        std::vector<bool> col(n), diag1(2 * n - 1), diag2(2 * n - 1);
        nQueensHelper(0, n, board, col, diag1, diag2, result);
        return result;
    }
    static void nQueensHelper(int row, int n, std::vector<std::string>& board,
                              std::vector<bool>& col, std::vector<bool>& diag1, std::vector<bool>& diag2,
                              std::vector<std::vector<std::string>>& result) {
        if (row == n) {
            result.push_back(board);
            return;
        }
        for (int c = 0; c < n; ++c) {
            if (col[c] || diag1[row + c] || diag2[row - c + n - 1]) continue;
            col[c] = diag1[row + c] = diag2[row - c + n - 1] = true;
            board[row][c] = 'Q';
            nQueensHelper(row + 1, n, board, col, diag1, diag2, result);
            board[row][c] = '.';
            col[c] = diag1[row + c] = diag2[row - c + n - 1] = false;
        }
    }
};

#endif
