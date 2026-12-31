#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 树上启发式合并，统计每个子树内不同颜色数。无向树 g 和颜色 color 均从 1 开始
// 迭代版 O(n log n)，空间 O(n)。换题时修改 change 和保存答案的部分
vector<int> subtree_colors(const vector<vector<int>>& g,const vector<int>& color,int root=1){
    int n = g.size()-1;
    vector<int> fa(n+1),sz(n+1,1),son(n+1),in(n+1),ord,st = {root};
    sz[0] = 0;
    while(!st.empty()){
        int u = st.back();
        st.pop_back();
        in[u] = ord.size();
        ord.push_back(u);
        for(int v:g[u]) if(v!=fa[u]){
            fa[v] = u;
            st.push_back(v);
        }
    }
    for(int i=n-1;i>0;i--){
        int u = ord[i],p = fa[u];
        sz[p] += sz[u];
        if(sz[u]>sz[son[p]]) son[p] = u;
    }
    auto a = color;
    sort(a.begin(),a.end());
    vector<int> id(n+1),cnt(n+1),ans(n+1);
    for(int i=1;i<=n;i++) id[i] = lower_bound(a.begin(),a.end(),color[i])-a.begin();
    int distinct = 0;
    auto change = [&](int u,int delta){
        int& c = cnt[id[u]];
        if(!c) distinct++;
        c += delta;
        if(!c) distinct--;
    };
    auto scan = [&](int u,int delta){
        for(int i=in[u];i<in[u]+sz[u];i++) change(ord[i],delta);
    };
    // 轻儿子先算后清空，重儿子最后算且保留，退出节点时再加回轻子树
    vector<pair<int,bool>> events = {{root,true}};
    while(!events.empty()){
        auto [u,keep] = events.back();
        events.pop_back();
        if(u>0){
            events.emplace_back(-u,keep);
            if(son[u]) events.emplace_back(son[u],true);
            for(int v:g[u]) if(v!=fa[u] && v!=son[u]) events.emplace_back(v,false);
        }else{
            u = -u;
            for(int v:g[u]) if(v!=fa[u] && v!=son[u]) scan(v,1);
            change(u,1);
            ans[u] = distinct;
            if(!keep) scan(u,-1);
        }
    }
    return ans;
}

// 使用示例（放在 solve 里）
// auto ans = subtree_colors({{},{2,3},{1},{1}},{0,5,7,5});
// assert(ans[1]==2 && ans[2]==1);
