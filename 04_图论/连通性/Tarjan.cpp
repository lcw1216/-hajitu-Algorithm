#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 原题 https://www.nowcoder.com/practice/d53b2057ae8a4eaf8155447f6b709361
// 有向图 g 和点权 w 均从 1 开始，每个强连通分量恰选一个点
// 返回 {最小总权,最优方案数模 1e9+7}，O(n+m)，递归版深链注意栈空间
pair<ll,ll> tarjan_cost(const vector<vector<int>>& g,const vector<ll>& w){
    int n = g.size()-1,timer = 0;
    vector<int> dfn(n+1),low(n+1),st,in(n+1);
    ll sum = 0,ways = 1;
    function<void(int)> dfs = [&](int u){
        dfn[u] = low[u] = ++timer;
        st.push_back(u);
        in[u] = 1;
        for(int v:g[u]){
            if(!dfn[v]){
                dfs(v);
                low[u] = min(low[u],low[v]);
            }else if(in[v]) low[u] = min(low[u],dfn[v]);
        }
        if(low[u]!=dfn[u]) return;
        ll mn = LLONG_MAX,cnt = 0;
        while(true){
            int v = st.back();
            st.pop_back();
            in[v] = 0;
            if(w[v]<mn) mn = w[v],cnt = 0;
            if(w[v]==mn) cnt++;
            if(v==u) break;
        }
        sum += mn;
        ways = ways*cnt%1000000007;
    };
    for(int i=1;i<=n;i++) if(!dfn[i]) dfs(i);
    return {sum,ways};
}

// 使用示例（放在 solve 里）
// auto [cost,ways] = tarjan_cost({{},{2},{1,3},{}},{0,2,2,5});
// assert(cost==7 && ways==2);
