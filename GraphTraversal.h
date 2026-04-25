//
// Created by HP on 2025/12/28.
//

#ifndef 大二期末_GRAPHTRAVERSAL_H
#define 大二期末_GRAPHTRAVERSAL_H
#include <vector>
#include <queue>
#include <iostream>
#include <functional>
#include <unordered_set>
#include "Union.h"
using namespace std;


class GraphTraversal {
public:
    // 深度优先搜索（DFS）- 邻接矩阵实现
    static void DFS_AM(const vector<vector<int>>& graph, int startIdx, vector<bool>& visited, void (*visit)(int)) {
        if (visited[startIdx]) return;
        visited[startIdx] = true;
        visit(startIdx);
        for (int i = 0; i < graph[startIdx].size(); ++i) {
            if (graph[startIdx][i] == 1) {
                DFS_AM(graph, i, visited, visit);
            }
        }
    }
    // 深度优先搜索（DFS）- 邻接表实现
    static void DFS_AL(const vector<vector<int>>& graph, int startIdx, vector<bool>& visited, void (*visit)(int)) {
        if (visited[startIdx]) return;
        visited[startIdx] = true;
        visit(startIdx);
        for (int nxt: graph[startIdx]) {
            DFS_AL(graph, nxt, visited, visit);
        }
    }

    // 广度优先搜索（BFS）- 邻接矩阵实现
    static void BFS_AM(const vector<vector<int>>& graph, int startIdx, vector<bool>& visited, void (*visit)(int)) {
        queue<int> q;
        q.push(startIdx);
        while (!q.empty()) {
            int cur = q.front();
            q.pop();
            if (visited[cur]) continue;
            visited[cur] = true;
            visit(cur);
            for (int i = 0; i < graph[cur].size(); ++i) {
                if (graph[cur][i] == 1) {
                    q.push(i);
                }
            }
        }
    }
    // 广度优先搜索（BFS）- 邻接表实现
    static void BFS_AL(const vector<vector<int>>& graph, int startIdx, vector<bool>& visited, void (*visit)(int)) {
        queue<int> q;
        q.push(startIdx);
        while (!q.empty()) {
            int cur = q.front();
            q.pop();
            if (visited[cur]) continue;
            visited[cur] = true;
            visit(cur);
            for (int nxt: graph[cur]) {
                q.push(nxt);
            }
        }
    }

    // 全图遍历（处理非连通图）
    static void traverseAll_AM(const vector<vector<int>>& graph, void (*visit)(int)) {
        vector<bool> visited(graph.size(), false);
        for (int i = 0; i < graph.size(); ++i) {
            if (!visited[i]) {
                BFS_AM(graph, i, visited, visit);
            }
        }
    }
    static void traverseAll_AL(const vector<vector<int>>& graph, void (*visit)(int)) {
        vector<bool> visited(graph.size(), false);
        for (int i = 0; i < graph.size(); ++i) {
            if (!visited[i]) {
                BFS_AL(graph, i, visited, visit);
            }
        }
    }
};

class GraphConnectivity {
public:
//    static void Prim(const vector<vector<pair<int, int>>>& graph) {
//        if (graph.empty()) return; // Return directly for empty graph
//        int n = graph.size();      // Total number of vertices
//        vector<vector<int>> resEdges; // Store edges of Minimum Spanning Tree {u, v, weight}
//        vector<bool> inMST(n, false); // Mark if a vertex is added to MST set
//        long long totalWeight = 0;    // Total weight of MST (use long long to prevent overflow)
//
//        // Start building MST from vertex 0 (any starting vertex is optional for Prim's algorithm)
//        inMST[0] = true;
//        // MST requires exactly n-1 edges, loop for n-1 times (more efficient than while)
//        for (int cnt = 0; cnt < n - 1; ++cnt) {
//            int minWeight = INT_MAX;
//            int u = -1, v = -1;      // Record two endpoints of the edge with minimum weight
//
//            // Traverse all vertices that have been added to MST set
//            for (int i = 0; i < n; ++i) {
//                if (!inMST[i]) continue; // Skip vertices not in MST set
//
//                // Traverse all adjacent edges of vertex i
//                for (auto& edge : graph[i]) {
//                    int neighbor = edge.first;  // Adjacent vertex number
//                    int weight = edge.second;   // Weight of the edge
//                    // Core condition: neighbor not in MST & smaller edge weight
//                    if (!inMST[neighbor] && weight < minWeight) {
//                        minWeight = weight;
//                        u = i;
//                        v = neighbor;
//                    }
//                }
//            }
//
//            // Boundary check: no valid edge found → the graph is disconnected, MST does not exist
//            if (minWeight == INT_MAX) {
//                cout << "The graph is disconnected, Minimum Spanning Tree does not exist!" << endl;
//                return;
//            }
//
//            // Add the minimum weight edge to result, add vertex v to MST set
//            resEdges.push_back({u, v, minWeight});
//            totalWeight += minWeight;
//            inMST[v] = true;
//        }
//
//        // Output edges and total weight of MST
//        cout << "Edges of Minimum Spanning Tree (start vertex  end vertex)：" << endl;
//        for (auto& e : resEdges) {
//            cout << e[0] << " " << e[1] << endl;
//        }
//        cout << "Total weight of Minimum Spanning Tree: " << totalWeight << endl;
//    }

    static void Prim(const vector<vector<pair<int, int>>>& graph) {
        int n=graph.size();
        vector<int> inMST(n, false);
        vector<int> minAdj(n,0);
        vector<int> minWeight(n, INT_MAX);

        vector<vector<int>> minWeights(n, vector<int>(n, INT_MAX));
        for (int i=0;i<n;i++){
            for (auto& edge:graph[i]) {
                minWeights[i][edge.first] = edge.second;
            }
        }

        inMST[0] = true;
        for (int i=0;i<n;i++){
            minWeight[i] = minWeights[0][i];
        }

        vector<vector<int>> resEdges;
        long long totalWeight = 0;

        for (int cnt=0;cnt<n-1;cnt++){
            int minW = INT_MAX;
            int u=-1;
            for (int i=0;i<n;i++){
                if (!inMST[i] && minWeight[i] < minW){
                    minW = minWeight[i];
                    u = i;
                }
            }
            inMST[u] = true;
            resEdges.push_back({minAdj[u],u});
            totalWeight += minW;
            for (int i=0;i<n;i++){
                if (!inMST[i] && minWeights[u][i] < minWeight[i]){
                    minWeight[i] = minWeights[u][i];
                    minAdj[i] = u;
                }
            }
        }

        for (auto& edge: resEdges) {
            cout<<edge[0] << " " << edge[1] << endl;
        }
        cout << totalWeight << endl;
    }

/**
 * 使用Kruskal算法计算最小生成树的函数
 */
    static void Kruskal(int n,vector<vector<int>>& edges) {
        sort(edges.begin(), edges.end(), [](vector<int>& a, vector<int>& b) {
            return a[2] < b[2];
        });
        Union uf(n);
        vector<vector<int>> resEdges;
        long long totalWeight = 0;
        for (auto& edge: edges) {
            if (uf.isConnected(edge[0], edge[1])) continue;
            uf.join(edge[0], edge[1]);
            resEdges.push_back(edge);
            totalWeight += edge[2];
        }
        for (auto& edge: resEdges) {
            cout<<edge[0] << " " << edge[1] << endl;
        }
        cout << totalWeight << endl;
    }
};

class DAGApplications {
public:
    // 1. 拓扑排序（邻接表实现，返回拓扑序列）
    static vector<int> topologicalSort(const vector<vector<int>>& graph) {
        vector<int> inDegrees(graph.size(), 0);
        vector<int> res;
        for (int i=0;i<graph.size();i++){
            for (int j:graph[i]){
                inDegrees[j]++;
            }
        }
        queue<int> q;
        for (int i = 0; i < inDegrees.size(); ++i) {
            if (inDegrees[i] == 0) {
                q.push(i);
            }
        }
        while (!q.empty()) {
            int cur = q.front();
            q.pop();
            res.push_back(cur);
            for (int nxt: graph[cur]) {
                inDegrees[nxt]--;
                if (inDegrees[nxt] == 0) {
                    q.push(nxt);
                }
            }
        }
        return res;
    }

    // 2. 关键路径（AOE网，邻接表实现）
    // 参数：graph=AOE网，criticalEdges=存储关键边（v1,v2），edgeCount=关键边数量
    static void criticalPath(const vector<vector<pair<int, int>>>& graph, vector<vector<int>>& criticalEdges, int& projectTime) {
        int n=graph.size();
        vector<int> inDegrees(graph.size(), 0);
        for (int i=0;i<graph.size();i++){
            for (auto [j, w] : graph[i]){
                inDegrees[j]++;
            }
        }

        vector<int> VE(n,0);

        queue<int> q;
        int c=0;
        for (int i = 0; i < inDegrees.size(); ++i) {
            if (inDegrees[i] == 0) {
                q.push(i);
                VE[i] = 0;
            }
        }

        while (!q.empty()) {
            int cur=q.front();
            q.pop();
            c++;

            for (auto [nxt, w]:graph[cur]){
                inDegrees[nxt]--;
                if (inDegrees[nxt] == 0) {
                    q.push(nxt);
                }
                VE[nxt]=max(VE[nxt],VE[cur]+w);
            }
        }

        if (c != n) {
            cout << "The graph is not a DAG." << endl;
            return;
        }

        vector<int> VL(n,INT_MAX);
        vector<int> outDegrees(graph.size(), 0);
        vector<vector<pair<int, int>>> reverseGraph(n);
        for (int i=0;i<graph.size();i++){
            for (auto [j, w] : graph[i]){
                outDegrees[i]++;
                reverseGraph[j].push_back({i,w});
            }
        }

        projectTime=0;

        for (int i = 0; i < outDegrees.size(); ++i) {
            if (outDegrees[i] == 0) {
                q.push(i);
                VL[i]=VE[i];
                projectTime=max(projectTime,VL[i]);
            }
        }

        while (!q.empty()) {
            int cur=q.front();
            q.pop();

            for (auto [pre, w]:reverseGraph[cur]){
                outDegrees[pre]--;
                if (outDegrees[pre]== 0) {
                    q.push(pre);
                }
                VL[pre]=min(VL[pre],VL[cur]-w);
            }
        }

        for (int i=0;i<n;i++){
            for (auto [j, w]:graph[i]){
                if (VE[i]+w==VL[j]){
                    criticalEdges.push_back({i,j});
                }
            }
        }
    }
};

class ShortestPath {
public:
    // 2. 单源最短路径 - Dijkstra算法（邻接表实现）
    static void Dijkstra(const vector<vector<pair<int, int>>>& graph, int startIdx, vector<int>& dist) {
        dist.resize(graph.size(), INT_MAX);
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
        pq.emplace(0,startIdx);
        dist[startIdx]=0;
        while (!pq.empty()) {
            auto [d, cur] = pq.top();
            pq.pop();
            if (d > dist[cur]) continue;
            for (auto [nxt, w]: graph[cur]) {
                if (dist[cur] + w<dist[nxt]) {
                    dist[nxt] = dist[cur] + w;
                    pq.emplace(dist[nxt], nxt);
                }
            }
        }
    }

    static void ExamDijkstra(const vector<vector<pair<int, int>>>& graph, int startIdx, vector<int>& dist) {
        int n=graph.size();
        dist.resize(n, INT_MAX);
        vector<vector<int>> minDist(n, vector<int>(n, INT_MAX));
        for (int i=0;i<n;i++){
            for (auto& edge:graph[i]) {
                minDist[i][edge.first] = edge.second;
            }
            minDist[i][i]=0;
        }

        for (int i=0;i<n;i++) {
            dist[i]=minDist[startIdx][i];
        }

        for (int i=0;i<n;i++){
            cout<<dist[i]<<" ";
        }

        vector<bool> visited(n, false);

        for (int i=0;i<n;i++){
            int minIdx=-1;
            int minVal=INT_MAX;
            for (int j=0;j<n;j++){
                if (!visited[j] && dist[j]<minVal){
                    minIdx=j;
                    minVal=dist[j];
                }
            }
            if (minIdx==-1) break;
            visited[minIdx]=true;
            for (auto& [j,w]:graph[minIdx]){
                if (dist[minIdx]+w<dist[j]) {
                    dist[j]=dist[minIdx]+w;
                }
            }
            for (int i=0;i<n;i++){
                cout<<dist[i]<<" ";
            }
        }
    }

    // 3. 多源最短路径 - Floyd算法（邻接矩阵实现）
    // 参数：graph=带权图，dist=存储任意两点间最短路径长度，path=存储路径中间节点
    static void Floyd(int n,const vector<vector<int>>& edges, vector<vector<int>>& dist, vector<vector<int>>& path) {
        dist.resize(n,vector<int>(n,INT_MAX));
        path.resize(n,vector<int>(n,-1));

        for (int i=0;i<n;i++) {
            dist[i][i]=0;
        }
        for (auto& edge:edges){
            dist[edge[0]][edge[1]]=edge[2];
            path[edge[0]][edge[1]]=-2;
        }
        for (int k=0;k<n;k++){
            for (int i=0;i<n;i++) {
                for (int j = 0; j < n; j++) {
                    if (dist[i][k]!=INT_MAX && dist[k][j]!=INT_MAX && dist[i][j] > dist[i][k] + dist[k][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                        path[i][j] = k;
                    }
                }
            }
        }
    }

    // 辅助接口：打印最短路径（从源点start到终点end）
    static void printPath(int start, int end, vector<vector<int>>& paths, vector<int>& path) {
        if (start==end) {
            path.push_back(start);
            return;
        }
        int mid=paths[start][end];
        if (mid==-1){
            cout<<"Not reachable"<<endl;
            return;
        }
        if (mid==-2){
            path.push_back(start);
            path.push_back(end);
            return;
        }
        printPath(start,mid,paths,path);
        path.pop_back();
        printPath(mid,end,paths,path);
    }
};
#endif //大二期末_GRAPHTRAVERSAL_H