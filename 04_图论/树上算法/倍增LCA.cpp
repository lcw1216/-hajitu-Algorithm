#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 无权树，点编号 1..n，g 大小 n+1，每条边双向加入
// 预处理 O(n log n)，每次查询 O(log n)
struct LCA{
    vector<int> dep;
    vector<vector<int>> up; // up[j][u] 是 u 向上走 2^j 步的祖先，0 表示不存在

    LCA(const vector<vector<int>>& g,int root=1){
        int n = g.size()-1,len = 1;
        while((1LL<<len)<=n) len++;
        dep.resize(n+1);
        up.assign(len,vector<int>(n+1));
        queue<int> q;
        q.push(root);
        while(!q.empty()){
            int u = q.front();
            q.pop();
            for(int v:g[u]){
                if(v==up[0][u]) continue;
                dep[v] = dep[u]+1;
                up[0][v] = u;
                for(int j=1;j<len;j++) up[j][v] = up[j-1][up[j-1][v]];
                q.push(v);
            }
        }
    }

    // u 向上走 k 步，越过根返回 0，k=0 返回自己
    int jump(int u,int k) const{
        if(k<0 || k>dep[u]) return 0;
        for(int j=0;k;j++,k>>=1) if(k&1) u = up[j][u];
        return u;
    }

    // 返回 u 和 v 的最近公共祖先
    int lca(int u,int v) const{
        if(dep[u]<dep[v]) swap(u,v);
        u = jump(u,dep[u]-dep[v]);
        if(u==v) return u;
        for(int j=(int)up.size()-1;j>=0;j--){
            if(up[j][u]==up[j][v]) continue;
            u = up[j][u];
            v = up[j][v];
        }
        return up[0][u];
    }

    // 返回路径上的边数
    int dist(int u,int v) const{
        return dep[u]+dep[v]-2*dep[lca(u,v)];
    }
};

// 使用示例（放在 solve 里）
// vector<vector<int>> g = {{},{2},{1,3,4},{2},{2}};
// LCA t(g);
// assert(t.lca(3,4)==2 && t.dist(1,4)==2);
// assert(t.jump(3,2)==1 && t.jump(3,3)==0);
