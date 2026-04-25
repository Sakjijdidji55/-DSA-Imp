//
// Created by HP on 2025/12/28.
//

#ifndef 大二期末_BINARYSEARCHTREE_H
#define 大二期末_BINARYSEARCHTREE_H
template <typename KeyType, typename ElemType>
class BinarySearchTree {
private:
    struct BSTNode {
        KeyType key;            // 关键字（查找依据）
        ElemType data;          // 数据域
        BSTNode* lchild;        // 左子树（关键字小于当前）
        BSTNode* rchild;        // 右子树（关键字大于当前）
        BSTNode(KeyType k, ElemType val) : key(k), data(val), lchild(nullptr), rchild(nullptr) {}
    };

    BSTNode* root;              // 根结点指针

    BSTNode* search(BSTNode* node,KeyType key) const {
        if (node == nullptr || node->key == key) return node;
        if (key < node->key) return search(node->lchild, key);
        else return search(node->rchild, key);
    }

    void insert(BSTNode*& node, KeyType k, ElemType e) const {
        if (node == nullptr) return;
        if (k < node->key) {
            if (node->lchild == nullptr) node->lchild = new BSTNode(k, e);
            else insert(node->lchild, k, e);
        } else if (k > node->key) {
            if (node->rchild == nullptr) node->rchild = new BSTNode(k, e);
            else insert(node->rchild, k, e);
        } else {
            node->data = e;
        }
    }

    void remove(BSTNode*& node, KeyType key) {
        if (node == nullptr) return;
        if (key < node->key) remove(node->lchild, key);
        else if (key > node->key) remove(node->rchild, key);
        else {
            if (node->lchild == nullptr) {
                BSTNode *temp = node;
                node = node->rchild;
                delete temp;
            } else if (node->rchild == nullptr) {
                BSTNode *temp = node;
                node = node->lchild;
                delete temp;
            } else {
                BSTNode *temp = node->rchild;
                while (temp->lchild != nullptr) temp = temp->lchild;
                node->key = temp->key;
                node->data = temp->data;
                remove(node->rchild, temp->key);
            }
        }
    }

    void inorderTraverse(BSTNode* node, void (*visit)(KeyType, ElemType)) const {
        if (node == nullptr) return;
        inorderTraverse(node->lchild, visit);
        visit(node->key, node->data);
        inorderTraverse(node->rchild, visit);
    }

public:
    // 构造函数
    BinarySearchTree() : root(nullptr) {}
    // 析构函数
    ~BinarySearchTree() { destroy(root); }

    // 核心接口声明
    void destroy(BSTNode* node) {
        if (node == nullptr) return;
        destroy(node->lchild);
        destroy(node->rchild);
        delete node;
    }                // 递归销毁树
    bool isEmpty() const {
        return root == nullptr;
    }                      // 判断树是否为空
    BSTNode* search(KeyType key) const {
        return search(root, key);
    }        // 查找关键字为key的结点（递归）
    BSTNode* searchNonRec(KeyType key) const {
        BSTNode* node = root;
        while (node != nullptr && node->key != key) {
            if (key < node->key) node = node->lchild;
            else node = node->rchild;
        }
        return node;
    }  // 查找关键字为key的结点（非递归）
    void insert(KeyType key, ElemType data) {
        if (root == nullptr) {
            root = new BSTNode(key, data);
            return;
        }
        insert(root, key, data);
    }    // 插入结点（保持BST性质）
    void remove(KeyType key) {
        remove(root, key);
    }                  // 删除结点（保持BST性质）
    void inorderTraverse(void (*visit)(KeyType, ElemType)) const {
        inorderTraverse(root, visit);
    } // 中序遍历（得到有序序列）
};

#endif //大二期末_BINARYSEARCHTREE_H
