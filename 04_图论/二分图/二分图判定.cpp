#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 无向图双向加边，编号 1..n，支持不连通图。时间 O(n+m)
// 返回大小 n+1 的颜色数组，0 和 1 表示两侧，无法二染色返回空数组
vector<int> bipartite(const vector<vector<int>>& g){
    vector<int> color(g.size(),-1);
    queue<int> q;
    for(int s=1;s<(int)g.size();s++){
        if(color[s]!=-1) continue;
        color[s] = 0;
        q.push(s);
        while(!q.empty()){
            int u = q.front();
            q.pop();
            for(int v:g[u]){
                if(color[v]==color[u]) return {};
                if(color[v]!=-1) continue;
                color[v] = color[u]^1;
                q.push(v);
            }
        }
    }
    return color;
}

// 使用示例（放在 solve 里）
// vector<vector<int>> g = {{},{2},{1,3},{2}};
// auto c = bipartite(g);
// assert(!c.empty() && c[1]==c[3]);
// g[1].push_back(3);
// g[3].push_back(1);
// assert(bipartite(g).empty());
