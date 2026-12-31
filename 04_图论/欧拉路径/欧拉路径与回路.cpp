#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 点 1..n，每条边传一次，默认无向，传 true 表示有向。允许重边、自环
// 返回经过每条边恰好一次的点序列，无解返回空，零条边返回 {1}。O(n+m)
vector<int> euler_path(int n,const vector<pair<int,int>>& edges,bool directed=false){
    int m = edges.size(),s = m ? edges[0].first : 1,cnt = 0;
    vector<vector<pair<int,int>>> g(n+1);
    vector<int> d(n+1),used(m),ans;
    for(int i=0;i<m;i++){
        auto [u,v] = edges[i];
        g[u].push_back({v,i});
        if(!directed) g[v].push_back({u,i});
        d[u]++;
        d[v] += directed ? -1 : 1;
    }
    for(int i=1;i<=n;i++){
        if(directed && abs(d[i])>1) return {};
        if(directed ? d[i]==1 : d[i]%2==1){
            s = i;
            cnt++;
        }
    }
    if(cnt>(directed ? 1 : 2)) return {};
    vector<int> st = {s};
    while(!st.empty()){
        int u = st.back();
        if(g[u].empty()){
            ans.push_back(u);
            st.pop_back();
        }else{
            auto [v,i] = g[u].back();
            g[u].pop_back();
            if(used[i]) continue;
            used[i] = 1;
            st.push_back(v);
        }
    }
    if((int)ans.size()!=m+1) return {}; // 有边没走到
    reverse(ans.begin(),ans.end());
    return ans;
}

// 使用示例（放在 solve 里）
// auto path = euler_path(3,{{1,2},{2,3}},true);
// assert(path==vector<int>({1,2,3}));
