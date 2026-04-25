//
// Created by HP on 2025/12/27.
//

#ifndef 大二期末_UNION_H
#define 大二期末_UNION_H
#include <vector>
using namespace std;


class Union {
    vector<int> father;
    int n;
public:
    Union(int n) : father(n), n(n) {
        for (int i = 0; i < n; ++i) {
            father[i] = i;
        }
    }

    int find(int x) {
        if (father[x] == x) {
            return x;
        }
        father[x] = find(father[x]);
        return father[x];
    }

    void join(int x, int y) {
        int fx = find(x);
        int fy = find(y);
        if (fx != fy) {
            father[fx] = fy;
        }
    }

    bool isConnected(int x, int y) {
        return find(x) == find(y);
    }
};

#endif //大二期末_UNION_H
