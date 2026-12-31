#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 无权树 1..n，双向加边。迭代欧拉序 + ST 表，预处理 O(n log n)，查询 O(1)
struct EulerLCA{
    vector<int> dep,pos,lg;
    vector<vector<int>> st;
    int shallow(int a,int b) const{return dep[a]<dep[b] ? a : b;}
    EulerLCA(const vector<vector<int>>& g,int root=1):dep(g.size()),pos(g.size()){
        vector<int> path = {root},cur(g.size()),tour = {root};
        while(!path.empty()){
            int u = path.back();
            if(cur[u]==(int)g[u].size()){
                path.pop_back();
                if(!path.empty()) tour.push_back(path.back());
                continue;
            }
            int v = g[u][cur[u]++];
            if(path.size()>1 && v==path[path.size()-2]) continue;
            dep[v] = dep[u]+1;
            pos[v] = tour.size();
            tour.push_back(v);
            path.push_back(v);
        }
        int n = tour.size();
        lg.resize(n+1);
        for(int i=2;i<=n;i++) lg[i] = lg[i/2]+1;
        st.push_back(tour);
        for(int j=1;j<=lg[n];j++){
            int len = 1<<j;
            st.emplace_back(n-len+1);
            for(int i=0;i<=n-len;i++)
                st[j][i] = shallow(st[j-1][i],st[j-1][i+len/2]);
        }
    }
    int lca(int u,int v) const{
        int l = pos[u],r = pos[v];
        if(l>r) swap(l,r);
        int k = lg[r-l+1];
        return shallow(st[k][l],st[k][r-(1<<k)+1]);
    }
    int dist(int u,int v) const{return dep[u]+dep[v]-2*dep[lca(u,v)];}
    // 额外允许 a,b 之间免费双向通行一次，不修改树
    int shortcut(int u,int v,int a,int b) const{
        return min({dist(u,v),dist(u,a)+dist(b,v),dist(u,b)+dist(a,v)});
    }
};

// 使用示例（放在 solve 里）
// EulerLCA t({{},{2,3},{1},{1}});
// assert(t.lca(2,3)==1 && t.dist(2,3)==2);
// assert(t.shortcut(2,3,1,3)==1);
