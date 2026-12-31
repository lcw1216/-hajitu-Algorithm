#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 点编号 1..n，g[u] 存 {终点,边权}，边权只能为 0 或 1
// 返回 s 到各点的最短距离，不可达为 -1。时间 O(n+m)
vector<int> bfs01(const vector<vector<pair<int,int>>>& g,int s){
    vector<int> d(g.size(),-1),vis(g.size());
    deque<int> q;
    d[s] = 0;
    q.push_back(s);
    while(!q.empty()){
        int u = q.front();
        q.pop_front();
        if(vis[u]) continue;
        vis[u] = 1;
        for(auto [v,w]:g[u]){
            if(d[v]!=-1 && d[v]<=d[u]+w) continue;
            d[v] = d[u]+w;
            // 免费边优先处理，花费 1 的边排到队尾
            if(w==0) q.push_front(v);
            else q.push_back(v);
        }
    }
    return d;
}

// 使用示例（放在 solve 里）
// vector<vector<pair<int,int>>> g(4);
// g[1] = {{2,1},{3,0}};
// g[3].push_back({2,0});
// auto d = bfs01(g,1);
// assert(d[2]==0); // 1 -> 3 -> 2
