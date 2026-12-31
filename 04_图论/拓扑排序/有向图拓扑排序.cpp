#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// g 大小 n+1，点编号 1..n，g[u] 存所有从 u 出发的终点
// 返回拓扑序，边 u -> v 表示 u 在 v 前面。结果长度小于 n 表示有环
// 每次删除一个入度为 0 的点，时间 O(n+m)
vector<int> topo(const vector<vector<int>>& g){
    int n = g.size()-1;
    vector<int> deg(n+1),ans;
    queue<int> q;
    for(int u=1;u<=n;u++)
        for(int v:g[u]) deg[v]++;
    for(int i=1;i<=n;i++) if(!deg[i]) q.push(i);
    while(!q.empty()){
        int u = q.front();
        q.pop();
        ans.push_back(u);
        for(int v:g[u]) if(--deg[v]==0) q.push(v);
    }
    return ans;
}

// 使用示例（放在 solve 里）
// vector<vector<int>> g(4);
// g[1].push_back(2);
// g[2].push_back(3);
// assert(topo(g) == vector<int>({1,2,3}));
// g[3].push_back(1);
// assert(topo(g).size() < 3);
