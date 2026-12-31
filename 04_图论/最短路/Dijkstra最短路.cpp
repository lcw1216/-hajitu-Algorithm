#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 点编号 1..n，g[u] 存 {终点,非负边权}。返回 s 到各点的距离
// 不可达为 LLONG_MAX，要求有限最短距离严格小于该值。O(n+m log(m+1))
vector<ll> dijkstra(const vector<vector<pair<int,ll>>>& g,int s=1){
    vector<ll> d(g.size(),LLONG_MAX);
    priority_queue<pair<ll,int>,vector<pair<ll,int>>,greater<>> q;
    d[s] = 0;
    q.push({0,s});
    while(!q.empty()){
        auto [du,u] = q.top();
        q.pop();
        if(du!=d[u]) continue;
        for(auto [v,w]:g[u]){
            if(w>=d[v]-du) continue; // 先作差比较，避免 du+w 溢出
            d[v] = du+w;
            q.push({d[v],v});
        }
    }
    return d;
}

// 使用示例（放在 solve 里）
// vector<vector<pair<int,ll>>> g(5);
// g[1].push_back({2,2000000000});
// g[2].push_back({3,2000000000});
// auto d = dijkstra(g);
// assert(d[3]==4000000000LL && d[4]==LLONG_MAX);
