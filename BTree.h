//
// Created by HP on 2025/12/27.
//

#ifndef 大二期末_BTREE_H
#define 大二期末_BTREE_H
#include <iostream>
#include <cmath>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;


// B-树类（m阶）
class BTree {
private:
    struct BTreeNode {
        vector<int> keys;          // 关键字数组（有序）
        vector<BTreeNode*> children;   // 子树指针数组（个数=keyNum+1）
        int keyNum;                    // 关键字个数
        bool isLeaf;            // 是否为叶子结点
        // 构造函数（m阶：关键字最大个数=m-1，子树最大个数=m）
        explicit BTreeNode(int m, bool leaf = false) : keys(m), children(m+1),keyNum(0) ,isLeaf(leaf) {
            for (int i = 0; i < m; i++) children[i] = nullptr;
        } // 多分配一个防止越界
    };

    BTreeNode* root;            // 根结点指针
    int order;                  // B-树的阶（m）
    int minKeyNum;              // 非根结点的最小关键字个数（m/2）

    // 内部辅助操作
    void splitChild(BTreeNode* parent, int idx) const {
        BTreeNode* child = parent->children[idx];
        int mid = (order + 1) / 2;
        int key= child->keys[mid-1];
        for (int i = parent->keyNum; i > idx; i--) {
            parent->keys[i] = parent->keys[i-1];
            parent->children[i+1] = parent->children[i];
        }
        parent->keys[idx] = key;
        BTreeNode* newChild1 = new BTreeNode(order, child->isLeaf);
        BTreeNode* newChild2 = new BTreeNode(order, child->isLeaf);
        for (int i = 0; i < mid - 1; i++) {
            newChild1->keys[i] = child->keys[i];
            if (!child->isLeaf) newChild1->children[i] = child->children[i];
            newChild1->keyNum++;
        }
        if (!child->isLeaf) newChild1->children[mid - 1] = child->children[mid - 1];

        for (int i = mid; i < order; i++) {
            newChild2->keys[i-mid] = child->keys[i];
            if (!child->isLeaf) newChild2->children[i-mid] = child->children[i];
            newChild2->keyNum++;
        }

        if (!child->isLeaf) newChild2->children[order-mid] = child->children[order];

        parent->children[idx] = newChild1;
        parent->children[idx+1] = newChild2;
        parent->keyNum++;
        delete child;
    } // 分裂子结点,在子节点的关键字数目为m时

    void insert(BTreeNode* node, int key) {
        int i=node->keyNum-1;
        if (node->isLeaf) {
            while (i >= 0 && key < node->keys[i]) {
                i--;
            }
            if (i!=-1&&key==node->keys[i]) return;
            for (int j = node->keyNum; j > i+1; j--) {
                node->keys[j] = node->keys[j-1];
            }
            node->keys[i+1] = key;
            node->keyNum++;
        } else {
            while (i >= 0 && key < node->keys[i]) {
                i--;
            }
            if (i!=-1&&key==node->keys[i]) return;
            insert(node->children[i+1], key);
            if (node->children[i+1]->keyNum == order) {
                splitChild(node, i+1);
            }
        }
    } // 向结点插入关键字
    bool removeKey(BTreeNode* node, int key) {
        int i = node->keyNum - 1;
        if (node->isLeaf) {
            while (i >= 0 && key < node->keys[i]) {
                i--;
            }
            if (i == -1 || key != node->keys[i]) return false;
            node->keyNum--;
            for (int j=i;j<node->keyNum;j++){
                node->keys[j]=node->keys[j+1];
            }
            return true;
        } else {
            while (i >= 0 && key < node->keys[i]) {
                i--;
            }

            if (i==-1) {
                bool res = removeKey(node->children[0], key);
                if (!res) return false;
                if (node->children[0]->keyNum < minKeyNum) {
                    if (node->children[1]->keyNum > minKeyNum) {
                        borrowFromRight(node, 0);
                    } else {
                        mergeChild(node, 0);
                    }
                }
                return true;
            }

            if (key == node->keys[i]) {
                int pre = getPredecessor(node, i);
                node->keys[i] = pre;
                bool res = removeKey(node->children[i], pre);

                if (!res) return false;
                if (node->children[i]->keyNum < minKeyNum) {
                    if (i > 0 && node->children[i-1]->keyNum > minKeyNum) {
                        borrowFromLeft(node, i);
                    } else if (node->children[i+1]->keyNum > minKeyNum) {
                        borrowFromRight(node, i);
                    } else {
                        mergeChild(node, i);
                    }
                }

                return true;
            } else {
                bool res = removeKey(node->children[i+1], key);
                if (!res) return false;
                if (node->children[i+1]->keyNum < minKeyNum) {
                    if (node->children[i]->keyNum > minKeyNum) {
                        borrowFromLeft(node, i+1);
                    } else if (i < node->keyNum-1 && node->children[i+2]->keyNum > minKeyNum) {
                        borrowFromRight(node, i+1);
                    } else {
                        mergeChild(node, i);
                    }
                }

                return true;
            }
        }
    }
    // 从结点中删除关键字
    int getPredecessor(BTreeNode* node, int idx) {
        BTreeNode* cur = node->children[idx];
        while (!cur->isLeaf) cur = cur->children[cur->keyNum];
        return cur->keys[cur->keyNum-1];
    } // 获取前驱关键字

    // 合并子结点
    void mergeChild(BTreeNode* parent, int idx) {
        BTreeNode* child1 = parent->children[idx];
        BTreeNode* child2 = parent->children[idx+1];
        BTreeNode* child = new BTreeNode(order, child1->isLeaf);

        for (int i = 0; i < child1->keyNum; i++) {
            child->keys[child->keyNum++] = child1->keys[i];
            if (!child1->isLeaf) child->children[child->keyNum-1] = child1->children[i];
        }
        if (!child1->isLeaf) child->children[child->keyNum] = child1->children[child1->keyNum];
        child->keys[child->keyNum++] = parent->keys[idx];
        if (!child1->isLeaf) child->children[child->keyNum] = child2->children[0];
        for (int i = 0; i < child2->keyNum; i++) {
            child->keys[child->keyNum++] = child2->keys[i];
            if (!child2->isLeaf) child->children[child->keyNum] = child2->children[i+1];
        }
        parent->keyNum--;
        for (int i=idx;i<parent->keyNum;i++){
            parent->keys[i]=parent->keys[i+1];
            parent->children[i+1]=parent->children[i+2];
        }
        parent->children[idx]=child;
        delete child1;
        delete child2;
    }

    void borrowFromLeft(BTreeNode* parent, int idx) {
        if (idx == 0) return;
        BTreeNode* leftBrother = parent->children[idx-1];
        if (leftBrother->keyNum <= minKeyNum) {
            return;
        }
        BTreeNode* curChild = parent->children[idx];
        for (int i = curChild->keyNum; i > 0; i--) {
            curChild->keys[i] = curChild->keys[i-1];
            if (!curChild->isLeaf) curChild->children[i+1] = curChild->children[i];
        }
        if (!curChild->isLeaf) curChild->children[1] = curChild->children[0];
        curChild->keys[0] = parent->keys[idx-1];
        parent->keys[idx-1] = leftBrother->keys[leftBrother->keyNum-1];
        curChild->keyNum++;
        if (!curChild->isLeaf) curChild->children[0] = leftBrother->children[leftBrother->keyNum];
        leftBrother->keyNum--;
    } // 向左兄弟借关键字
    int getSuccessor(BTreeNode* node, int idx) {
        BTreeNode* cur = node->children[idx+1];
        while (!cur->isLeaf) cur = cur->children[0];
        return cur->keys[0];
    } // 获取后继关键字

    void borrowFromRight(BTreeNode* parent, int idx) {
        if (idx == parent->keyNum) return;
        BTreeNode* rightBrother = parent->children[idx+1];
        if (rightBrother->keyNum <= minKeyNum) {
            return;
        }
        BTreeNode* curChild = parent->children[idx];
        curChild->keys[curChild->keyNum++] = parent->keys[idx];
        parent->keys[idx] = rightBrother->keys[0];
        if (!curChild->isLeaf) {
            curChild->children[curChild->keyNum] = rightBrother->children[0];
        }

        rightBrother->keyNum--;

        for (int i=0;i<rightBrother->keyNum;i++){
            rightBrother->keys[i] = rightBrother->keys[i+1];
            if (!rightBrother->isLeaf) rightBrother->children[i] = rightBrother->children[i+1];
        }
        if (!rightBrother->isLeaf) rightBrother->children[rightBrother->keyNum] = rightBrother->children[rightBrother->keyNum+1];
    }
    // 向右兄弟借关键字


    bool isKeyExist(BTreeNode* node, int key) const {
        return false;
    } // 查找关键字
public:
    // 构造函数（指定阶数m）
    BTree(int m) : order(m),minKeyNum((m+1)/2-1) , root(new BTreeNode(m, true)) {}
    // 析构函数
    ~BTree() { destroy(root); }

    // 核心接口声明
    void destroy(BTreeNode* node) {
        if (node == nullptr) return;
        for (int i = 0; i <= node->keyNum; ++i) {
            destroy(node->children[i]);
        }
        delete node;
        node= nullptr;
    }              // 递归销毁树
    bool search(int key) const {
        return isKeyExist(root, key);
    }             // 查找关键字
    void insert(int key) {
        insert(root, key);
        if (root->keyNum == order) {
            BTreeNode* newRoot = new BTreeNode(order, false);
            newRoot->children[0] = root;
            splitChild(newRoot, 0);
            root = newRoot;
        }
    }                    // 插入关键字
    bool remove(int key) {
        bool state = removeKey(root, key);
        if (root->keyNum == 0&&!root->isLeaf) {
            BTreeNode* oldRoot = root;
            root = root->children[0];
            delete oldRoot;
        }
        return state;
    }                    // 删除关键字
    // 对外接口：层次遍历打印树结构（完全重构，打印正确）
    void printTree() const {
        if (root == nullptr || root->keyNum == 0) {
            cout << "B-Tree is empty!" << endl;
            return;
        }
        vector<BTreeNode*> curLayer;
        curLayer.push_back(root);
        int level = 1;
        while (!curLayer.empty()) {
            vector<BTreeNode*> nextLayer;
            cout << "Level " << level << ": ";
            for (auto node : curLayer) {
                if (node == nullptr || node->keyNum == 0) continue;
                // 打印当前节点所有关键字
                for (int i = 0; i < node->keyNum; ++i) {
                    cout << node->keys[i] << " ";
                }
                cout << "| ";
                // 收集下一层子节点
                for (int i = 0; i <= node->keyNum; ++i) {
                    if (node->children[i] != nullptr) {
                        nextLayer.push_back(node->children[i]);
                    }
                }
            }
            cout << endl;
            curLayer = nextLayer;
            level++;
        }
    }
};

class BPlusTree {
private:
    struct BPlusNode {
        vector<int> keys;
        vector<BPlusNode*> children;
        int keyNum;
        bool isLeaf;
        BPlusNode* nextLeaf;
        explicit BPlusNode(int m,bool leaf=false):keys(m+1),children(m+1),keyNum(0),isLeaf(leaf),nextLeaf(nullptr){
            fill(children.begin(),children.end(),nullptr);
        }
    };

    int order, minKeyNum;
    BPlusNode* root;
    BPlusNode* headLeaf;

    /* ---------- split ---------- */
    void splitChild(BPlusNode* parent,int idx){
        BPlusNode* child = parent->children[idx];
        int mid = (order + 1) / 2;
        int key= child->keys[mid-1];
        for (int i=parent->keyNum-1;i>=idx;i--) {
            parent->keys[i+1]=parent->keys[i];
            parent->children[i+1]=parent->children[i];
        }
//        cout<<key<<endl;
        parent->keys[idx]=key;
        parent->keyNum++;

        BPlusNode* idxNode = new BPlusNode(order,child->isLeaf);
        BPlusNode* idxAdd1Node = new BPlusNode(order,child->isLeaf);
        for (int i=0;i<=mid-1;i++) {
            idxNode->keys[i]=child->keys[i];
            if (!child->isLeaf) idxNode->children[i]=child->children[i];
        }
        idxNode->keyNum=mid;
        for (int i=mid;i<child->keyNum;i++) {
            idxAdd1Node->keys[i-mid]=child->keys[i];
            if (!child->isLeaf) idxAdd1Node->children[i-mid]=child->children[i];
        }
        idxAdd1Node->keyNum=child->keyNum-mid;
        if (child->isLeaf) {
            if (idx>0) {
                parent->children[idx-1]->nextLeaf=idxNode;
            }
            idxNode->nextLeaf=idxAdd1Node;
            idxAdd1Node->nextLeaf=child->nextLeaf;
        }
        parent->children[idx]=idxNode;
        parent->children[idx+1]=idxAdd1Node;

        delete child;
    }

    /* ---------- insert ---------- */
    void insert(BPlusNode* x,int k){
//        cout<<k<<' '<<x->keyNum<<endl;
        int i=0;
        while (i<x->keyNum&&x->keys[i]<k) i++;
//        cout<<i<<endl;
        if (x->isLeaf) {
            if (i==x->keyNum) {
                x->keys[i]=k;
                x->keyNum++;
//                cout<<i<<endl;
            } else {
                if (k==x->keys[i]) return;
                for (int j=x->keyNum-1;j>=i;j--) {
                    x->keys[j+1]=x->keys[j];
                }
                x->keys[i]=k;
                x->keyNum++;
            }
        } else {
            if (i==x->keyNum) {
                insert(x->children[i-1], k);
                x->keys[i-1]=k;
                if (x->children[i-1]->keyNum==order+1) splitChild(x,i-1);
            } else {
                if (k==x->keys[i]) return;
                insert(x->children[i],k);
                if (x->children[i]->keyNum==order+1) splitChild(x,i);
            }
        }
    }

    /* ---------- search ---------- */
    BPlusNode* findLeafNode(BPlusNode* x,int k) const{
        int i=0;
        while (i<x->keyNum && x->keys[i]<k) i++;
        if (i==x->keyNum) return nullptr;
        if (x->isLeaf) {

            if (x->keys[i]==k) return x;
            return nullptr;
        } else {
            return findLeafNode(x->children[i],k);
        }
    }

    /* ---------- borrow & merge ---------- */
    void borrowFromLeft(BPlusNode* p,int idx){
        if (idx==0) return;
        BPlusNode* left = p->children[idx-1];
        if (left->keyNum==minKeyNum) return;
        BPlusNode* cur = p->children[idx];
        for (int i=cur->keyNum-1;i>=0;i--) {
            cur->keys[i+1]=cur->keys[i];
            if (!cur->isLeaf) cur->children[i+1]=cur->children[i];
        }
        cur->keys[0]=p->keys[idx-1];
        if (!cur->isLeaf) cur->children[0]=left->children[left->keyNum-1];
        cur->keyNum++;
        left->keyNum--;
        p->keys[idx-1]=left->keys[left->keyNum-1];
    }

    void borrowFromRight(BPlusNode* p,int idx){
        if (idx==p->keyNum-1) return;
        BPlusNode* right = p->children[idx+1];
        if (right->keyNum==minKeyNum) return;
        BPlusNode* cur = p->children[idx];
        cur->keys[cur->keyNum]=right->keys[0];
        if (!cur->isLeaf) cur->children[cur->keyNum]=right->children[0];
        cur->keyNum++;
        right->keyNum--;
        for (int i=0;i<right->keyNum;i++) {
            right->keys[i]=right->keys[i+1];
            if (!right->isLeaf) right->children[i]=right->children[i+1];
        }
        p->keys[idx]=right->keys[0];
    }

    void mergeChild(BPlusNode* p,int idx){
        if (idx==p->keyNum-1) return;
        BPlusNode* left = p->children[idx];
        BPlusNode* right = p->children[idx+1];
        BPlusNode* merge = new BPlusNode(order,left->isLeaf);
        for (int i=0;i<left->keyNum;i++) {
            merge->keys[i] = left->keys[i];
            if (!left->isLeaf) merge->children[i]=left->children[i];
        }
        for (int i=0;i<right->keyNum;i++) {
            merge->keys[left->keyNum+i] = right->keys[i];
            if (!right->isLeaf) merge->children[left->keyNum+i]=right->children[i];
        }
        merge->keyNum=left->keyNum+right->keyNum;
        if (left->isLeaf) {
            if (idx>0) {
                p->children[idx-1]->nextLeaf=merge;
            }
            merge->nextLeaf=right->nextLeaf;
        }
        p->keyNum--;
        for (int i=idx;i<p->keyNum;i++) {
            p->keys[i]=p->keys[i+1];
            p->children[i]=p->children[i+1];
        }
        p->children[idx]=merge;
        delete left;
        delete right;
    }

    bool removeNode(BPlusNode* x,int k){
        int i=0;
        while (i<x->keyNum && x->keys[i]<k) i++;
        if (i==x->keyNum) return false;
        if (x->isLeaf) {
            if (x->keys[i]==k) {
                x->keyNum--;
                for (int j=i;j<x->keyNum;j++) {
                    x->keys[j]=x->keys[j+1];
                }
                return true;
            }
            return false;
        } else {
            if(!removeNode(x->children[i],k)) return false;
            x->keys[i]=x->children[i]->keys[x->children[i]->keyNum-1];
            if (x->children[i]->keyNum<minKeyNum) {
                if (i>0&&x->children[i-1]->keyNum>minKeyNum) borrowFromLeft(x,i);
                else if (i<x->keyNum-1&&x->children[i+1]->keyNum>minKeyNum) borrowFromRight(x,i);
                else {
                    if (i==x->keyNum-1) mergeChild(x,i-1);
                    else mergeChild(x,i);
                }
            }
            return true;
        }
    }

    BPlusNode* findFirstLeafNode(BPlusNode* x,int k) const{
        int i=0;
        while (i<x->keyNum && x->keys[i]<k) i++;
        if (i==x->keyNum) return nullptr;
        if (x->isLeaf) return x;
        return findFirstLeafNode(x->children[i],k);
    }

public:
    explicit BPlusTree(int m):order(m),minKeyNum(m/2),root(new BPlusNode(m,true)),headLeaf(root){}

    void insert(int k){
        insert(root,k);
        if(root->keyNum==order+1){
            BPlusNode* s=new BPlusNode(order,false);
            s->keys[0]=root->keys[order];
            s->children[0]=root;
            s->keyNum++;
            splitChild(s,0);
            root=s;
        }
    }

    [[nodiscard]] bool search(int k) const{
        BPlusNode* l=findLeafNode(root,k);
        if(l) return true;
        return false;
    }

    bool remove(int k){
        return removeNode(root,k);
    }

    void printLeafLink() const {
        BPlusNode* p=root;
        while(!p->isLeaf) p=p->children[0];
        while(p){
            for(int i=0;i<p->keyNum;i++) cout<<p->keys[i]<<" ";
            p=p->nextLeaf;
        }
        cout<<"\n";
    }

    void printTree() const {
        if (root == nullptr || root->keyNum == 0) {
            cout << "B-Tree is empty!" << endl;
            return;
        }
        vector<BPlusNode*> curLayer;
        curLayer.push_back(root);
        int level = 1;
        while (!curLayer.empty()) {
            vector<BPlusNode*> nextLayer;
            cout << "Level " << level << ": ";
            for (auto node : curLayer) {
                if (node == nullptr || node->keyNum == 0) continue;
                // 打印当前节点所有关键字
                for (int i = 0; i < node->keyNum; ++i) {
                    cout << node->keys[i] << " ";
                }
                cout << "| ";
                // 收集下一层子节点
                for (int i = 0; i < node->keyNum; ++i) {
                    if (node->children[i] != nullptr) {
                        nextLayer.push_back(node->children[i]);
                    }
                }
            }
            cout << endl;
            curLayer = nextLayer;
            level++;
        }
        printLeafLink();
    }

    vector<int> rangeSearch(int l, int r) {
        BPlusNode* p = findFirstLeafNode(root, l);
        vector<int> result;
        while (p != nullptr && p->keys[0] <= r) {
            for (int i=0;i<p->keyNum;i++) {
                if (p->keys[i] >= l && p->keys[i]<=r) result.push_back(p->keys[i]);
            }
            p = p->nextLeaf;
        }
        return result;
    }
};

#endif //大二期末_BTREE_H
