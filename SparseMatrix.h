//
// Created by HP on 2025/12/27.
//

#ifndef 大二期末_SPARSEMATRIX_H
#define 大二期末_SPARSEMATRIX_H
#include <vector>
#include <algorithm>
#include <iostream>
using namespace std;

#define MAX_TRIPLE 1000

template <typename ElemType>
class SparseMatrix {
private:
    // 三元组结构体（存储非零元素：行、列、值）
    struct Triple {
        int i;          // 行号（从1开始）
        int j;          // 列号（从1开始）
        ElemType e;     // 非零元素值

        // 重载比较运算符，方便排序（按行优先，行相同按列）
        bool operator<(const Triple& other) const {
            return (i < other.i) || (i == other.i && j < other.j);
        }
    };

    Triple data[MAX_TRIPLE];  // 存储非零元素的三元组数组
    int mu;                   // 矩阵行数
    int nu;                   // 矩阵列数
    int tu;                   // 非零元素个数

    // 私有：对三元组数组按行优先排序（提取为函数，避免重复代码）
    void sortTriples() {
        if (tu <= 0) return;  // 空矩阵无需排序
        // 数组排序：data[0] 到 data[tu-1]
        std::sort(data, data + tu, [](const Triple& a, const Triple& b) {
            return a < b;  // 复用重载的<运算符
        });
    }

public:
    // 构造函数（初始化空稀疏矩阵）
    SparseMatrix() : mu(0), nu(0), tu(0) {}

    // 初始化矩阵规模（m行n列）
    void initMatrix(int m, int n) {
        if (m <= 0 || n <= 0) {
            std::cerr << "矩阵行列数必须为正！" << std::endl;
            return;
        }
        mu = m;
        nu = n;
        tu = 0;  // 重置非零元素个数
    }

    // 插入/更新非零元素（i,j位置，行/列从1开始）
    void insertElem(int i, int j, ElemType e) {
        // 1. 边界检查
        if (i < 1 || i > mu || j < 1 || j > nu) {
            std::cerr << "行/列越界！i=" << i << ", j=" << j << " (max: " << mu << "," << nu << ")" << std::endl;
            return;
        }

        // 2. 查找元素位置
        int k = find(i, j);

        // 3. 存在则更新，不存在则插入（需检查是否超出最大容量）
        if (k != -1) {
            data[k].e = e;
        } else {
            if (tu >= MAX_TRIPLE) {
                std::cerr << "非零元素个数超出最大容量！" << std::endl;
                return;
            }
            data[tu].i = i;
            data[tu].j = j;
            data[tu].e = e;
            tu++;  // 非零数+1
            sortTriples();  // 插入后保持有序（保证二分查找有效）
        }
    }

    // 普通转置（时间复杂度O(tu*log(tu))，主要耗时在排序）
    void transpose(SparseMatrix& res) {
        // 初始化结果矩阵的规模
        res.initMatrix(nu, mu);  // 原列数→行数，原行数→列数
        res.tu = tu;             // 非零元素个数不变

        // 复制并交换行列
        for (int i = 0; i < tu; ++i) {
            res.data[i].i = data[i].j;
            res.data[i].j = data[i].i;
            res.data[i].e = data[i].e;
        }

        // 转置后重新排序（保证行优先）
        res.sortTriples();
    }

    // 快速转置（时间复杂度O(nu + tu)，无排序，效率更高）
    void fastTranspose(SparseMatrix& res) {
        if (tu == 0 || mu == 0 || nu == 0) {
            res.initMatrix(nu, mu);
            res.tu = 0;
            return;
        }

        // 初始化结果矩阵
        res.initMatrix(nu, mu);
        res.tu = tu;

        // 1. 统计原矩阵每一列的非零元素个数
        std::vector<int> num(nu + 1, 0);  // num[col] = 原矩阵col列的非零数
        for (int i = 0; i < tu; ++i) {
            int col = data[i].j;
            num[col]++;
        }

        // 2. 计算原矩阵每一列第一个非零元素在结果矩阵中的起始位置
        std::vector<int> cpot(nu + 1, 0);  // cpot[col] = 原col列第一个元素在res中的位置
        for (int j = 1; j <= nu; ++j) {
            cpot[j] = cpot[j - 1] + num[j - 1];
        }

        // 3. 填充结果矩阵（无需排序，直接按位置填充）
        for (int i = 0; i < tu; ++i) {
            int col = data[i].j;          // 原矩阵的列 → 结果矩阵的行
            int pos = cpot[col];          // 该元素在res中的位置
            res.data[pos].i = data[i].j;  // 行列交换
            res.data[pos].j = data[i].i;
            res.data[pos].e = data[i].e;
            cpot[col]++;                  // 下一个同列元素的位置+1
        }
    }

    // 获取(i,j)位置的元素值（行/列从1开始）
    ElemType getElem(int i, int j) const {
        // 边界检查
        if (i < 1 || i > mu || j < 1 || j > nu) {
            std::cerr << "行/列越界！" << std::endl;
            return ElemType();  // 返回类型默认构造值
        }

        // 查找并返回
        int k = find(i, j);
        return (k == -1) ? ElemType() : data[k].e;
    }

    // 打印矩阵（直观展示，按行列展开）
    void printMatrix() const {
        std::cout << "稀疏矩阵(" << mu << "行×" << nu << "列，非零元素数：" << tu << "):" << std::endl;
        for (int i = 1; i <= mu; ++i) {
            for (int j = 1; j <= nu; ++j) {
                ElemType val = getElem(i, j);
                std::cout << val << "\t";
            }
            std::cout << std::endl;
        }
    }

    // 打印三元组数组（调试用）
    void printTriples() const {
        std::cout << "三元组列表（行, 列, 值）：" << std::endl;
        for (int i = 0; i < tu; ++i) {
            std::cout << "(" << data[i].i << ", " << data[i].j << ", " << data[i].e << ")" << std::endl;
        }
    }

private:
    // 二分查找(i,j)位置的元素在三元组数组中的索引（返回-1表示未找到）
    int find(int i, int j) const {
        int low = 0, high = tu - 1;
        while (low <= high) {
            int mid = (low + high) / 2;
            if (data[mid].i == i && data[mid].j == j) {
                return mid;  // 找到
            } else if (data[mid].i < i || (data[mid].i == i && data[mid].j < j)) {
                low = mid + 1;  // 目标在右半区
            } else {
                high = mid - 1; // 目标在左半区
            }
        }
        return -1;  // 未找到
    }
};

#endif //大二期末_SPARSEMATRIX_H
