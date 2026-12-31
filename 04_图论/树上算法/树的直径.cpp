#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 非负权无向树，点 1..n，双向加 {终点,边权}。返回 {直径长度,两端点}，O(n)
tuple<ll,int,int> diameter(const vector<vector<pair<int,ll>>>& g){
    auto farthest = [&](int s){
        vector<tuple<int,int,ll>> st = {{s,0,0}};
        pair<ll,int> best = {0,s};
        while(!st.empty()){
            auto [u,p,d] = st.back();
            st.pop_back();
            if(d>best.first) best = {d,u};
            for(auto [v,w]:g[u]) if(v!=p) st.push_back({v,u,d+w});
        }
        return best;
    };
    int u = farthest(1).second;
    auto [d,v] = farthest(u);
    return {d,u,v};
}

// 使用示例（放在 solve 里）
// vector<vector<pair<int,ll>>> g = {{},{{2,5000000000LL}},{{1,5000000000LL}}};
// auto [len,u,v] = diameter(g);
// assert(len==5000000000LL && u!=v);
