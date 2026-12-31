#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 无向树，点编号 1..n，g 大小 n+1，双向加边。O(n) 建树，无递归
// 负责把路径和子树转成区间，可以配合任意线段树或树状数组
struct HLD{
    vector<int> fa,dep,sz,son,top,dfn,rev;
    HLD(const vector<vector<int>>& g,int root=1){
        int n = g.size()-1;
        fa.resize(n+1);
        dep.resize(n+1);
        sz.assign(n+1,1);
        sz[0] = 0;
        son.resize(n+1);
        top.resize(n+1);
        dfn.resize(n+1);
        rev.resize(n+1);
        // 先求父亲与深度，逆序统计子树大小和重儿子
        vector<int> order = {root};
        for(int i=0;i<n;i++){
            int u = order[i];
            for(int v:g[u]) if(v!=fa[u]){
                fa[v] = u;
                dep[v] = dep[u]+1;
                order.push_back(v);
            }
        }
        for(int i=n-1;i>0;i--){
            int v = order[i],u = fa[v];
            sz[u] += sz[v];
            if(sz[v]>sz[son[u]]) son[u] = v;
        }
        // 沿重链连续编号，较深节点的轻儿子优先出栈，保证子树连续
        int timer = 0;
        stack<int> st;
        st.push(root);
        while(!st.empty()){
            int head = st.top();
            st.pop();
            for(int u=head;u;u=son[u]){
                top[u] = head;
                dfn[u] = ++timer;
                rev[timer] = u;
                for(int v:g[u]) if(v!=fa[u] && v!=son[u]) st.push(v);
            }
        }
    }

    // 返回以 u 为根的子树对应的闭区间，下标从 1 开始
    pair<int,int> subtree(int u) const{
        return {dfn[u],dfn[u]+sz[u]-1};
    }

    // 将 u 到 v 的所有点（含两端）拆成 O(log n) 个互不重叠的闭区间
    // 区间不保证沿路径顺序，适合求和、最值、区间加
    vector<pair<int,int>> path(int u,int v) const{
        vector<pair<int,int>> ans;
        while(top[u]!=top[v]){
            if(dep[top[u]]<dep[top[v]]) swap(u,v);
            ans.push_back({dfn[top[u]],dfn[u]});
            u = fa[top[u]];
        }
        if(dep[u]>dep[v]) swap(u,v);
        ans.push_back({dfn[u],dfn[v]});
        return ans;
    }
};

// 使用示例（放在 solve 里）
// vector<vector<int>> g = {{},{2,3},{1,4},{1},{2}};
// HLD t(g);
// vector<ll> w = {0,10,20,30,40},pre(5);
// for(int i=1;i<=4;i++) pre[i] = pre[i-1]+w[t.rev[i]];
// ll sum = 0;
// for(auto [l,r]:t.path(4,3)) sum += pre[r]-pre[l-1];
// assert(sum == 100);
// auto [l,r] = t.subtree(2);
// assert(pre[r]-pre[l-1] == 60);
// // 有修改时，按 a[t.dfn[u]]=w[u] 建线段树，把前缀和查询换成区间查询
