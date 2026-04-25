//
// Created by HP on 2025/12/28.
//

#ifndef 大二期末_GENERALIZEDLIST_H
#define 大二期末_GENERALIZEDLIST_H

#include <cmath>
#include <iostream>
#include <vector>
using namespace std;

class GeneralizedList {
private:
    struct GLNode {
        int tag; // 0 atom, 1 list
        union {
            char atom;
            vector<GLNode*>* sub;
        };
        GLNode(char c) : tag(0), atom(c) {}
        GLNode() : tag(1), sub(new vector<GLNode*>()) {}
        ~GLNode() { if(tag==1) delete sub; }
    };

    GLNode* head = nullptr;

public:
    ~GeneralizedList(){ clear(head); }

    void create(string s){
        int i=0;
        clear(head);
        head = parse(s, i);
    }

    void print(){ print(head);cout<<endl; }

    int length(){ return head && head->tag==1 ? head->sub->size() : 1; }

    int depth(){ return depth(head); }

private:
    void clear(GLNode* p){
        if(!p) return;
        if(p->tag==1){
            for(auto x:*p->sub) clear(x);
        }
        delete p;
    }

    GLNode* parse(string& s, int& i){
        if(s[i]=='('){
            i++; // skip '('
            GLNode* p=new GLNode();
            while(s[i]!=')'){
                p->sub->push_back(parse(s,i));
                if(s[i]==',') i++;
            }
            i++; // skip ')'
            return p;
        }else{
            return new GLNode(s[i++]);
        }
    }

    void print(GLNode* p){
        if(!p) return;
        if(p->tag==0) cout<<p->atom;
        else{
            cout<<"(";
            for(int i=0;i<p->sub->size();i++){
                print((*p->sub)[i]);
                if(i+1<p->sub->size()) cout<<",";
            }
            cout<<")";
        }
    }

    int depth(GLNode* p){
        if(!p) return 0;
        if(p->tag==0) return 1;
        int mx=0;
        for(auto x:*p->sub) mx=max(mx,depth(x));
        return mx+1;
    }
};


#endif //大二期末_GENERALIZEDLIST_H
