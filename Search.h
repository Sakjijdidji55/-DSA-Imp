//
// Created by HP on 2025/12/28.
//

#ifndef 大二期末_SEARCH_H
#define 大二期末_SEARCH_H
#include <iostream>
#include <vector>
#include <string>
#include <utility>
#include <cstddef>   // for size_t
#include <functional>// 适配内置哈希器，兼容基础类型/string
#include <stdexcept> // 异常处理：std::out_of_range

using namespace std;

// 哈希表：开放定址法（线性探测）实现，固定容量BASE
template <typename K, typename V>
class Unordered_Map_Limit {
private:
    static constexpr int BASE = 1000; // 编译期常量，更高效
    vector<pair<K, V>> data;         // 存储键值对的核心数组
    bool* is_occupied;               // 标记下标是否被占用（解决删除后查找失效）

    // 哈希函数：映射key到[0, BASE-1]的整数
    int hash(const K& key) const {
        size_t hash_val = std::hash<K>{}(key);
        return static_cast<int>(hash_val % BASE);
    }

    // 查找函数：返回key对应下标，未找到返回-1
    int find(const K& key) const {
        int idx = hash(key);
        for (int i = 0; i < BASE; ++i) {
            int cur_idx = (idx + i) % BASE;
            if (!is_occupied[cur_idx]) return -1;
            if (data[cur_idx].first == key) return cur_idx;
        }
        return -1; // 哈希表满，未找到
    }

public:
    // 构造函数：初始化数组+占用标记
    Unordered_Map_Limit() : data(BASE), is_occupied(new bool[BASE]{false}) {}

    // 析构函数：释放动态内存，防止泄漏
    ~Unordered_Map_Limit() {
        delete[] is_occupied;
    }

    // 插入/更新键值对：存在则更新，不存在则插入
    void insert(const K& key, const V& value) {
        int idx = find(key);
        if (idx != -1) {
            data[idx].second = value;
            return;
        }
        int hash_idx = hash(key);
        for (int i = 0; i < BASE; ++i) {
            int cur_idx = (hash_idx + i) % BASE;
            if (!is_occupied[cur_idx]) {
                data[cur_idx] = make_pair(key, value);
                is_occupied[cur_idx] = true;
                break;
            }
        }
    }

    // 删除指定key：成功true，失败false
    bool erase(const K& key) {
        int idx = find(key);
        if (idx == -1) return false;
        is_occupied[idx] = false; // 逻辑删除，保留探测链
        return true;
    }

    // 查找key：存在则赋值value并返回true，否则false
    bool get(const K& key, V& value) const {
        int idx = find(key);
        if (idx == -1) return false;
        value = data[idx].second;
        return true;
    }

    // 重载[]运算符：支持map[key]读写，与std库行为一致
    V& operator[](const K& key) {
        int idx = find(key);
        if (idx != -1) return data[idx].second;

        int hash_idx = hash(key);
        for (int i = 0; i < BASE; ++i) {
            int cur_idx = (hash_idx + i) % BASE;
            if (!is_occupied[cur_idx]) {
                data[cur_idx] = make_pair(key, V());
                is_occupied[cur_idx] = true;
                return data[cur_idx].second;
            }
        }
        throw std::out_of_range("Unordered_Map_Limit is full!");
    }

    // 判断哈希表是否为空
    bool empty() const {
        for (int i = 0; i < BASE; ++i) {
            if (is_occupied[i]) return false;
        }
        return true;
    }

    // 获取有效键值对数量
    int size() const {
        int cnt = 0;
        for (int i = 0; i < BASE; ++i) {
            if (is_occupied[i]) cnt++;
        }
        return cnt;
    }
};

// 哈希表：链地址法实现，无容量上限，冲突处理更友好
template <typename K, typename V>
class Unordered_Map {
private:
    static constexpr int BASE = 1000;
    vector<vector<pair<K, V>>> data; // 桶数组：每个桶是一个键值对链表
    const pair<K, V> EMPTY_NODE;     // 空节点标记

    // 哈希函数：映射key到桶下标
    int hash(const K& key) const {
        size_t hash_val = std::hash<K>{}(key);
        return static_cast<int>(hash_val % BASE);
    }

    // 查找key：返回对应桶的下标，未找到返回-1（核心修复）
    int find_index(const K& key) const {
        int idx = hash(key);
        for (const auto& bucket : data[idx]) {
            if (bucket.first == key) return idx;
        }
        return -1;
    }

    // 查找迭代器：返回桶内目标元素的迭代器（核心修复）
    typename vector<pair<K, V>>::iterator find_iter(const K& key) {
        int idx = hash(key);
        for (auto it = data[idx].begin(); it != data[idx].end(); ++it) {
            if (it->first == key) return it;
        }
        return data[idx].end();
    }

    // 更新key对应的value
    void update(const K& key, const V& value) {
        auto it = find_iter(key);
        if (it != data[hash(key)].end()) {
            it->second = value;
        }
    }

public:
    // 构造函数：初始化桶数组+空节点
    Unordered_Map() : data(BASE), EMPTY_NODE(K(), V()) {}

    // 析构函数：vector自动释放内存，无需手动操作
    ~Unordered_Map() = default;

    // 插入/更新键值对
    void insert(const K& key, const V& value) {
        if (find_index(key) != -1) {
            update(key, value);
            return;
        }
        int hash_idx = hash(key);
        data[hash_idx].emplace_back(key, value);
    }

    // 删除指定key
    bool erase(const K& key) {
        int idx = hash(key);
        auto it = find_iter(key);
        if (it == data[idx].end()) return false;
        data[idx].erase(it); // 迭代器直接删除，安全无失效
        return true;
    }

    // 查找key的value，未找到返回默认值
    V get(const K& key) const {
        int idx = hash(key);
        for (const auto& bucket : data[idx]) {
            if (bucket.first == key) return bucket.second;
        }
        return EMPTY_NODE.second;
    }

    // 重载[]运算符：支持map[key]读写（修复引用返回问题）
    V& operator[](const K& key) {
        int idx = hash(key);
        auto it = find_iter(key);
        if (it != data[idx].end()) return it->second;

        data[idx].emplace_back(key, V());
        return data[idx].back().second;
    }

    // 判断哈希表是否为空
    bool empty() const {
        for (int i = 0; i < BASE; ++i) {
            if (!data[i].empty()) return false;
        }
        return true;
    }

    // 获取有效键值对数量
    int size() const {
        int cnt = 0;
        for (int i = 0; i < BASE; ++i) {
            cnt += data[i].size();
        }
        return cnt;
    }
};

// 哈希集合：链地址法实现，存储唯一key，无value
template <typename K>
class Unordered_Set {
private:
    static constexpr int BASE = 1000;
    vector<vector<K>> data; // 桶数组：每个桶是一个key链表
    const K EMPTY_NODE;     // 空节点标记

    // 哈希函数：映射key到桶下标
    int hash(const K& key) const {
        size_t hash_val = std::hash<K>{}(key);
        return static_cast<int>(hash_val % BASE);
    }

    // 查找key：存在返回true，否则false
    bool find(const K& key) const {
        int idx = hash(key);
        for (const auto& val : data[idx]) {
            if (val == key) return true;
        }
        return false;
    }

public:
    // 构造函数：初始化桶数组+空节点
    Unordered_Set() : data(BASE), EMPTY_NODE(K()) {}

    // 析构函数：自动释放内存
    ~Unordered_Set() = default;

    // 插入key：已存在则跳过，保证唯一性
    void insert(const K& key) {
        if (find(key)) return;
        int hash_idx = hash(key);
        data[hash_idx].push_back(key);
    }

    // 删除指定key：成功true，失败false（核心修复）
    bool erase(const K& key) {
        int idx = hash(key);
        for (auto it = data[idx].begin(); it != data[idx].end(); ++it) {
            if (*it == key) {
                data[idx].erase(it);
                return true;
            }
        }
        return false;
    }

    // 判断key是否存在
    bool exist(const K& key) const {
        return find(key);
    }

    // 判断集合是否为空
    bool empty() const {
        for (int i = 0; i < BASE; ++i) {
            if (!data[i].empty()) return false;
        }
        return true;
    }

    // 获取集合中元素数量
    int size() const {
        int cnt = 0;
        for (int i = 0; i < BASE; ++i) {
            cnt += data[i].size();
        }
        return cnt;
    }
};

#endif //大二期末_SEARCH_H