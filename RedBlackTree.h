//
// Created by HP on 2026/4/24.
//

#ifndef 算法实现_REDBLACKTREE_H
#define 算法实现_REDBLACKTREE_H

#include <fstream>

template <typename T>
class RedBlackTree;

template <typename T>
struct TreeIterator {
    using value_type = T;
    using pointer = T*;
    using reference = T&;
    using difference_type = ptrdiff_t;
    using iterator_category = std::bidirectional_iterator_tag;

    using Node = typename RedBlackTree<T>::Node;
    Node* node;

    TreeIterator() : node(nullptr) {}
    TreeIterator(Node* node) : node(node) {}

    reference operator*() const { return node->val; }
    pointer operator->() const { return &node->val; }

    TreeIterator& operator++() {
        if (node==nullptr) {
//            cout<<node<<endl;
            return *this;
        }
//        cout<<node->val<<endl;
        if (node->right) {
            node = node->right;
            while (node->left) node = node->left;
        } else {
//            bool p = false;
//            if (node->val==99) p=true;
            Node* parent = node->parent;
            while (parent && node == parent->right) {
//                if (p) cout<<node->val<<endl;
                node = parent;
//                if (p) cout<<node->val<<endl;
                parent = parent->parent;
            }
            node = parent;
        }
//        cout<<node<<endl;
//        if (!node) cout<<"YES"<<endl;
//        cout<<node->val<<endl;
        return *this;
    }

    TreeIterator operator++(int) {
        TreeIterator temp = *this;
        ++(*this);
        return temp;
    }

    TreeIterator& operator--() {
        if (node->left) {
            node = node->left;
            while (node->right) node = node->right;
        } else {
            Node* parent = node->parent;
            while (parent && node == parent->left) {
                node = parent;
                parent = parent->parent;
            }
            node = parent;
        }
        return *this;
    }

    TreeIterator operator--(int) {
        TreeIterator temp = *this;
        --(*this);
        return temp;
    }

    bool operator==(const TreeIterator& other) const {
        return node == other.node;
    }

    bool operator!=(const TreeIterator& other) const {
        return node != other.node;
    }
};

template<typename T>
class RedBlackTree {
    enum COLOR {
        RED,
        BLACK
    };

    struct Node {
        COLOR  color;
        T        val;
        Node*   left;
        Node*  right;
        Node* parent;
    };

    Node* root;
    unsigned _size;

    Node* _rotateLeft(Node* node) {
        if (node== nullptr) return nullptr;
        Node* right = node->right;
        node->right = right->left;
        if (right->left) right->left->parent = node;
        right->left = node;
        right->parent = node -> parent;
        node->parent = right;
        return right;
    }

    Node* _rotateRight(Node* node) {
        if (node== nullptr) return nullptr;
        Node* left = node->left;
        node->left = left->right;
        if (left->right) left->right->parent = node;
        left->right = node;
        left->parent = node -> parent;
        node->parent = left;
        return left;
    }

    Node* LRRotate(Node* node) {
        if (node== nullptr) return nullptr;
        node->left = _rotateLeft(node->left);
        return _rotateRight(node);
    }

    Node* RLRotate(Node* node) {
        if (node== nullptr) return nullptr;
        node->right = _rotateRight(node->right);
        return _rotateLeft(node);
    }

//    Node* _getUncle(Node* node) {
//
//    }

    void fixInsert(Node* &node, Node* &p, Node* &g) {
//        Node* p =
        if (node== nullptr) return;
        if (node->color == BLACK) return;
        if (node==root) {
            node->color = BLACK;
            return;
        }

        if (p == nullptr) return;
        if (p->color == BLACK) return;
        if (g == nullptr) return;
        Node* &u = g->left == p ? g->right : g->left;

        if (u && u->color == RED) {
            p ->color = BLACK;
            u->color = BLACK;
            g->color = RED;
        } else {
            if (g->left == p) {
                if (p->left == node) {
                    p->color = BLACK;
                    g->color = RED;
                    g=_rotateRight(g);
                } else {
                    node->color = BLACK;
                    g->color = RED;
                    g=LRRotate(g);
                }
            } else {
                if (p->right == node) {
                    p->color = BLACK;
                    g->color = RED;
                    g=_rotateLeft(g);
                } else {
                    node->color = BLACK;
                    g->color = RED;
                    g=RLRotate(g);
                }
            }
        }
    }

    void _buildNode(Node* &node, T val) {
        node = new Node;
        node->color = RED;
        node->val = val;
        node->left = nullptr;
        node->right = nullptr;
        node->parent = nullptr;
    }

    void _insert(Node* &node, T val, Node* &p, Node* &g) {
        if (node == nullptr) {
            _buildNode(node, val);
            _size++;
            node->parent = p;
        }
        else if (val < node->val) {
            _insert(node->left, val, node, p);
        }
        else if (val > node->val){
            _insert(node->right, val, node, p);
        }
        fixInsert(node, p, g);
    }

    void fixDelete(Node* &node, Node* &p, Node* &b, bool& isDoubleBlack) {
        if (node == nullptr) return;
        if (p == nullptr)
            return;

        if (node->color == RED) {
            node->color = BLACK;
            return;
        }
        if (b == nullptr) {
            throw runtime_error("If the brother node is null, the node must be red");
        }

//        cout<<node->val<<" "<<p->val<<" "<<b->val<<endl;

        if (p->right == node) {                                      //   p
            if (b -> color == RED) {                                //  b  n
                COLOR temp = b -> color;
                b -> color = p -> color;
                p -> color = temp;
//                if (b->left) b->left->color = RED;
                p = _rotateRight(p);
                bool is_double_black = false;
                fixDelete(node, p->right, p->right->left, is_double_black);
                if (is_double_black) {
                    p->right->color = BLACK;
                }
            } else {
                if (b -> left && b->left->color == RED) {
                    b -> left -> color = b -> color;
                    b -> color = p -> color;
                    p -> color = BLACK;
                    p =_rotateRight(p);
                } else if (b -> right && b->right->color == RED) {
                    b -> right -> color = p -> color;
                    p -> color = BLACK;
                    p = LRRotate(p);
                } else {
                    b -> color = RED;
                    isDoubleBlack = true;
                }
            }
        } else {                                                //   p
           if (b -> color == RED) {                             //  n  b
                COLOR temp = b -> color;
                b -> color = p -> color;
                p -> color = temp;
//                if (b->right) b -> right -> color = RED;
                p = _rotateLeft(p);
//                cout<<p->left->right->val<<endl;
                bool is_double_black = false;
                fixDelete(node, p->left, p->left->right, is_double_black);
                if (is_double_black) {
                    p->left->color = BLACK;
                }
//                p -> right -> left -> color = RED;
//                p -> right -> color = BLACK;
           } else {
               if (b -> right && b->right->color == RED) {
                   b -> right -> color = b -> color;
                   b -> color = p -> color;
                   p -> color = BLACK;
                   p = _rotateLeft(p);
               } else if (b -> left && b->left->color == RED) {
                    b -> left -> color = p -> color;
                    p -> color = BLACK;
                    p = RLRotate(p);
               } else {
                    b -> color = RED;
                    isDoubleBlack = true;
               }
           }
        }
    }

    bool _remove(Node* &node, T val, Node* &p, Node* &b, bool& isDoubleBlack) {
        if (node == nullptr) return false;
//        cout<<node->val<<endl;
        bool ans = false;
        if (val < node->val) {
            bool is_double_black = false;
            ans = _remove(node->left, val, node, node->right, is_double_black);
            if (is_double_black) {
                fixDelete(node, p, b, isDoubleBlack);
            }
        } else if (val > node->val) {
            bool is_double_black = false;
            ans = _remove(node->right, val, node, node->left, is_double_black);
            if (is_double_black) {
                fixDelete(node, p, b, isDoubleBlack);
            }
        } else {
//            cout<<node->val<<endl;
//            cout<<node->left<<' '<<node->right<<endl;
            if (node -> left&&node -> right) {
//                cout<<node->val<<endl;
                Node* max = node->left;
                while (max->right) max = max->right;
                node->val = max->val;
                max -> val = val;
                bool is_double_black = false;
                ans = _remove(node->left, val, node, node->right, is_double_black);
                if (is_double_black) {
                    fixDelete(node, p, b, isDoubleBlack);
                }
            } else if (node -> right) {
                Node* right = node->right;
                node->val = right->val;
                node->right = right->right;
                node->left = right->left;
//                cout<<node->val<<endl;
                delete right;
                ans = true;
            } else if (node -> left) {
                Node* left = node->left;
                node->val = left->val;
                node->right = left->right;
                node->left = left->left;
//                cout<<1<<endl;
                delete left;
                ans = true;
            }
            else {
//                cout<<node->val<<endl;
                if (node->color == RED) {
                    delete node;
                    node = nullptr;
                    ans = true;
                } else {
//                    cout<<node->val<<' '<<p->val<<' '<<b->val<<endl;
                    fixDelete(node, p, b, isDoubleBlack);
                    delete node;
                    node = nullptr;
                    ans = true;
                }
            }
        }

        return ans;
    }



    bool _check(Node* node) {
        if (node == nullptr) return true;   // 空树是合法红黑树

        // 1. 检查二叉搜索树性质
        if (!_isBST(node, INT_MIN, INT_MAX)) return false;

        // 2. 检查根节点为黑色
        if (node->color != BLACK) return false;

        // 3. 检查红黑树结构（黑高一致、无连续红）
        int blackHeight = -1;   // 用于记录第一条路径的黑高
        return _checkRB(node, 0, blackHeight);
    }

// 检查 BST 性质（递归，区间限制）
    bool _isBST(Node* node, int minVal, int maxVal) {
        if (node == nullptr) return true;
        if (node->val <= minVal || node->val >= maxVal) return false;
        return _isBST(node->left, minVal, node->val) &&
               _isBST(node->right, node->val, maxVal);
    }

// 检查红黑树结构（黑高、无连续红）
    bool _checkRB(Node* node, int curBlackHeight, int& blackHeight) {
        if (node == nullptr) {
            // 到达叶子（nullptr），记录或比较黑高
            if (blackHeight == -1) {
                blackHeight = curBlackHeight;
            }
            return curBlackHeight == blackHeight;
        }

        // 红色节点检查子节点颜色
        if (node->color == RED) {
            if ((node->left && node->left->color == RED) ||
                (node->right && node->right->color == RED)) {
                return false;   // 连续红色
            }
            // 红色不增加黑高
        } else { // BLACK
            curBlackHeight++;
        }

        // 递归检查左右子树
        return _checkRB(node->left, curBlackHeight, blackHeight) &&
               _checkRB(node->right, curBlackHeight, blackHeight);
    }

    void printTreePretty(Node* root, ostream& out,const std::string& prefix = "", bool isLeft = true, bool isRoot = true) {
        if (root == nullptr) return;

        // 连线符号（纯 ASCII）
        std::string line = "";
        if (!isRoot) {
            line = prefix + (isLeft ? "+-- " : "`-- ");
        }

        // 颜色文本
        std::string colorStr = (root->color == BLACK) ? "BLACK" : "RED";

        // 输出当前节点
        out << line << root->val << "(" << colorStr << ")" << std::endl;

        // 构建子树前缀
        std::string childPrefix = prefix;
        if (!isRoot) {
            childPrefix += (isLeft ? "|   " : "    ");
        }

        // 注意：先打印左子树，再打印右子树
        printTreePretty(root->left, out, childPrefix, true, false);
        printTreePretty(root->right, out, childPrefix, false, false);
    }

    void _read(Node* node, ostream& out) {
//        if (node == nullptr) return;
//
//        queue<pair<Node*, int>> q;
//        q.push({node, 0});
//        int cur_level = -1;
//
//        while (!q.empty()) {
//            auto cur = q.front().first;
//            int level = q.front().second;
//            q.pop();
//
//            // 换行
//            if (level != cur_level) {
//                cout << endl;
//                cur_level = level;
//            }
//
//            if (cur == nullptr) {
//                // 空节点占位，保持对齐，但不显示内容
//                cout << "           "; // 11 个空格，保持对齐
//                continue;
//            }
//
//            // 显示：值(颜色)
//            printf("%3d(%-5s) ", cur->val, cur->color == BLACK ? "BLACK" : "RED");
//
//            // 无论是否为空，都入队，保证树结构对齐
//            q.push({cur->left,  level + 1});
//            q.push({cur->right, level + 1});
//        }
//        cout << endl;
        printTreePretty(node, out);
    }

    template <typename>
    friend struct TreeIterator;
public:
    RedBlackTree() {
        root = nullptr;
        _size = 0;
    }

    void insert(T val) {
        if (root == nullptr) {
            _buildNode(root, val);
            root->color = BLACK;
        } else {
            Node* p = nullptr;
            Node* g = nullptr;
            _insert(root, val, p, g);
        }
    }

    bool remove(T val) {
        if (root == nullptr) return false;
        bool isDoubleBlack = false;
        Node* p = nullptr;
        Node* b = nullptr;
        bool ans = _remove(root, val, p, b, isDoubleBlack);
        if (ans) _size--;
        return ans;
    }

    void read() {
//        cout<<(root->parent== nullptr)<<endl;
        cout<<"The tree is: "<<endl;
        if (root == nullptr) return;
        _read(root, cout);
        cout<<endl<<endl;
    }

    void readToFile(string filename) {
        ofstream out(filename);
        out<<"RedBlackTree: "<<endl;
        if (root == nullptr) return;
        _read(root, out);
        out.close();
    }

    bool check() {
        return _check(root);
    }

    using iterator = TreeIterator<T>;

    iterator begin() {
        Node* cur = root;
        if (!cur) return iterator(nullptr);
        while (cur->left) cur = cur->left;
        return iterator(cur);
    }

    iterator end() {
        return iterator();
    }

    iterator find(T val) {
        Node* cur = root;
        while (cur) {
            if (cur->val == val) return iterator(cur);
            else if (cur->val < val) cur = cur->right;
            else cur = cur->left;
        }
        return end();
    }

    void clear() {
        root = nullptr;
    }

    int size() {
        return _size;
    }

    bool empty() {
        return root == nullptr;
    }
};



#endif //算法实现_REDBLACKTREE_H
