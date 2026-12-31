#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 无向图 1..n，每条边只传一次，支持重边和不连通图，忽略自环
// cut[u] 判割点，bridge[i] 判输入第 i 条边（从 0 开始）
// blocks 存每个点双的点集，孤立点单列。edge_id[u] 是删桥后的边双编号
// O(n+m)，深链注意递归栈
struct LowLink{
    vector<int> cut,bridge,edge_id;
    vector<vector<int>> blocks;
    LowLink(int n,const vector<pair<int,int>>& edges):cut(n+1),bridge(edges.size()),edge_id(n+1){
        vector<vector<pair<int,int>>> g(n+1);
        for(int i=0;i<(int)edges.size();i++){
            auto [u,v] = edges[i];
            if(u==v) continue;
            g[u].push_back({v,i});
            g[v].push_back({u,i});
        }
        vector<int> dfn(n+1),low(n+1),st;
        int timer = 0,cnt = 0;
        function<void(int,int)> dfs = [&](int u,int from){
            dfn[u] = low[u] = ++timer;
            st.push_back(u);
            int son = 0;
            for(auto [v,i]:g[u]){
                if(i==from) continue; // 只跳过原边的反向边
                if(dfn[v]){
                    low[u] = min(low[u],dfn[v]);
                    continue;
                }
                dfs(v,i);
                son++;
                low[u] = min(low[u],low[v]);
                if(low[v]>dfn[u]) bridge[i] = 1;
                if(low[v]>=dfn[u]){
                    if(from!=-1 || son>1) cut[u] = 1;
                    blocks.push_back({u});
                    do{
                        blocks.back().push_back(st.back());
                        st.pop_back();
                    }while(blocks.back().back()!=v);
                }
            }
        };
        for(int i=1;i<=n;i++) if(!dfn[i]){
            dfs(i,-1);
            st.pop_back();
            if(g[i].empty()) blocks.push_back({i});
        }
        for(int i=1;i<=n;i++) if(!edge_id[i]){
            edge_id[i] = ++cnt;
            st.push_back(i);
            while(!st.empty()){
                int u = st.back();
                st.pop_back();
                for(auto [v,j]:g[u]) if(!bridge[j] && !edge_id[v]){
                    edge_id[v] = cnt;
                    st.push_back(v);
                }
            }
        }
    }
};

// 使用示例（放在 solve 里）
// LowLink t(4,{{1,2},{2,3},{3,1},{3,4}});
// assert(t.cut[3] && t.bridge[3] && t.blocks.size()==2);
// assert(t.edge_id[1]!=t.edge_id[4]);
