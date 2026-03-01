/**
 * 第4章 串 - KMP字符串匹配算法
 * 大学数据结构与算法
 */
#ifndef STRING_MATCH_HPP
#define STRING_MATCH_HPP

#include <string>
#include <vector>

class StringMatch {
public:
    // KMP模式匹配 - 返回所有匹配位置
    static std::vector<size_t> kmp(const std::string& text, const std::string& pattern) {
        std::vector<size_t> result;
        if (pattern.empty()) return result;

        std::vector<int> next = buildNext(pattern);
        size_t n = text.size(), m = pattern.size();
        size_t i = 0, j = 0;

        while (i < n) {
            if (text[i] == pattern[j]) {
                ++i; ++j;
                if (j == m) {
                    result.push_back(i - m);
                    j = next[j - 1];
                }
            } else {
                if (j > 0) j = next[j - 1];
                else ++i;
            }
        }
        return result;
    }

    // 构造next数组
    static std::vector<int> buildNext(const std::string& pattern) {
        size_t m = pattern.size();
        std::vector<int> next(m, 0);
        int k = 0;

        for (size_t i = 1; i < m; ++i) {
            while (k > 0 && pattern[k] != pattern[i])
                k = next[k - 1];
            if (pattern[k] == pattern[i])
                ++k;
            next[i] = k;
        }
        return next;
    }
};

#endif
