#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// 0 1 2检查是否有自环
bool dfs(int u,vector<int>& c,vector<vector<int>>& b){
    c[u] = 1;
    for(int x:b[u]){
        if(c[x]==1) return true;
        if(c[x]==0 && dfs(x,c,b))return true;
    }
    c[u] = 2;
    return false;
}
