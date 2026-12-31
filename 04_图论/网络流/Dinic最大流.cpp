#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 点编号 1..n，容量非负，源汇不同，总流量在 ll 内
// 有向边按原方向加一次，run 会修改残量网络，返回本次增加的流量
// 一般图 O(n^2*m)，深层图注意递归栈
struct Dinic{
    struct Edge{int v; ll cap;};
    vector<Edge> e;
    vector<vector<int>> g;
    vector<int> dep,cur;
    Dinic(int n):g(n+1),dep(n+1),cur(n+1){}
    void add(int u,int v,ll cap){
        g[u].push_back(e.size());
        e.push_back({v,cap});
        g[v].push_back(e.size());
        e.push_back({u,0});
    }
    bool bfs(int s,int t){
        fill(dep.begin(),dep.end(),-1);
        dep[s] = 0;
        queue<int> q;
        q.push(s);
        while(!q.empty()){
            int u = q.front();
            q.pop();
            for(int i:g[u]){
                auto [v,c] = e[i];
                if(c && dep[v]<0){
                    dep[v] = dep[u]+1;
                    q.push(v);
                }
            }
        }
        return dep[t]>=0;
    }
    ll dfs(int u,int t,ll f){
        if(u==t) return f;
        for(int& j=cur[u];j<(int)g[u].size();j++){
            int i = g[u][j],v = e[i].v;
            if(!e[i].cap || dep[v]!=dep[u]+1) continue;
            ll x = dfs(v,t,min(f,e[i].cap));
            if(x){
                e[i].cap -= x;
                e[i^1].cap += x;
                return x;
            }
        }
        return 0;
    }
    ll run(int s,int t){
        ll ans = 0;
        while(bfs(s,t)){
            fill(cur.begin(),cur.end(),0);
            while(ll f=dfs(s,t,LLONG_MAX)) ans += f;
        }
        return ans;
    }
};

// 使用示例（放在 solve 里）
// Dinic d(4);
// d.add(1,2,5);
// d.add(2,4,3);
// d.add(1,4,2);
// ll ans = d.run(1,4);
// assert(ans==5);
