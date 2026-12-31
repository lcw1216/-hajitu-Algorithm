#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 左侧 1..n，右侧 1..m，g 大小 n+1，只加左到右的边
// 返回 {最大匹配数,右侧匹配表}，match[v] 为右点 v 对应的左点，0 表示未匹配
// 适合中小规模无权二分图，时间 O(n*边数+n+m)
pair<int,vector<int>> max_match(const vector<vector<int>>& g,int m){
    vector<int> match(m+1),vis(m+1);
    int ans = 0,turn = 0;
    function<bool(int)> dfs = [&](int u){
        for(int v:g[u]){
            if(vis[v]==turn) continue;
            vis[v] = turn;
            // 如果右点已占用，尝试让原来的左点换一个搭档
            if(!match[v] || dfs(match[v])){
                match[v] = u;
                return true;
            }
        }
        return false;
    };
    for(int i=1;i<(int)g.size();i++){
        turn++;
        if(dfs(i)) ans++;
    }
    return {ans,match};
}

// 使用示例（放在 solve 里）
// vector<vector<int>> g(3);
// g[1] = {1,2};
// g[2] = {1};
// auto [cnt,match] = max_match(g,2);
// assert(cnt==2 && match[1]==2 && match[2]==1);
