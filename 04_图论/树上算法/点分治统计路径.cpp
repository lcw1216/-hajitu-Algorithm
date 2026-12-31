#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 无向带权树，点 1..n，双向加入 {终点,边权}。统计距离恰为 K 的无序不同点对
// 距离与差值需在 ll 内，允许负边。期望 O(n log n)，额外空间 O(n)
ll centroid_pairs(const vector<vector<pair<int,ll>>>& g,ll K){
    int n = g.size()-1;
    vector<int> removed(n+1),fa(n+1),sz(n+1),todo = {1};
    ll ans = 0;
    while(!todo.empty()){
        int s = todo.back();
        todo.pop_back();
        vector<int> ord = {s};
        fa[s] = 0;
        for(int i=0;i<(int)ord.size();i++){
            int u = ord[i];
            sz[u] = 1;
            for(auto [v,w]:g[u]) if(v!=fa[u] && !removed[v]){
                fa[v] = u;
                ord.push_back(v);
            }
        }
        int c = s,total = ord.size();
        for(int i=total-1;i>=0;i--){
            int u = ord[i],mx = total-sz[u];
            for(auto [v,w]:g[u]) if(!removed[v] && v!=fa[u]) mx = max(mx,sz[v]);
            if(mx<=total/2) c = u;
            if(fa[u]) sz[fa[u]] += sz[u];
        }
        removed[c] = 1;
        unordered_map<ll,int> cnt = {{0,1}}; // 重心本身
        for(auto [v,w]:g[c]) if(!removed[v]){
            todo.push_back(v);
            vector<tuple<int,int,ll>> q = {{v,c,w}};
            for(int i=0;i<(int)q.size();i++){
                auto [u,p,d] = q[i];
                auto it = cnt.find(K-d);
                if(it!=cnt.end()) ans += it->second;
                for(auto [x,y]:g[u]) if(x!=p && !removed[x]) q.emplace_back(x,u,d+y);
            }
            // 整棵子树查完才加入，避免把同侧路径算进来
            for(auto [u,p,d]:q) cnt[d]++;
        }
    }
    return ans;
}

// 使用示例（放在 solve 里）
// vector<vector<pair<int,ll>>> g = {{},{{2,1},{3,1}},{{1,1}},{{1,1}}};
// assert(centroid_pairs(g,2)==1 && centroid_pairs(g,1)==2);
