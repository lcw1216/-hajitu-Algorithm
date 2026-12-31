#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 无向树 1..n，根为 1，ops 中 {u,v,w} 表示路径加 w，初值全 0
// 默认返回每个点的值，edge=true 时 ans[x] 表示 x 与父亲之间的边权
// 倍增求 LCA，时间 O((n+q)log n)
vector<ll> tree_diff(const vector<vector<int>>& g,const vector<tuple<int,int,ll>>& ops,bool edge=false){
    int n = g.size()-1,h = 1;
    while((1LL<<h)<=n) h++;
    vector<vector<int>> up(h,vector<int>(n+1));
    vector<int> dep(n+1),ord = {1};
    for(int i=0;i<n;i++){
        int u = ord[i];
        for(int v:g[u]) if(v!=up[0][u]){
            up[0][v] = u;
            dep[v] = dep[u]+1;
            ord.push_back(v);
        }
    }
    for(int j=1;j<h;j++) for(int i=1;i<=n;i++)
        up[j][i] = up[j-1][up[j-1][i]];
    auto lca = [&](int u,int v){
        if(dep[u]<dep[v]) swap(u,v);
        for(int j=h-1;j>=0;j--) if(dep[u]-dep[v]>=(1<<j)) u = up[j][u];
        if(u==v) return u;
        for(int j=h-1;j>=0;j--) if(up[j][u]!=up[j][v]){
            u = up[j][u];
            v = up[j][v];
        }
        return up[0][u];
    };
    vector<ll> ans(n+1);
    for(auto [u,v,w]:ops){
        int p = lca(u,v);
        ans[u] += w;
        ans[v] += w;
        ans[p] -= w;
        ans[edge ? p : up[0][p]] -= w;
    }
    for(int i=n-1;i>0;i--) ans[up[0][ord[i]]] += ans[ord[i]];
    ans[0] = 0;
    return ans;
}

// 使用示例（放在 solve 里）
// vector<vector<int>> g = {{},{2,3},{1},{1}};
// auto a = tree_diff(g,{{2,3,5}});
// auto b = tree_diff(g,{{2,3,5}},true);
// assert(a[1]==5 && b[1]==0 && b[2]==5);
