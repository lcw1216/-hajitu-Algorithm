#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 无向图 1..n，双向加入 {终点,边权}，允许负权。返回最小生成树总权，不连通返回 nullopt
// 时间 O(n+m log(m+1))，权值累加须在 ll 内
optional<ll> prim(const vector<vector<pair<int,ll>>>& g){
    vector<int> used(g.size());
    priority_queue<pair<ll,int>,vector<pair<ll,int>>,greater<>> q;
    q.push({0,1});
    int cnt = 0;
    ll sum = 0;
    while(!q.empty()){
        auto [w,u] = q.top();
        q.pop();
        if(used[u]) continue;
        used[u] = 1;
        cnt++;
        sum += w;
        for(auto [v,c]:g[u]) if(!used[v]) q.push({c,v});
    }
    if(cnt!=(int)g.size()-1) return nullopt;
    return sum;
}

// 使用示例（放在 solve 里）
// vector<vector<pair<int,ll>>> g = {{},{{2,-3}},{{1,-3}}};
// assert(prim(g)==-3);
// g.emplace_back();
// assert(!prim(g));
