#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 无向树 1..n，双向加边，O(n) 非递归
// 子树对应闭区间 [in[u],out[u]]，order[i] 是第 i 个访问的点
// centers 存全部重心，删除重心后最大连通块大小不超过 n/2
struct TreeOrder{
    vector<int> in,out,order,centers;
    TreeOrder(const vector<vector<int>>& g,int root=1){
        int n = g.size()-1;
        in.resize(n+1);
        out.resize(n+1);
        order.resize(n+1);
        vector<int> fa(n+1),sz(n+1,1),mx(n+1),st = {root};
        for(int i=1;i<=n;i++){
            int u = st.back();
            st.pop_back();
            in[u] = i;
            order[i] = u;
            for(int v:g[u]) if(v!=fa[u]){
                fa[v] = u;
                st.push_back(v);
            }
        }
        for(int i=n;i>=1;i--){
            int u = order[i],p = fa[u];
            out[u] = i+sz[u]-1;
            if(max(mx[u],n-sz[u])<=n/2) centers.push_back(u);
            sz[p] += sz[u];
            mx[p] = max(mx[p],sz[u]);
        }
    }
};

// 使用示例（放在 solve 里）
// TreeOrder t({{},{2},{1,3},{2}});
// assert(t.centers==vector<int>({2}));
// assert(t.out[2]-t.in[2]+1==2);
