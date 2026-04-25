//
// Created by HP on 2026/1/7.
//

#ifndef 大二期末_TRIE_H
#define 大二期末_TRIE_H
#include <vector>
#include <string>
using namespace std;

struct TrieNode{
    vector<TrieNode*> children;
    TrieNode* fail;
    bool isEnd;
    TrieNode(){
        children.resize(26);
        fail = nullptr;
        isEnd = false;
    }
};

class Trie {
    TrieNode* root;
public:
    Trie() {
        root = new TrieNode();
    }

    ~Trie() {

    }

    void dfsDel(TrieNode* node){
        for (int i = 0; i < 26; i++){
            if (node->children[i] != nullptr){
                dfsDel(node->children[i]);
            }
        }
        delete node;
    }

    void insert(string word) {
        TrieNode* node = root;
        for (char c : word) {
            int index = c - 'a';
            if (node->children[index] == nullptr) {
                node->children[index] = new TrieNode();
            }
            node = node->children[index];
        }
        node->isEnd = true;
    }

    bool search(string word) {
        TrieNode* node = root;
        for (char c : word) {
            int index = c - 'a';
            if (node->children[index] == nullptr) {
                return false;
            }
            node = node->children[index];
        }
        return node->isEnd;
    }


    bool startsWith(string prefix) {
        TrieNode* node = root;
        for (char c : prefix) {
            int index = c - 'a';
            if (node->children[index] == nullptr) {
                return false;
            }
            node = node->children[index];
        }
        return true;
    }

    void build(TrieNode* node){
        if (node == nullptr){
            return;
        }
        TrieNode* fail = node->fail;
        for (int i=0;i<26;i++) {
            if (node->children[i] != nullptr) {
                if (fail->children[i]!= nullptr) {
                    node->children[i]->fail = fail->children[i];
                } else {
                    TrieNode* cur = fail;
                    while (cur != nullptr&&cur->children[i] == nullptr) {
                        cur= cur->fail;
                    }
                    if (cur != nullptr) {
                        node->children[i]->fail = cur->children[i];
                    } else {
                        node->children[i]->fail = root;
                    }
                }
                build(node->children[i]);
            }
        }
    }

    void init() {
        root->fail= nullptr;
        for (int i=0;i<26;i++) {
            if (root->children[i] != nullptr) {
                root->children[i]->fail = root;
                build(root->children[i]);
            }
        }
    }
};


#endif //大二期末_TRIE_H
