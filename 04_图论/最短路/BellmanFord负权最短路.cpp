#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// n 个点编号 1..n，边为 {起点,终点,权值}，可有负边
// 返回 {起点 s 能否到达负环,距离数组}，有负环时不要使用距离数组
// 无负环时不可达为 BF_INF。要求 n*最大绝对边权 < BF_INF
const ll BF_INF = 1LL<<60;
pair<bool,vector<ll>> bellman_ford(int n,const vector<tuple<int,int,ll>>& edges,int s){
    vector<ll> d(n+1,BF_INF);
    d[s] = 0;
    // 每轮多允许走一条边，第 n 轮仍能变短说明存在可达负环
    // 时间 O(n*(n+m))，空间 O(n)
    for(int i=1;i<=n;i++){
        auto nd = d;
        for(auto [u,v,w]:edges){
            if(d[u]!=BF_INF) nd[v] = min(nd[v],d[u]+w);
        }
        if(nd==d) return {false,d};
        d.swap(nd);
    }
    return {true,{}};
}

// 使用示例（放在 solve 里）
// vector<tuple<int,int,ll>> e = {{1,2,5},{2,3,-3}};
// auto [neg,d] = bellman_ford(4,e,1);
// assert(!neg && d[3]==2 && d[4]==BF_INF);
// e.push_back({3,2,1});
// assert(bellman_ford(4,e,1).first);
