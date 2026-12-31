#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// g 大小 n+1，点编号 1..n，g[u] 存出边终点，无向边双向加
// 返回起点 s 到各点的最少边数，不可达为 -1。时间 O(n+m)
vector<int> bfs(const vector<vector<int>>& g,int s){
    vector<int> d(g.size(),-1);
    queue<int> q;
    d[s] = 0;
    q.push(s);
    while(!q.empty()){
        int u = q.front();
        q.pop();
        for(int v:g[u]){
            if(d[v]!=-1) continue; // 第一次到达就是最短路
            d[v] = d[u]+1;
            q.push(v);
        }
    }
    return d;
}

// 使用示例（放在 solve 里）
// vector<vector<int>> g(5);
// g[1].push_back(2);
// g[2].push_back(3);
// auto d = bfs(g,1);
// assert(d[3]==2 && d[4]==-1);
