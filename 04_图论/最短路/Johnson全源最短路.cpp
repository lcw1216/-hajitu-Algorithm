#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 有向图 1..n，边为 {起点,终点,权值}。有负环返回空矩阵，否则不可达为 INF
// 势能、重赋权和距离运算使用 __int128，返回的有限距离须在 (-INF,INF) 内
// 时间 O(n*(n+m)*log(n+m+1))，含答案空间 O(n²+m)，适合稀疏图
const ll JOHNSON_INF = 1LL<<62;
vector<vector<ll>> johnson(int n,const vector<tuple<int,int,ll>>& edges){
    using I = __int128;
    // 所有点初值为 0，相当于从超级源点连零权边
    vector<I> h(n+1);
    for(int i=1;i<=n;i++){
        bool changed = false;
        for(auto [u,v,w]:edges) if(h[v]>h[u]+w){
            h[v] = h[u]+w;
            changed = true;
        }
        if(!changed) break;
        if(i==n) return {};
    }
    vector<vector<pair<int,I>>> g(n+1);
    for(auto [u,v,w]:edges) g[u].push_back({v,w+h[u]-h[v]});
    vector<vector<ll>> ans(n+1,vector<ll>(n+1,JOHNSON_INF));
    const I inf = I(1)<<120;
    for(int s=1;s<=n;s++){
        vector<I> d(n+1,inf);
        priority_queue<pair<I,int>,vector<pair<I,int>>,greater<>> q;
        d[s] = 0;
        q.push({0,s});
        while(!q.empty()){
            auto [du,u] = q.top();
            q.pop();
            if(du!=d[u]) continue;
            ans[s][u] = du-h[s]+h[u];
            for(auto [v,w]:g[u]) if(d[v]>du+w){
                d[v] = du+w;
                q.push({d[v],v});
            }
        }
    }
    return ans;
}

// 使用示例（放在 solve 里）
// auto d = johnson(3,{{1,2,-3},{2,3,5},{1,3,4}});
// assert(!d.empty() && d[1][3]==2 && d[3][1]==JOHNSON_INF);
// assert(johnson(2,{{1,2,-2},{2,1,1}}).empty());
