#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 点 1..n，源汇不同，整数容量非负，允许负费用，初始网络不能有负费用环
// 每轮 SPFA 找最便宜的增广路，最坏 O(F*n*m)，F 为流量，适合小图
// 路径费用绝对值小于 2^60，总费用及中间运算需在 ll 内
struct MinCostFlow{
    struct Edge{int v; ll cap,w;};
    vector<Edge> e;
    vector<vector<int>> g;
    MinCostFlow(int n):g(n+1){}
    // 从 u 到 v，容量 cap，每单位费用 w
    void add(int u,int v,ll cap,ll w){
        g[u].push_back(e.size());
        e.push_back({v,cap,w});
        g[v].push_back(e.size());
        e.push_back({u,0,-w});
    }
    // 返回 {实际流量,最小费用}，可指定流量上限，调用后保留残量网络
    pair<ll,ll> run(int s,int t,ll limit=LLONG_MAX){
        ll flow = 0,cost = 0;
        while(flow<limit){
            vector<ll> d(g.size(),1LL<<60);
            vector<int> pre(g.size(),-1),in(g.size());
            queue<int> q;
            q.push(s);
            d[s] = 0;
            while(!q.empty()){
                int u = q.front();
                q.pop();
                in[u] = 0;
                for(int i:g[u]){
                    auto [v,c,w] = e[i];
                    if(!c || d[v]<=d[u]+w) continue;
                    d[v] = d[u]+w;
                    pre[v] = i;
                    if(!in[v]){
                        q.push(v);
                        in[v] = 1;
                    }
                }
            }
            if(pre[t]<0) break;
            ll f = limit-flow;
            for(int v=t;v!=s;v=e[pre[v]^1].v) f = min(f,e[pre[v]].cap);
            for(int v=t;v!=s;v=e[pre[v]^1].v){
                e[pre[v]].cap -= f;
                e[pre[v]^1].cap += f;
            }
            flow += f;
            cost += f*d[t];
        }
        return {flow,cost};
    }
};

// 使用示例（放在 solve 里）
// MinCostFlow t(3);
// t.add(1,2,2,-1);
// t.add(2,3,2,3);
// t.add(1,3,1,5);
// auto [flow,cost] = t.run(1,3);
// assert(flow==3 && cost==9);
