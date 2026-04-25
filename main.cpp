
//
// Created by HP on 2025/12/18.
//
#include "AVLTree.h"
#include "BinaryTree.h"
#include "BTree.h"
#include <iostream>
#include "Sort.h"
#include "BinarySearchTree.h"
#include "GeneralizedList.h"
#include "Huffman.h"
#include "GraphTraversal.h"
#include "Search.h"
#include "algorithm.h"
#include "RedBlackTree.h"

using namespace std;

// -------------------------- 测试辅助函数 --------------------------
// 遍历回调函数：打印节点键值和数据
template <typename K, typename E>
void printNode(K key, E data) {
    cout << "key: " << key << ", data: " << data << endl;
}

// -------------------------- Core Test Function --------------------------
void testAVLTree() {
    cout << "===== AVL Tree Test Started =====" << endl;

    // 1. Initialize empty tree, test isEmpty
    AVLTree<int, string> avl;
    cout << "1. Is the initial tree empty: " << boolalpha << avl.isEmpty() << endl; // Should output true

    // 2. Insert test (covers LL/LR/RR/RL rotation scenarios)
    cout << "\n2. Node Insertion Test: " << endl;
    avl.insert(10, "A");  // Root node
    avl.insert(20, "B");  // Right subtree
    avl.insert(30, "C");  // Triggers RR imbalance, left rotation
    avl.insert(25, "D");  // Triggers RL imbalance, right then left rotation
    avl.insert(5,  "E");  // Left subtree
    avl.insert(15, "F");  // Triggers LR imbalance, left then right rotation
    avl.insert(10, "G");  // Duplicate key, update data

    // Inorder traversal verification (should output ascending order: 5,10,15,20,25,30)
    cout << "   Inorder traversal after insertion: " << endl;
    avl.inorderTraverse(printNode<int, string>);

    // 3. Search test
    cout << "\n3. Node Search Test: " << endl;
    auto node1 = avl.search(25);
    if (node1) cout << "   Search key=25: " << node1->data << endl; // Should output D
    auto node2 = avl.search(40);
    if (!node2) cout << "   Search key=40: Not found" << endl;

    // 4. AVL tree validity verification
    cout << "\n4. AVL Tree Validity Check: " << endl;
    cout << "   Is it a valid AVL tree: " << boolalpha << avl.isAVLTree() << endl; // Should output true

    // 5. Delete test
    cout << "\n5. Node Deletion Test: " << endl;
    avl.remove(30);  // Delete leaf node
    cout << "   Inorder traversal after deleting key=30: " << endl;
    avl.inorderTraverse(printNode<int, string>);

    avl.remove(10);  // Delete root node (with two children)
    cout << "   Inorder traversal after deleting key=10: " << endl;
    avl.inorderTraverse(printNode<int, string>);

    avl.remove(40);  // Delete non-existent node (no side effects)
    cout << "   After deleting key=40 (non-existent), is the tree valid: " << avl.isAVLTree() << endl;

    // 6. Clear tree test
    cout << "\n6. Tree Clear Test: " << endl;
    avl.destroy(avl.search(5)->lchild); // For demonstration only; encapsulate as clear() in practice
    avl.remove(5);
    avl.remove(15);
    avl.remove(20);
    avl.remove(25);
    cout << "   Is the tree empty after clearing: " << boolalpha << avl.isEmpty() << endl; // Should output true

    cout << "\n===== AVL Tree Test Completed =====" << endl << endl;
}

void testBTree() {
    try {
        cout<<"\n=== B-Tree Test Started =====" << endl;

        // Initialize a 5-order B-Tree (m=5, minKeyNum=2, maxKeyNum=4)
        BTree btree(5);
        cout << "===== Initialize 5-order B-Tree Successfully =====" << endl;

        // 1. Batch insert keys
        vector<int> insertKeys = {10,20,30,40,50,60,70,80,90,100};
        cout << "\n===== Start Inserting Keys =====" << endl;
        for (int k : insertKeys) {
            btree.insert(k);
            cout << "Insert " << k << " successfully. ";
        }
        cout << "\n\n===== B-Tree Structure After Insertion =====" << endl;
        btree.printTree();

        // 2. Key search test
        cout << "\n===== Key Search Test =====" << endl;
        cout << "Search for 50: " << (btree.search(50) ? "Exists" : "Not exists") << endl;
        cout << "Search for 999: " << (btree.search(999) ? "Exists" : "Not exists") << endl;

        // 3. Batch delete keys
        vector<int> deleteKeys = {30,50,10,70};
        cout << "\n===== Start Deleting Keys =====" << endl;
        for (int k : deleteKeys) {
            if (btree.remove(k)) {
                cout << "Delete " << k << " successfully." << endl;
            } else {
                cout << "Delete " << k << " failed (Key does not exist)." << endl;
            }
        }
        cout << "\n===== B-Tree Structure After Deletion =====" << endl;
        btree.printTree();

        // 4. Delete non-existent key (boundary test)
        cout << "\n===== Boundary Test =====" << endl;
        cout << "Delete non-existent key 999: " << (btree.remove(999) ? "Success" : "Failed") << endl;

        // ========== 测试B-树 ==========
        cout << "===== B-Tree Test (m=3) =====" << endl;
        BTree e(3);
        int btreeData[] = {5,3,7,2,4,6,8,1,9};
        for (int x : btreeData) e.insert(x);
        e.printTree();
        cout << "Search 5: " << (e.search(5) ? "Exist" : "Not exist") << endl;
        e.remove(5);
        cout << "After remove 5: " << endl;
        e.printTree();
//
//        // ========== 测试B+树 ==========
        cout << "\n===== B+Tree Test (m=3) =====" << endl;
        BPlusTree bplus(3);
        int bplusData[] = {5,3,7,2,4,6,8,1,9};
        for (int x : bplusData) bplus.insert(x);
        bplus.printLeafLink();
        vector<int> res = bplus.rangeSearch(3,8);
        cout << "Range search [3,8]: ";
        for (int x : res) cout << x << " ";
        cout << endl;
        bplus.remove(5);
        cout << "After remove 5: ";
        bplus.printLeafLink();

    } catch (const runtime_error& e) {
        cout << "Program Exception: " << e.what() << endl;
    }

    cout<<"\n===== B-Tree Test Completed =====" << endl << endl;
}
template <typename ElemType>
void visit(ElemType val) {
    cout << val << " ";
}
void testForestAndBinary() {
    cout << "==================================== Forest and BinaryTree Test ====================================\n" << endl;

    try {
        cout << "==================================== PART 1: BinaryTree Test ====================================\n" << endl;
        // -------------------------- 1.1 Create BinaryTree (Preorder + Inorder) --------------------------
        vector<int> preorder = {1,2,4,7,3,5,6,8};
        vector<int> inorder  = {4,7,2,1,5,3,8,6};
        BinaryTree<int> bt1;
        bt1.createByPreorder(preorder, inorder);
        cout << "1. BinaryTree created by Preorder + Inorder sequence:" << endl;
        cout << "   Preorder Traversal (Recursive):  ";
        bt1.preorderTraverse(visit);
        cout << endl;
        cout << "   Inorder Traversal (Non-Rec):     ";
        bt1.inorderTraverseNonRec(visit);
        cout << endl;
        cout << "   Postorder Traversal (Non-Rec):   ";
        bt1.postorderTraverseNonRec(visit);
        cout << endl;
        cout << "   Levelorder Traversal:            ";
        bt1.levelorderTraverse(visit);
        cout << "\n" << endl;

        // -------------------------- 1.2 BinaryTree Basic Operations --------------------------
        cout << "2. BinaryTree Basic Operations:" << endl;
        cout << "   Tree Height: " << bt1.getHeight() << endl;
        cout << "   Leaf Node Count: " << bt1.getLeafCount() << endl;
        int target = 5;
        auto findNode = bt1.findNode(target);
        if (findNode) cout << "   Node with value [" << target << "] is found." << endl;
        else cout << "   Node with value [" << target << "] is not found." << endl;
        cout << "\n" << endl;

        // -------------------------- 1.3 Create BinaryTree (Backorder + Inorder) --------------------------
        vector<int> backorder = {7,4,2,5,8,6,3,1};
        BinaryTree<int> bt2;
        bt2.createByBackorder(backorder, inorder);
        cout << "3. BinaryTree created by Backorder + Inorder sequence:" << endl;
        cout << "   Levelorder Traversal: ";
        bt2.levelorderTraverse(visit);
        cout << "\n" << endl;

        // -------------------------- 1.4 Create BinaryTree (Full BinaryTree Array) --------------------------
        int fullBTArr[] = {10,20,30,40,50,60,70};
        int len = sizeof(fullBTArr)/sizeof(fullBTArr[0]);
        BinaryTree<int> bt3;
        bt3.createByFullBinaryTree(fullBTArr, len);
        cout << "4. BinaryTree created by Full BinaryTree array:" << endl;
        cout << "   Preorder Traversal (Non-Rec): ";
        bt3.preorderTraverseNonRec(visit);
        cout << "\n" << endl;

        cout << "==================================== PART 2: Tree & Forest Conversion Test ====================================\n" << endl;
        // -------------------------- 2.1 Build a Tree (Child-Sibling Representation) --------------------------
        TreeForest<int> tf;
        // Build tree: root(1) has children [2,3,4]; node2 has child [5]; node5 has child [6]
        auto treeRoot = new TreeForest<int>::CSNode(1);
        auto node2 = new TreeForest<int>::CSNode(2);
        auto node3 = new TreeForest<int>::CSNode(3);
        auto node4 = new TreeForest<int>::CSNode(4);
        auto node5 = new TreeForest<int>::CSNode(5);
        auto node6 = new TreeForest<int>::CSNode(6);
        treeRoot->children.push_back(node2);
        treeRoot->children.push_back(node3);
        treeRoot->children.push_back(node4);
        node2->children.push_back(node5);
        node5->children.push_back(node6);

        cout << "1. Original Tree Preorder Traversal: ";
        tf.treePreorderTraverse(treeRoot, visit);
        cout << "\n" << endl;

        // -------------------------- 2.2 Tree -> BinaryTree --------------------------
        auto binaryRoot = tf.treeToBinaryTree(treeRoot);
        BinaryTree<int> bt4;
// ✅ 合法设置根节点（替代原非法强制转换）
        bt4.setRoot(binaryRoot);
        cout << "2. Converted BinaryTree Inorder Traversal: ";
        bt4.inorderTraverse(visit);
        cout << "\n" << endl;

// -------------------------- 2.3 BinaryTree -> Tree --------------------------
        auto reconTreeRoot = tf.binaryTreeToTree(binaryRoot);
        cout << "3. Reconstructed Tree Postorder Traversal: ";
        tf.treePostorderTraverse(reconTreeRoot, visit);
        cout << "\n" << endl;

// -------------------------- 2.4 Forest -> BinaryTree --------------------------
        vector<TreeForest<int>::CSNode*> forest;
        forest.push_back(treeRoot);
        auto treeRoot2 = new TreeForest<int>::CSNode(100);
        treeRoot2->children.push_back(new TreeForest<int>::CSNode(200));
        forest.push_back(treeRoot2);
        cout << "4. Forest Preorder Traversal: ";
        tf.forestPreorderTraverse(forest, visit);
        auto forest2Binary = tf.forestToBinaryTree(forest);
        cout << "\n5. Forest -> BinaryTree Levelorder Traversal: ";
        BinaryTree<int> bt5;
// ✅ 合法设置根节点（替代原非法强制转换）
        bt5.setRoot(forest2Binary);
        bt5.levelorderTraverse(visit);
        cout << "\n" << endl;

        // -------------------------- 2.5 BinaryTree -> Forest --------------------------
        auto reconForest = tf.binaryTreeToForest(forest2Binary);
        cout << "6. Reconstructed Forest Preorder Traversal: ";
        tf.forestPreorderTraverse(reconForest, visit);
        cout << "\n" << endl;

        cout << "==================================== All Tests Completed Successfully! ====================================" << endl;

    } catch (const exception& e) {
        cout << "Program Exception Occurred: " << e.what() << endl;
    }
    cout<<"\n==== Test Binary Tree end ====";
    cout << "\n" << endl;
}


void testSort() {
    cout << "==== Test Sort start ====" << endl;

    vector<int> arr = {5, 2, 9, 3, 7, 6, 1, 8, 4, 12, 0, 15, 7, 22, -3, 18, 9};
    vector<int> arr1 = arr, arr2 = arr, arr3 = arr, arr4 = arr;
    vector<int> arr5 = arr, arr6 = arr, arr7 = arr;

    cout << "[Bubble Sort]\n";
    Sort::bubbleSort(arr1, true);
    cout << "---------------------------------------------------------\n\n";

    cout << "[Selection Sort]\n";
    Sort::selectionSort(arr2, true);
    cout << "---------------------------------------------------------\n\n";

    cout << "[Insertion Sort]\n";
    Sort::insertionSort(arr3, true);
    cout << "---------------------------------------------------------\n\n";

    cout << "[Shell Sort]\n";
    Sort::shellSort(arr4, true);
    cout << "---------------------------------------------------------\n\n";

    cout << "[Merge Sort]\n";
    Sort::mergeSort(arr5, true);
    cout << "---------------------------------------------------------\n\n";

    cout << "[Quick Sort - Random Pivot]\n";
    Sort::quickSort(arr6, true, 3);
    cout << "---------------------------------------------------------\n\n";

    cout << "[Heap Sort]\n";
    Sort::heapSort(arr7, true);
    cout << "---------------------------------------------------------\n";
    cout<<"\n==== Test Sort end ====\n\n";
}

template <typename KeyType, typename ElemType>
void visitNode(KeyType key, ElemType data) {
    std::cout << "Key: " << key << ", Data: " << data << "  ";
}

void testBinarySearchTree () {
    std::cout << "=================== Binary Search Tree Test Start ===================\n" << std::endl;

    // ============= 测试1：int关键字 + string数据 （最常用场景） =============
    std::cout << "[Test 1] Int Key + String Data BST:" << std::endl;
    BinarySearchTree<int, std::string> bst1;

    // ✅ 测试1.1：判断空树
    std::cout << "1. Is BST empty? " << (bst1.isEmpty() ? "Yes" : "No") << std::endl;

    // ✅ 测试1.2：插入节点（包含重复key覆盖、无序插入）
    std::cout << "2. Insert nodes..." << std::endl;
    bst1.insert(50, "Apple");
    bst1.insert(30, "Banana");
    bst1.insert(70, "Cherry");
    bst1.insert(20, "Durian");
    bst1.insert(40, "Elderberry");
    bst1.insert(60, "Fig");
    bst1.insert(80, "Grape");
    bst1.insert(50, "Apricot"); // 重复key，覆盖原有data

    // ✅ 测试1.3：中序遍历（BST中序遍历必为[升序]，核心验证）
    std::cout << "3. Inorder Traversal (sorted by key): ";
    bst1.inorderTraverse(visitNode<int, std::string>);
    std::cout << "\n";

    // ✅ 测试1.4：递归查找 + 非递归查找
    int targetKey1 = 40;
    auto node1 = bst1.search(targetKey1);
    std::cout << "4. Recursive search key " << targetKey1 << ": "
              << (node1 ? ("Found -> " + node1->data) : "Not Found") << std::endl;

    int targetKey2 = 99;
    auto node2 = bst1.searchNonRec(targetKey2);
    std::cout << "5. Non-recursive search key " << targetKey2 << ": "
              << (node2 ? ("Found -> " + node2->data) : "Not Found") << std::endl;

    // ✅ 测试1.5：删除节点（3种情况：叶子节点、单孩子、双孩子）
    std::cout << "6. Delete nodes (20:leaf, 70:single child, 50:double child)..." << std::endl;
    bst1.remove(20);  // 叶子节点
    bst1.remove(70);  // 单右孩子
    bst1.remove(50);  // 双孩子（核心删除逻辑验证）

    // ✅ 测试1.6：删除后再次中序遍历验证
    std::cout << "7. Inorder Traversal after delete: ";
    bst1.inorderTraverse(visitNode<int, std::string>);
    std::cout << "\n";

    // ✅ 测试1.7：删除后再次查找
    auto node3 = bst1.search(50);
    std::cout << "8. Search key 50 after delete: "
              << (node3 ? ("Found -> " + node3->data) : "Not Found") << std::endl;
    std::cout << "---------------------------------------------------------------------\n" << std::endl;

    // ============= 测试2：int关键字 + int数据 （基础类型场景） =============
    std::cout << "[Test 2] Int Key + Int Data BST:" << std::endl;
    BinarySearchTree<int, int> bst2;

    // 插入数据
    int keys[] = {15, 8, 22, 3, 10, 18, 25, 1, 5};
    int datas[] = {100, 200, 300, 400, 500, 600, 700, 800, 900};
    int n = sizeof(keys) / sizeof(int);
    std::cout << "1. Insert " << n << " nodes..." << std::endl;
    for (int i = 0; i < n; ++i) {
        bst2.insert(keys[i], datas[i]);
    }

    // 中序遍历验证
    std::cout << "2. Inorder Traversal: ";
    bst2.inorderTraverse(visitNode<int, int>);
    std::cout << "\n";

    // 删除+遍历验证
    bst2.remove(15);
    std::cout << "3. Inorder Traversal after delete key 15: ";
    bst2.inorderTraverse(visitNode<int, int>);
    std::cout << "\n";

    std::cout << "\n==================== Binary Search Tree Test End ====================" << std::endl;
}

void testGeneralizedList () {
    cout<<"\n==== Generalized List Test Start ====\n"<<endl;
    GeneralizedList gl;
    string s;

    // 1. 空表
    cout << "[Test 1]Empty List: ()" << endl;
    s = "()"; gl.create(s); gl.print();

    // 2. 纯单原子表（原版失败核心场景）
    cout << "[Test 2]Single Atom: (a)" << endl;
    s = "(a)"; gl.create(s); gl.print();

    // 3. 纯多原子表
    cout << "[Test 3]Multi Atom: (a,b,c)" << endl;
    s = "(a,b,c)"; gl.create(s); gl.print();

    // 4. 单层嵌套表
    cout << "[Test 4]Single Nested: (a,(b,c),d)" << endl;
    s = "(a,(b,c),d)"; gl.create(s); gl.print();

    // 5. 多层嵌套表（深度3）
    cout << "[Test 5]Multi Nested: ((a,b),(c,(d,e)),f)" << endl;
    s = "((a,b),(c,(d,e)),f)"; gl.create(s); gl.print();

    // 6. 嵌套子表为单原子（原版失败场景）
    cout << "[Test 6]Nested Single Atom: ((a),b,(c))" << endl;
    s = "((a),b,(c))"; gl.create(s); gl.print();

    // 7. 连续嵌套（极限场景）
    cout << "[Test 7]Continuous Nested: (((a,b),c),d)" << endl;
    s = "(((a,b),c),d)"; gl.create(s); gl.print();

    // 8. 混合边界场景
    cout << "[Test 8]Mixed Boundary: (a,(b),(c,d,(e)))" << endl;
    s = "(a,(b),(c,d,(e)))"; gl.create(s); gl.print();
    cout<<"\n==== Generalized List Test End ====\n"<<endl;
}

void testHaffman() {
    cout << "=====================================" << endl;
    cout << "    Huffman Coding - English Test    " << endl;
    cout << "=====================================" << endl;

    // ===== 1. Define English test texts (2 optional versions) =====
    // Test Text 1: Normal English sentence (basic function test)
    string englishText1 = "I love programming and data structure very much";
    // Test Text 2: Repeated characters (verify frequency & unique code)
    string englishText2 = "aaabbbccddeeffggghhhhiiiijjjjkkkllllmmmn";
    // Switch test text here (current: englishText1)
    string testText = englishText1;

    cout << "\n[1. Original English Text]" << endl;
    cout << testText << endl;
    cout << "Original text length (chars): " << testText.size() << endl;

    // ===== 2. Create HuffmanTree object & generate codes =====
    HuffmanTree ht;
    cout << "\n[2. Character Frequency Statistics]" << endl;
    ht.generateHuffmanCode(testText); // Core: count freq + build tree + gen codes

    // ===== 3. Get Huffman code for all unique characters =====
    cout << "\n[3. Huffman Code for Each Character]" << endl;
    string uniqueChars = testText;
    // Remove duplicate characters
    sort(uniqueChars.begin(), uniqueChars.end());
    auto last = unique(uniqueChars.begin(), uniqueChars.end());
    uniqueChars.erase(last, uniqueChars.end());

    for (char ch : uniqueChars) {
        string code = ht.getHuffmanCode(ch);
        cout << "Character '" << ch << "' -> Code: " << code << endl;
    }

    // ===== 4. Calculate and output WPL (Weighted Path Length) =====
    int wpl = ht.getWPL();
    cout << "\n[4. Huffman Tree Weighted Path Length (WPL)]" << endl;
    cout << "WPL = " << wpl << endl;

    // ===== 5. Random code verification (ensure correctness) =====
    cout << "\n[5. Random Code Correctness Check]" << endl;
    vector<char> checkChars = {'a', 'e', ' ', 'I', 's', 't'}; // space is valid
    for (char ch : checkChars) {
        size_t pos = testText.find(ch);
        if (pos != string::npos) {
            string code = ht.getHuffmanCode(ch);
            cout << "Character '" << ch << "' code verified: " << code << endl;
        } else {
            cout << "Character '" << ch << "' not in the text" << endl;
        }
    }

    cout << "\n=====================================" << endl;
    cout << "        Test Program Finished         " << endl;
    cout << "=====================================" << endl;
}

// -------------------------- Test 1: DFS & BFS (Adjacency Matrix + Adjacency List) --------------------------
void testDFS_BFS() {
    cout << "\n=====================================" << endl;
    cout << "          Test 1: DFS & BFS          " << endl;
    cout << "=====================================" << endl;

    // ✔️ Adjacency Matrix (AM) for undirected graph
    vector<vector<int>> graphAM = {
            {0,1,1,0},
            {1,0,0,1},
            {1,0,0,1},
            {0,1,1,0}
    };
    cout << "[1.1] DFS (Adjacency Matrix) Start at 0: ";
    vector<bool> visitedAM(graphAM.size(), false);
    GraphTraversal::DFS_AM(graphAM, 0, visitedAM, visit);
    cout << endl;

    // ✔️ Adjacency List (AL) for undirected graph
    vector<vector<int>> graphAL = {
            {1,2}, {0,3}, {0,3}, {1,2}
    };
    cout << "[1.2] BFS (Adjacency List) Start at 0:  ";
    vector<bool> visitedAL(graphAL.size(), false);
    GraphTraversal::BFS_AL(graphAL, 0, visitedAL, visit);
    cout << endl;

    // ✔️ Traverse all nodes (disconnected graph test)
    vector<vector<int>> disGraphAL = {{1}, {0}, {3}, {2}};
    cout << "[1.3] Traverse All Nodes (Disconnected): ";
    GraphTraversal::traverseAll_AL(disGraphAL, visit);
    cout << endl;
}

// -------------------------- Test 2: Minimum Spanning Tree (Prim + Kruskal) --------------------------
void testMST() {
    cout << "\n=====================================" << endl;
    cout << "    Test 2: MST (Prim + Kruskal)     " << endl;
    cout << "=====================================" << endl;

    // ✔️ Prim Algorithm (Adjacency List with weight)
    cout << "[2.1] Prim MST Edges (u v) & Total Weight:" << endl;
    vector<vector<pair<int, int>>> primGraph = {
            {{1,2}, {2,3}}, {{0,2}, {3,1}}, {{0,3}, {3,5}}, {{1,1}, {2,5}}
    };
    GraphConnectivity::Prim(primGraph);

    // ✔️ Kruskal Algorithm (Edge list with weight)
    cout << "\n[2.2] Kruskal MST Edges (u v) & Total Weight:" << endl;
    int n = 4;
    vector<vector<int>> kruskalEdges = {{0,1,2}, {0,2,3}, {1,3,1}, {2,3,5}};
    GraphConnectivity::Kruskal(n, kruskalEdges);
}

// -------------------------- Test 3: Topological Sort (DAG) --------------------------
void testTopologicalSort() {
    cout << "\n=====================================" << endl;
    cout << "      Test 3: Topological Sort       " << endl;
    cout << "=====================================" << endl;

    vector<vector<int>> dagGraph = {
            {1,2}, {3}, {3}, {}
    };
    vector<int> topoSeq = DAGApplications::topologicalSort(dagGraph);
    cout << "[3.1] Topological Sequence: ";
    for (int v : topoSeq) cout << v << " ";
    cout << endl;
}

// -------------------------- Test 4: Critical Path (AOE Network) --------------------------
void testCriticalPath() {
    cout << "\n=====================================" << endl;
    cout << "       Test 4: Critical Path         " << endl;
    cout << "=====================================" << endl;

    vector<vector<pair<int, int>>> aoeGraph = {
            {{1,2}, {2,1}}, {{3,3}}, {{4,2}}, {{5,1}}, {{5,2}}, {}
    };
    vector<vector<int>> criticalEdges;
    int projectTime = 0;
    DAGApplications::criticalPath(aoeGraph, criticalEdges, projectTime);

    cout << "[4.1] Project Minimum Completion Time: " << projectTime << endl;
    cout << "[4.2] Critical Edges (u -> v): ";
    for (auto& e : criticalEdges) cout << "[" << e[0] << "," << e[1] << "] ";
    cout << endl;
}

// -------------------------- Test 5: Shortest Path (Dijkstra + Floyd) --------------------------
void testShortestPath() {
    cout << "\n=====================================" << endl;
    cout << "      Test 5: Shortest Path          " << endl;
    cout << "=====================================" << endl;

    // ✔️ Dijkstra (Single-source shortest path)
    vector<vector<pair<int, int>>> dijkGraph = {
            {{1,2}, {2,5}}, {{2,1}, {3,3}}, {{3,2}}, {}
    };
    vector<int> dist;
    ShortestPath::Dijkstra(dijkGraph, 0, dist);
    cout << "[5.1] Dijkstra (Start=0) Distances: ";
    for (int d : dist) d == INT_MAX ? cout << "∞ " : cout << d << " ";
    cout << endl;

    // ✔️ Floyd (All-pairs shortest path)
    int n = 4;
    vector<vector<int>> floydEdges = {{0,1,2}, {0,2,5}, {1,2,1}, {1,3,3}, {2,3,2}};
    vector<vector<int>> distFloyd, pathFloyd;
    ShortestPath::Floyd(n, floydEdges, distFloyd, pathFloyd);
    cout << "[5.2] Floyd (0 -> 3) Shortest Distance: " << distFloyd[0][3] << endl;
}

void testSearch() {
    cout<<"\n======================================="<<endl;
    // ========== 测试 Unordered_Map_Limit ==========
    Unordered_Map_Limit<int, string> map_limit;
    map_limit.insert(1, "hello");
    map_limit[2] = "world";
    string val;
    if (map_limit.get(1, val)) cout << "map_limit[1] = " << val << endl;
    cout << "map_limit size = " << map_limit.size() << endl;

    // ========== 测试 Unordered_Map ==========
    Unordered_Map<string, int> map_chain;
    map_chain.insert("math", 95);
    map_chain["english"] = 92;
    cout << "map_chain[math] = " << map_chain.get("math") << endl;
    map_chain.erase("english");
    cout << "map_chain size = " << map_chain.size() << endl;

    // ========== 测试 Unordered_Set ==========
    Unordered_Set<int> set_test;
    set_test.insert(10);
    set_test.insert(20);
    set_test.insert(10); // 重复插入，自动去重
    cout << "set_test has 10? " << set_test.exist(10) << endl;
    set_test.erase(20);
    cout << "set_test size = " << set_test.size() << endl;
    cout<<"\n============================================"<<endl;
}
float quickRsqrt(float x) {
    long i;
    float x2, y;
    const float f = 1.5F;

    x2 = x * 0.5F;
    y = x;
    i = * (long *) (&y);
    i = 0x5f3759df - (i >> 1);
    y = * (float *) (&i);
    y = y * (f - (x2 * y * y));

    return y;
}

float quickSqrt(float x) {
    long i;
    float x2, y;

    x2 = x * 0.5F;
    y = x;
    i = * (long *) (&y);
    i = 0x1fc8a621 + (i >> 1);
    y = * (float *) (&i);

    y = y * 0.5f + x2 / y;
    y = y * 0.5f + x2 / y;
    y = y * 0.5f + x2 / y;

    return y * 0.5f + x2  / y;
}

#include <chrono>
#include <stdexcept>
using namespace std::chrono;

#include <chrono>
#include <vector>
#include <unordered_set>
#include <algorithm>
#include <stdexcept>
using namespace std::chrono;

void testRedBlackTree() {
    RedBlackTree<int> tree;

    cout << "=== Insert Fixed Test Data ===" << endl;
    auto start = high_resolution_clock::now();

    tree.insert(17);
    tree.insert(18);
    tree.insert(23);
    tree.insert(34);
    tree.insert(27);
    tree.insert(15);
    tree.insert(9);
    tree.insert(6);
    tree.insert(8);
    tree.insert(5);
    tree.insert(25);

    auto end = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(end - start);
    cout << "Insert 11 elements time cost: " << duration.count() << " us\n" << endl;

    tree.read();
    if (!tree.check()) {
        throw runtime_error("Balance check failed after insert");
    }

    cout << "\n=== Remove 25 ===" << endl;
    start = high_resolution_clock::now();
    tree.remove(25);
    end = high_resolution_clock::now();
    duration = duration_cast<microseconds>(end - start);
    cout << "Deletion time cost: " << duration.count() << " us\n" << endl;

    tree.read();
    if (!tree.check()) {
        throw runtime_error("Balance check failed after delete");
    }

    // ==============================================
    // 🔥 强化测试 1：清空树，重新插入 10000 个唯一随机数
    // ==============================================
    const int TEST_COUNT = 10000;
    cout << "\n=== Stress Test: Insert " << TEST_COUNT << " Unique Random Elements ===" << endl;

    unordered_set<int> uniqueSet;
    while (uniqueSet.size() < TEST_COUNT) {
        uniqueSet.insert(rand() % (TEST_COUNT * 10));
    }
    vector<int> uniqueNums(uniqueSet.begin(), uniqueSet.end());
//    random_shuffle(uniqueNums.begin(), uniqueNums.end());

    RedBlackTree<int> stressTree;
    start = high_resolution_clock::now();

    for (int v : uniqueNums) {
        stressTree.insert(v);
    }

    end = high_resolution_clock::now();
    duration = duration_cast<microseconds>(end - start);
    cout << "Total insertion time: " << duration.count() << " us" << endl;
    cout << "Average per insert:  " << 1.0 * duration.count() / TEST_COUNT << " us" << endl;

    if (!stressTree.check()) {
        throw runtime_error("Stress insert balance check failed");
    }

    // ==============================================
    // 🔥 强化测试 2：迭代器遍历
    // ==============================================
    cout << "\n=== Iterator Read Test ===" << endl;
    start = high_resolution_clock::now();
    vector<int> iterResult;
    for (int v : stressTree) {
        iterResult.push_back(v);
    }
    end = high_resolution_clock::now();
    duration = duration_cast<microseconds>(end - start);
    cout << "Read " << iterResult.size() << " elements in: " << duration.count() << " us" << endl;

    // ==============================================
    // 🔥 强化测试 3：随机顺序删除
    // ==============================================
    cout << "\n=== Stress Test: Delete " << TEST_COUNT << " Elements ===" << endl;
    random_shuffle(uniqueNums.begin(), uniqueNums.end());

    start = high_resolution_clock::now();
    for (int v : uniqueNums) {
        stressTree.remove(v);
    }
    end = high_resolution_clock::now();
    duration = duration_cast<microseconds>(end - start);

    cout << "Total deletion time: " << duration.count() << " us" << endl;
    cout << "Average per delete:  " << 1.0 * duration.count() / TEST_COUNT << " us" << endl;

    if (!stressTree.check()) {
        throw runtime_error("Stress delete balance check failed");
    }

    // ==============================================
    // 🔥 强化测试 4：公平对比 STL vector
    // ==============================================
    cout << "\n=== Compare with STL Vector ===" << endl;
    vector<int> vec;
    random_shuffle(uniqueNums.begin(), uniqueNums.end());

    start = high_resolution_clock::now();
    for (int v : uniqueNums) {
        vec.push_back(v);
    }
    end = high_resolution_clock::now();
    duration = duration_cast<microseconds>(end - start);
    cout << "Vector push_back " << TEST_COUNT << " elements: " << duration.count() << " us" << endl;

    cout << "\n=== Compare with AVL Vector ===" << endl;

    // ==============================================
    // 强化测试 5：对比AVL树
    // ==============================================

    AVLTree<int, int> avlTree;
    random_shuffle(uniqueNums.begin(), uniqueNums.end());

    start = high_resolution_clock::now();
    for (int v : uniqueNums) {
        avlTree.insert(v, v);
    }
    end = high_resolution_clock::now();
    duration = duration_cast<microseconds>(end - start);
    cout << "AVL INSERT " << TEST_COUNT << " elements: " << duration.count() << " us" << endl;

    // ==============================================
    // 强化测试 6：有序插入最坏情况测试（最严苛）
    // ==============================================
    cout << "\n=== Worst Case Test: Insert Sorted Elements ===" << endl;
    RedBlackTree<int> sortedTree;
    start = high_resolution_clock::now();
    for (int i = 1; i <= 5000; i++) {
        sortedTree.insert(i);
    }
    end = high_resolution_clock::now();
    duration = duration_cast<microseconds>(end - start);
    cout << "Insert 5000 sorted elements: " << duration.count() << " us" << endl;

    if (!sortedTree.check()) {
        throw runtime_error("Sorted insert balance check failed");
    }

    cout << "\n==================================" << endl;
    cout << "All tests passed successfully!" << endl;
    cout << "Your Red-Black Tree is PERFECT!" << endl;
    cout << "==================================" << endl;
}

float Sqrt(float x) {
    float ans = x;
    float last = 0;
    while (fabs(ans-last)> 1e-6) {
        last = ans;
        ans = (ans + x/ans) / 2;
    }
//    cout<<ans<<endl;
    return ans;
}

// 主函数
int main() {
    srand(time(nullptr));
//    testAVLTree();
//    testBTree();
//    testForestAndBinary();
//    testSort();
//    testBinarySearchTree();
//    testGeneralizedList();
//    testHaffman();
//    testDFS_BFS();
//    testMST();
//    testTopologicalSort();
//    testCriticalPath();
//    testShortestPath();
//    testSearch();
//    srand(time(nullptr));
//    BTree b(5);
//    BPlusTree b(5);
//    for (int i = 0;i<40;i++) {
//        int op=i<20?0:1;
//        if (op==0) {
//            int num = rand() % 20;
//            b.insert(num);
//            cout<<"Insert: "<<num<<endl;
//        } else {
//            int num = rand() % 20;
//            b.remove(num);
//            cout << "remove: " << num << endl;
//        }
//        b.printTree();
//        cout<<endl;
//        cout<<"============================================"<<endl;
//    }
//    b.printTree();

//    BTree b(5);
//    b.insert(1);
//    b.insert(2);
//    b.insert(2);
//    b.insert(3);
//    b.insert(4);
//    b.insert(5);
//    b.insert(6);
//    b.insert(7);
//    b.printTree();
//    cout<<endl<<endl;
//    b.remove(5);
//    b.printTree();
//    cout<<endl<<endl;
//    b.remove(1);
//    b.printTree();
//    cout<<endl<<endl;
//    b.remove(3);
//    b.printTree();
//    b.remove(7);
//    cout<<endl<<endl;
//    b.printTree();


//    b.insert(1);
//    b.insert(2);
//    b.insert(3);
//    b.insert(4);
//    b.insert(5);
//    b.insert(6);
//    b.insert(7);

//    for (int i = 0;i<40;i++) {
//        int val=rand() % 30;
//        b.insert(val);
//        b.printTree();
//        cout<<endl<<endl;
//    }
//
//    b.insert(1);
//    b.insert(2);
//    b.insert(3);
//    b.insert(5);
//    b.insert(4);
//    b.insert(9);
//    b.insert(6);
//    b.insert(7);
//    b.insert(8);
//    b.insert(10);
//    b.printTree();
//    b.remove(5);

//    b.printTree();

//    long cur = clock();
//
//    for (int i=1;i<10000000;i++) {
//        float x = i;
//        quickSqrt(x);
//    }
//
//    cout<<clock()-cur<<endl;

//    quickSqrt(2);1233

//    cout<<(127<<22)-(0x5f3759df)+(381<<22)<<endl;
//    cout<<0x1fc8a621<<endl;

    testRedBlackTree();
    return 0;
}