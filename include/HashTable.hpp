/**
 * 第8章 查找 - 哈希表（链地址法解决冲突）
 * 大学数据结构与算法
 */
#ifndef HASH_TABLE_HPP
#define HASH_TABLE_HPP

#include <vector>
#include <list>
#include <utility>
#include <functional>

template<typename K, typename V>
class HashTable {
private:
    std::vector<std::list<std::pair<K, V>>> buckets;
    size_t size_;
    double loadFactor;
    static const size_t DEFAULT_CAPACITY = 16;

    size_t hash(const K& key) const {
        return std::hash<K>{}(key) % buckets.size();
    }

    void rehash() {
        std::vector<std::list<std::pair<K, V>>> oldBuckets = std::move(buckets);
        buckets.resize(oldBuckets.size() * 2);
        size_ = 0;

        for (auto& bucket : oldBuckets) {
            for (auto& p : bucket)
                insert(p.first, p.second);
        }
    }

public:
    HashTable(size_t capacity = DEFAULT_CAPACITY) : size_(0), loadFactor(0.75) {
        buckets.resize(capacity);
    }

    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }

    void insert(const K& key, const V& value) {
        if ((double)size_ / buckets.size() >= loadFactor) rehash();

        size_t idx = hash(key);
        for (auto& p : buckets[idx]) {
            if (p.first == key) {
                p.second = value;
                return;
            }
        }
        buckets[idx].emplace_back(key, value);
        ++size_;
    }

    bool contains(const K& key) const {
        size_t idx = hash(key);
        for (const auto& p : buckets[idx]) {
            if (p.first == key) return true;
        }
        return false;
    }

    V* get(const K& key) {
        size_t idx = hash(key);
        for (auto& p : buckets[idx]) {
            if (p.first == key) return &p.second;
        }
        return nullptr;
    }

    bool erase(const K& key) {
        size_t idx = hash(key);
        for (auto it = buckets[idx].begin(); it != buckets[idx].end(); ++it) {
            if (it->first == key) {
                buckets[idx].erase(it);
                --size_;
                return true;
            }
        }
        return false;
    }
};

#endif
