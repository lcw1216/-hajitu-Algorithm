#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 无向树 1..n，双向加边。返回 {子树大小,父亲编号}，根的父亲为 0，O(n)
pair<vector<int>,vector<int>> subtree_size(const vector<vector<int>>& g,int root=1){
    vector<int> fa(g.size()),sz(g.size(),1),ord = {root};
    sz[0] = 0;
    for(int i=0;i<(int)ord.size();i++){
        int u = ord[i];
        for(int v:g[u]) if(v!=fa[u]){
            fa[v] = u;
            ord.push_back(v);
        }
    }
    for(int i=(int)ord.size()-1;i>0;i--){
        int u = ord[i];
        sz[fa[u]] += sz[u];
    }
    return {sz,fa};
}

// 使用示例（放在 solve 里）
// auto [sz,fa] = subtree_size({{},{2},{1}});
// assert(sz[1]==2 && sz[2]==1 && fa[2]==1);
