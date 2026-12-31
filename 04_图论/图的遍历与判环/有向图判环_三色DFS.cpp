#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 有向图，点 1..n，g[u] 存出边终点。检查所有分量，包含自环，O(n+m)
bool has_cycle(const vector<vector<int>>& g){
    vector<int> color(g.size()),pos(g.size()),st;
    for(int s=1;s<(int)g.size();s++) if(!color[s]){
        color[s] = 1;
        st.push_back(s);
        while(!st.empty()){
            int u = st.back();
            if(pos[u]==(int)g[u].size()){
                color[u] = 2;
                st.pop_back();
                continue;
            }
            int v = g[u][pos[u]++];
            if(color[v]==1) return true; // 指向当前 DFS 路径上的点
            if(!color[v]){
                st.push_back(v);
                color[v] = 1;
            }
        }
    }
    return false;
}

// 使用示例（放在 solve 里）
// assert(has_cycle({{},{},{3},{2}}));
// assert(!has_cycle({{},{2},{}}));
