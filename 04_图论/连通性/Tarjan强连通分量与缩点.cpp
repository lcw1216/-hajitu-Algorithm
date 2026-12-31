#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 有向图 g[1..n]，返回 {每个点的分量编号,去重后的缩点图}
// 分量从 1 开始，沿缩点图的边编号递减。O(n+m)，深链注意递归栈
pair<vector<int>,vector<vector<int>>> scc(const vector<vector<int>>& g){
    int n = g.size()-1,timer = 0,cnt = 0;
    vector<int> dfn(n+1),low(n+1),id(n+1),st;
    function<void(int)> dfs = [&](int u){
        low[u] = dfn[u] = ++timer;
        st.push_back(u);
        for(int v:g[u]){
            if(!dfn[v]){
                dfs(v);
                low[u] = min(low[u],low[v]);
            }else if(!id[v]) low[u] = min(low[u],dfn[v]);
        }
        if(low[u]!=dfn[u]) return;
        cnt++;
        while(true){
            int v = st.back();
            st.pop_back();
            id[v] = cnt;
            if(u==v) break;
        }
    };
    for(int i=1;i<=n;i++) if(!dfn[i]) dfs(i);
    vector<vector<int>> dag(cnt+1),group(cnt+1);
    vector<int> last(cnt+1);
    for(int i=1;i<=n;i++) group[id[i]].push_back(i);
    for(int x=1;x<=cnt;x++)
        for(int u:group[x]) for(int v:g[u]){
            int y = id[v];
            if(x==y || last[y]==x) continue;
            last[y] = x;
            dag[x].push_back(y);
        }
    return {id,dag};
}

// 使用示例（放在 solve 里）
// auto [id,dag] = scc({{},{2},{1,3},{}});
// assert(id[1]==id[2] && dag[id[1]][0]==id[3]);
