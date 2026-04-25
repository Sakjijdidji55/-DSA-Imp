//
// Created by HP on 2025/12/18.
//

#ifndef AVLTREE_H
#define AVLTREE_H

#include <cmath>
#include <algorithm>

template <typename KeyType, typename ElemType>
class AVLTree {
private:
    struct AVLNode {
        KeyType key;            // 关键字
        ElemType data;          // 数据域
        AVLNode* lchild;        // 左子树
        AVLNode* rchild;        // 右子树
        int height;
        AVLNode(KeyType k, ElemType val) : key(k), data(val), lchild(nullptr), rchild(nullptr), height(1) {}
    };

    AVLNode* root;              // 根结点指针

    // 平衡化旋转（内部辅助）
    AVLNode* leftRotate(AVLNode* node) {
        if (node== nullptr) return nullptr;

        auto right = node->rchild;
        node->rchild = right->lchild;
        right->lchild = node;

        // 关键补充：先更新原节点高度，再更新新根高度
        updateHeight(node); // node 是原根，结构先变化
        updateHeight(right); // right 是新根，依赖原根的高度

        return right;
    }
    AVLNode* rightRotate(AVLNode* node) {
        if (node== nullptr) return nullptr;
        auto left=node->lchild;
        node->lchild=left->rchild;
        left->rchild=node;

        updateHeight(node);
        updateHeight(left);

        return left;
    }
    AVLNode* leftRightRotate(AVLNode* node) {
        if (node== nullptr) return nullptr;
        node->lchild=leftRotate(node->lchild);
        return rightRotate(node);
    }    // LR型旋转（先左后右）
    AVLNode* rightLeftRotate(AVLNode* node) {
        if (node== nullptr) return nullptr;
        node->rchild= rightRotate(node->rchild);
        return leftRotate(node);
    }    // RL型旋转（先右后左）
    int getHeight(AVLNode* node) const {
        if (node == nullptr){
            return 0;
        }
        return node->height;
    }         // 获取结点子树高度
    void updateHeight(AVLNode* node) {
        if (node== nullptr) return;
        node->height=std::max(getHeight(node->lchild), getHeight(node->rchild))+1;
    }
    int getBalance(AVLNode* node) const {
        if (node== nullptr) return 0;
        return getHeight(node->lchild)- getHeight(node->rchild);
    }        // 计算结点平衡因子

    void balance(AVLNode*& node) {
        int b= getBalance(node);
        if (b>1) {
            if (getBalance(node->lchild)<0) {
                node = leftRightRotate(node);
            } else {
                node = rightRotate(node);
            }
        } else if (b<-1) {
            if (getBalance(node->rchild)>0) {
                node = rightLeftRotate(node);
            } else {
                node = leftRotate(node);
            }
        }
    }

    void insertNode(AVLNode*& node, KeyType key, ElemType data) {
        if (node== nullptr) {
            node = new AVLNode(key, data);
            return;
        }
        if (key < node->key) {
            insertNode(node->lchild, key, data);
        } else if (key > node->key) {
            insertNode(node->rchild, key, data);
        } else {
            node->data = data;
        }

        updateHeight(node);
        balance(node);
    } // 递归插入（维护平衡）
    void removeNode(AVLNode*& node, KeyType key) {
        if (node== nullptr) {
            return;
        }
        if (key < node->key) {
            removeNode(node->lchild, key);
        } else if (key > node->key) {
            removeNode(node->rchild, key);
        } else {
            if (node->lchild== nullptr&&node->rchild== nullptr) {
                delete node;
                node = nullptr;
            } else if (node->lchild== nullptr) {
                auto temp = node;
                node = node->rchild;
                delete temp;
            } else if (node->rchild== nullptr) {
                auto temp = node;
                node = node->lchild;
                delete temp;
            } else {
                auto temp = node->rchild;
                while (temp->lchild!= nullptr) {
                    temp = temp->lchild;
                }
                node->key = temp->key;
                node->data = temp->data;
                removeNode(node->rchild, temp->key);
            }
        }

        updateHeight(node);
        balance(node);
    } // 递归删除（维护平衡）

    AVLNode* search(AVLNode* node, KeyType key) const {
        if (node== nullptr) return nullptr;
        if (key < node->key) {
            return search(node->lchild, key);
        } else if (key > node->key) {
            return search(node->rchild, key);
        } else {
            return node;
        }
    }

    void inorderTraverse(AVLNode* node ,void (*visit)(KeyType, ElemType)) const {
        if (node== nullptr) return;
        inorderTraverse(node->lchild, visit);
        visit(node->key, node->data);
        inorderTraverse(node->rchild, visit);
    }

public:
    // 构造函数
    AVLTree() : root(nullptr) {}
    // 析构函数
    ~AVLTree() { destroy(root); }

    // 核心接口声明
    void destroy(AVLNode* node) {
        if (node== nullptr) return;
        destroy(node->lchild);
        destroy(node->rchild);
        delete node;
    }               // 递归销毁树
    [[nodiscard]] bool isEmpty() const {
        return root== nullptr;
    }                     // 判断树是否为空
    AVLNode* search(KeyType key) const {
        return search(root, key);
    }         // 查找关键字
    void insert(KeyType key, ElemType data) {
        insertNode(root, key,data);
    }     // 插入结点（自动平衡）
    void remove(KeyType key) {
        removeNode(root, key);
    }                    // 删除结点（自动平衡）
    void inorderTraverse(void (*visit)(KeyType, ElemType)) const {
        inorderTraverse(root, visit);
    } // 中序遍历（有序序列）
    [[nodiscard]] bool isAVLTree() const {
        return abs(getBalance(root))<=1;
    }                    // 验证是否为合法AVL树
};

#endif
