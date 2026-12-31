#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 无权树，1..n 双向加边。返回 {每个节点到全树距离和,所有最优点}，O(n)
pair<vector<ll>,vector<int>> tree_median(const vector<vector<int>>& g){
    int n = g.size()-1;
    vector<int> order = {1},fa(n+1),sz(n+1,1),best;
    vector<ll> sum(n+1);
    for(int i=0;i<n;i++){
        int u = order[i];
        for(int v:g[u]) if(v!=fa[u]){
            fa[v] = u;
            order.push_back(v);
        }
    }
    for(int i=n-1;i>0;i--){
        int u = order[i];
        sz[fa[u]] += sz[u];
        sum[1] += sz[u]; // 每条边贡献其下方的节点数
    }
    for(int u:order) if(u!=1) sum[u] = sum[fa[u]]+n-2LL*sz[u];
    ll mn = *min_element(sum.begin()+1,sum.end());
    for(int i=1;i<=n;i++) if(sum[i]==mn) best.push_back(i);
    return {sum,best};
}

// 使用示例（放在 solve 里）
// auto [sum,best] = tree_median({{},{2},{1,3},{2}});
// assert(best==vector<int>({2}) && sum[2]==2);
