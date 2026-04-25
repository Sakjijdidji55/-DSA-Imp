//
// Created by HP on 2025/12/28.
//

#ifndef 大二期末_HUFFMAN_H
#define 大二期末_HUFFMAN_H
#include <functional>
#include <vector>
#include <string>
#include <iostream>
#include <queue>
using namespace std;

class HuffmanTree {
private:
    struct HuffmanNode {
        int weight;        // 权值（字符频度等）
        bool isLeaf;         // 是否为叶子结点
        char ch;              // 字符（仅叶子结点有效）
        HuffmanNode* lchild;             // 左孩子
        HuffmanNode* rchild;             // 右孩子
        // 构造函数
        HuffmanNode(int w = 0) : weight(w),isLeaf(false), ch('\0') ,lchild(nullptr), rchild(nullptr) {}
    };

    HuffmanNode* ht;           // 哈夫曼树结点数组

public:
    // 构造函数（按权值数组创建哈夫曼树）
    HuffmanTree() {
    }
    // 析构函数
    ~HuffmanTree() { destroyHuffman(ht); }

    // 核心接口声明
    int getWPL() const {
        int wpl=0;
        function<void(HuffmanNode*)> dfs = [&](HuffmanNode* node) {
            if (node== nullptr) return;
            wpl += node->weight;
            dfs(node->lchild);
            dfs(node->rchild);
        };
        dfs(ht);
        return wpl;
    }                   // 计算带权路径长度（WPL）
    void generateHuffmanCode(string& code) {
        vector<int> cnt(256, 0);
        for (auto c : code) {
            cnt[c]++;
        }
        for (int i = 0; i < 256; i++) {
            if (cnt[i] > 0) {
                cout << (char) i << ": " << cnt[i] << endl;
            }
        }

        priority_queue<HuffmanNode*, vector<HuffmanNode*>, function<bool(HuffmanNode*, HuffmanNode*)>> pq(
                [](HuffmanNode* a, HuffmanNode* b) { return a->weight < b->weight; });

        for (int i=0;i<256;i++) {
            if (cnt[i] > 0) {
                HuffmanNode* node = new HuffmanNode(cnt[i]);
                node->ch = (char) i;
                node->isLeaf = true;
                pq.push(node);
            }
        }

        while (pq.size() > 1) {
            HuffmanNode* left = pq.top();
            pq.pop();
            HuffmanNode* right = pq.top();
            pq.pop();
            HuffmanNode* parent = new HuffmanNode(left->weight + right->weight);
            parent->lchild = left;
            parent->rchild = right;
            pq.push(parent);
        }

        ht = pq.top();
    }   // 生成哈夫曼编码（每个字符对应编码串）

    string getHuffmanCode(char ch) const {
        string code;
        function<void(HuffmanNode*, string)> dfs = [&](HuffmanNode* node, const string& path) {
//            cout<<node<<endl;
            if (node == nullptr) return;
            if (node->isLeaf ) {
//                cout<<node->ch<<' '<<path<<endl;
                if (node->ch == ch) {
                    code = path;
                }
                return;
            }
            dfs(node->lchild, path + "0");
            if (!code.empty()) return;
            dfs(node->rchild, path + "1");
        };
        dfs(ht, "");
        return code;
    }   // 获取指定字符的哈夫曼编码

    void destroyHuffman(HuffmanNode* node) {
        if (node== nullptr) return;
        destroyHuffman(node->lchild);
        destroyHuffman(node->rchild);
        delete node;
    } // 销毁哈夫曼编码数组
};

#endif //大二期末_HUFFMAN_H
