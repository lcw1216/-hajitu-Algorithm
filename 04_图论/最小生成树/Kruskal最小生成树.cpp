#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 无向图，点编号 1..n，n>=1，每条边只放一次，允许负权、重边
struct Edge{
    int u,v;
    ll w;
};

// 返回 {是否连通,最小生成树权值}，不连通时第二项为最小生成森林权值
// 按边权从小到大连接不同集合，O(m log m)
pair<bool,ll> kruskal(int n,vector<Edge> edges){
    vector<int> fa(n+1),sz(n+1,1);
    iota(fa.begin(),fa.end(),0);
    auto find_root = [&](int x){
        while(fa[x]!=x){
            fa[x] = fa[fa[x]];
            x = fa[x];
        }
        return x;
    };
    sort(edges.begin(),edges.end(),[](const Edge& a,const Edge& b){
        return a.w<b.w;
    });
    ll ans = 0;
    int cnt = 0;
    for(auto [u,v,w]:edges){
        int x = find_root(u),y = find_root(v);
        if(x==y) continue;
        if(sz[x]<sz[y]) swap(x,y);
        fa[y] = x;
        sz[x] += sz[y];
        ans += w;
        if(++cnt == n-1) break;
    }
    return {cnt==n-1,ans};
}

// 使用示例（放在 solve 里）
// auto [ok,sum] = kruskal(3,{{1,2,4},{2,3,2},{1,3,1}});
// assert(ok && sum == 3);
// assert(!kruskal(3,{{1,2,1}}).first);
