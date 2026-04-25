//
// Created by HP on 2025/12/27.
//

#ifndef BINARYTREE_H
#define BINARYTREE_H

#include <vector>
#include <unordered_map>
#include <functional>
#include <iostream>
#include <queue>
#include <stack>

using namespace std;

template <typename ElemType>
class BinaryTree {
private:
public:
    struct BTNode {
        ElemType data;          // 数据域
        BTNode* lchild;         // 左孩子指针
        BTNode* rchild;         // 右孩子指针
        // 结点构造函数
        explicit BTNode(ElemType val = 0) : data(val), lchild(nullptr), rchild(nullptr) {}
    };
    BTNode* root;  // 根结点指针
    // 构造函数（初始化空树）
    BinaryTree() : root(nullptr) {}

    // 析构函数（递归释放所有结点）
    ~BinaryTree() { destroy(root); }

    // 核心接口声明
    void destroy(BTNode* node) {
        if (node == nullptr) return;
        destroy(node->lchild);
        destroy(node->rchild);
        delete node;
    }                // 递归销毁树（内部辅助）
    bool isEmpty() const {
        return root == nullptr;
    }                      // 判断树是否为空
    BTNode* getRoot() const {
        return root;
    }                  // 获取根结点指针
    void createByPreorder(vector<ElemType>& preorder, vector<ElemType>& inorder) {
        unordered_map<ElemType, int> mp;
        for (int i = 0; i < inorder.size(); ++i) {
            mp[inorder[i]] = i;
        }

        function<BTNode* (int&, vector<ElemType>&, int, int)> create = [&](int& i, vector<ElemType>& inorder, int l, int r) -> BTNode* {
            if (l > r) return nullptr;
            int mid = mp[preorder[i]];
            auto* node = new BTNode(preorder[i]);
            ++i;
            node->lchild = create(i, inorder, l, mid - 1);
            node->rchild = create(i, inorder, mid + 1, r);
            return node;
        };
        int i = 0;
        root = create(i, inorder, 0, inorder.size() - 1);
    } // 按先序中序序列创建（含空标记）

    void createByBackorder(vector<ElemType>& backorder, vector<ElemType>& inorder) {
        unordered_map<ElemType, int> mp;
        for (int i = 0; i < inorder.size(); ++i) {
            mp[inorder[i]] = i;
        }

        function<BTNode* (int&, vector<ElemType>&, int, int)> create = [&](int& i, vector<ElemType>& inorder, int l, int r) -> BTNode* {
            if (l > r) return nullptr;
            int mid = mp[backorder[i]];
            BTNode* node = new BTNode(backorder[i]);
            --i;
            node->rchild = create(i, inorder, mid + 1, r);
            node->lchild = create(i, inorder, l, mid - 1);
            return node;
        };
        int i = backorder.size() - 1;
        root = create(i, inorder, 0, inorder.size() - 1);
    } // 按后序序中序序列创建（不含空标记）

    void createByFullBinaryTree(const ElemType* arr, int len) {
        function<BTNode* (int)> create = [&](int i) -> BTNode* {
            if (i >= len) return nullptr;
            BTNode* node = new BTNode(arr[i]);
            node->lchild = create(2 * i + 1);
            node->rchild = create(2 * i + 2);
            return node;
        };

        root = create(0);
    } // 按满二叉树编号创建

    // 遍历算法（递归版）
    void preorderTraverse(void (*visit)(ElemType)) const {
        function<void (BTNode*)> preorder = [&](BTNode* node) {
            if (node == nullptr) return;
            visit(node->data);
            preorder(node->lchild);
            preorder(node->rchild);
        };
        preorder(root);
    } // 先序遍历（V-L-R）

    void inorderTraverse(void (*visit)(ElemType)) const {
        function<void (BTNode*)> inorder = [&](BTNode* node) {
            if (node == nullptr) return;
            inorder(node->lchild);
            visit(node->data);
            inorder(node->rchild);
        };
        inorder(root);
    } // 中序遍历（L-V-R）

    void postorderTraverse(void (*visit)(ElemType)) const {
        function<void (BTNode*)> postorder = [&](BTNode* node) {
            if (node == nullptr) return;
            postorder(node->lchild);
            postorder(node->rchild);
            visit(node->data);
        };
        postorder(root);
    } // 后序遍历（L-R-V）

    void levelorderTraverse(void (*visit)(ElemType)) const {
        queue<BTNode*> q;
        q.push(root);
        while (!q.empty()) {
            BTNode* node = q.front();
            q.pop();
            if (node == nullptr) continue;
            visit(node->data);
            q.push(node->lchild);
            q.push(node->rchild);
        }
    } // 层次遍历（自上而下、自左至右）

    // 遍历算法（非递归版）
    void preorderTraverseNonRec(void (*visit)(ElemType)) const {
        stack<BTNode*> s;
        s.push(root);
        while (!s.empty()) {
            BTNode* node = s.top();
            s.pop();
            if (node == nullptr) continue;
            visit(node->data);
            s.push(node->rchild);
            s.push(node->lchild);
        }
    }

    void inorderTraverseNonRec(void (*visit)(ElemType)) const {
        stack<BTNode*> s;
        BTNode* node = root;
        while (node != nullptr || !s.empty()) {
            if (node != nullptr) {
                s.push(node);
                node = node->lchild;
            } else {
                node = s.top();
                s.pop();
                visit(node->data);
                node = node->rchild;
            }
        }
    }

    void postorderTraverseNonRec(void (*visit)(ElemType)) const {
        stack<BTNode*> s;
        BTNode* node = root;
        BTNode* lastVisited = nullptr;
        while (node != nullptr || !s.empty()) {
            if (node != nullptr) {
                s.push(node);
                node = node->lchild;
            } else {
                node = s.top();
                if (node->rchild == nullptr || node->rchild == lastVisited) {
                    visit(node->data);
                    lastVisited = node;
                    s.pop();
                    node = nullptr;
                } else {
                    node = node->rchild;
                }
            }
        }
    }

    // 常用操作
    int getHeight() const {
        function<int (BTNode*)> getHeight = [&](BTNode* node) {
            if (node == nullptr) return 0;
            return max(getHeight(node->lchild), getHeight(node->rchild)) + 1;
        };
        return getHeight(root);
    } // 获取树的高度（深度）
    int getLeafCount() const {
        function<int (BTNode*)> getLeafCount = [&](BTNode* node) {
            if (node == nullptr) return 0;
            if (node->lchild == nullptr && node->rchild == nullptr) return 1;
            return getLeafCount(node->lchild) + getLeafCount(node->rchild);
        };
        return getLeafCount(root);
    } // 统计叶子结点个数
    BTNode* findNode(ElemType val) const {
        function<BTNode* (BTNode*)> findNode = [&](BTNode* node) -> BTNode* {
            if (node == nullptr) return nullptr;
            if (node->data == val) return node;
            BTNode* left = findNode(node->lchild);
            if (left != nullptr) return left;
            return findNode(node->rchild);
        };
        return findNode(root);
    } // 查找值为val的结点
    void setRoot(BTNode *pNode) {
        root = pNode;
    }
};


template <typename ElemType>
class TreeForest {
private:
public:
    typedef typename BinaryTree<ElemType>::BTNode BTNode;
    struct CSNode {
        ElemType data;          // 数据域
        vector<CSNode*> children;     // 孩子指针
        explicit CSNode(ElemType val = 0) : data(val) {}
    };

    BTNode* treeToBinaryTree(CSNode* treeRoot) {
        function<BTNode* (CSNode*)> treeToBinaryTree = [&](CSNode* tree) -> BTNode *{
            if (tree == nullptr) return nullptr;
            auto * binary = new BTNode(tree->data);
            if (tree->children.empty()) return binary;
            binary->lchild = treeToBinaryTree(tree->children[0]);
            BTNode* cur = binary->lchild;
            for (int i=1; i<tree->children.size(); i++) {
                cur->rchild = treeToBinaryTree(tree->children[i]);
                cur = cur->rchild;
            }
            return binary;
        };
        return treeToBinaryTree(treeRoot);
    } // 树转换为二叉树
    CSNode* binaryTreeToTree(BTNode* binaryRoot) {
        function<CSNode* (BTNode*)> binaryTreeToTree = [&](BTNode* binary) -> CSNode*  {
            if (binary == nullptr) return nullptr;
            CSNode* tree = new CSNode(binary->data);
            if (binary->lchild == nullptr) return tree;
            tree->children.push_back(binaryTreeToTree(binary->lchild));
            BTNode* cur = binary->lchild;
            while (cur->rchild != nullptr) {
                tree->children.push_back(binaryTreeToTree(cur->rchild));
                cur = cur->rchild;
            }
            return tree;
        };

        return binaryTreeToTree(binaryRoot);
    } // 二叉树还原为树
    BTNode* forestToBinaryTree(vector<CSNode*>& forest) {
        if (forest.empty()) return nullptr;
        BTNode* binaryRoot = treeToBinaryTree(forest[0]);
        BTNode* cur = binaryRoot;
        for (int i=1; i<forest.size(); i++) {
            cur->rchild = treeToBinaryTree(forest[i]);
            cur= cur->rchild;
        }
        return binaryRoot;
    } // 森林转换为二叉树
    vector<CSNode*> binaryTreeToForest(BTNode* binaryRoot) {
        vector<CSNode*> forestRoots;
        if (binaryRoot == nullptr) return forestRoots;
        BTNode * cur = binaryRoot;
        while (cur != nullptr) {
            BTNode * tmp = cur->rchild;
            cur->rchild = nullptr;
            forestRoots.push_back(binaryTreeToTree(cur));
            cur = tmp;
        }
        return forestRoots;
    } // 二叉树还原为森林

    // 树的遍历（孩子兄弟表示法）
    void treePreorderTraverse(CSNode* root, void (*visit)(ElemType)) const {
        visit(root->data);
        for (CSNode* child : root->children) {
            treePreorderTraverse(child, visit);
        }
    } // 树的先序遍历
    void treePostorderTraverse(CSNode* root, void (*visit)(ElemType)) const {
        for (CSNode* child : root->children) {
            treePostorderTraverse(child, visit);
        }
        visit(root->data);
    } // 树的后序遍历
    void forestPreorderTraverse(vector<CSNode*>& forest, void (*visit)(ElemType)) const {
        for (auto &tree : forest)
            treePreorderTraverse(tree, visit);
    } // 森林先序遍历
};
#endif //BINARYTREE_H
