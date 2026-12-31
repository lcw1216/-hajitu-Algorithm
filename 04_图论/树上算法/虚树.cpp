#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 无向无权树 1..n，预处理 O(n log n)。每次只访问关键点和必要的 LCA
struct VirtualTree{
    vector<int> in,out,dep;
    vector<vector<int>> up;
    VirtualTree(const vector<vector<int>>& g,int root=1):in(g.size()),out(g.size()),dep(g.size()){
        int h = 1,timer = 0;
        while((1LL<<h)<(ll)g.size()) h++;
        up.assign(h,vector<int>(g.size(),root));
        vector<int> st = {root};
        while(!st.empty()){
            int u = st.back();
            st.pop_back();
            if(u<0){out[-u] = timer; continue;}
            in[u] = ++timer;
            st.push_back(-u);
            for(int v:g[u]) if(v!=up[0][u]){
                up[0][v] = u;
                dep[v] = dep[u]+1;
                for(int j=1;j<h;j++) up[j][v] = up[j-1][up[j-1][v]];
                st.push_back(v);
            }
        }
    }
    bool ancestor(int u,int v) const{return in[u]<=in[v] && in[v]<=out[u];}
    int lca(int u,int v) const{
        if(ancestor(u,v)) return u;
        for(int j=(int)up.size()-1;j>=0;j--)
            if(!ancestor(up[j][u],v)) u = up[j][u];
        return up[0][u];
    }
    // 返回 {虚树根,边表}，边为 {父,子,原树距离}，沿用原编号。空集根为 0
    // 需要保留原根时把它也加入 keys，k 个关键点 O(k log k+k log n)
    pair<int,vector<tuple<int,int,int>>> build(vector<int> keys) const{
        if(keys.empty()) return {0,{}};
        auto cmp = [&](int x,int y){return in[x]<in[y];};
        sort(keys.begin(),keys.end(),cmp);
        int k = keys.size();
        for(int i=1;i<k;i++) keys.push_back(lca(keys[i-1],keys[i]));
        sort(keys.begin(),keys.end(),cmp);
        keys.erase(unique(keys.begin(),keys.end()),keys.end());
        vector<int> st;
        vector<tuple<int,int,int>> edges;
        for(int u:keys){
            while(!st.empty() && !ancestor(st.back(),u)) st.pop_back();
            if(!st.empty()) edges.emplace_back(st.back(),u,dep[u]-dep[st.back()]);
            st.push_back(u);
        }
        return {keys[0],edges};
    }
};

// 使用示例（放在 solve 里）
// VirtualTree t({{},{2},{1,3,4},{2},{2}});
// auto [root,edges] = t.build({3,4,3});
// assert(root==2 && edges.size()==2);
