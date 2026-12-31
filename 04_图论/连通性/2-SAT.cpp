#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// n 个布尔变量 1..n，add(i,a,j,b) 表示 (x[i]==a) 或 (x[j]==b)
// 两遍迭代 DFS 求强连通分量，时间和空间 O(n+子句数)
struct TwoSAT{
    int n;
    vector<vector<int>> g,rev;
    TwoSAT(int n):n(n),g(2*n),rev(2*n){}
    void add(int i,bool a,int j,bool b){
        int u = 2*(i-1)+a,v = 2*(j-1)+b;
        // 否定 u 推出 v，否定 v 推出 u
        g[u^1].push_back(v);
        rev[v].push_back(u^1);
        g[v^1].push_back(u);
        rev[u].push_back(v^1);
    }
    // 无解返回空数组，有解返回一组 0/1 赋值，位置 0 不用
    vector<int> solve() const{
        vector<int> vis(2*n),ord,id(2*n),ans(n+1);
        for(int s=0;s<2*n;s++) if(!vis[s]){
            vector<int> st = {s};
            while(!st.empty()){
                int u = st.back();
                st.pop_back();
                if(u<0){ord.push_back(~u); continue;}
                if(vis[u]) continue;
                vis[u] = 1;
                st.push_back(~u);
                for(int v:g[u]) if(!vis[v]) st.push_back(v);
            }
        }
        reverse(ord.begin(),ord.end());
        int cnt = 0;
        for(int s:ord) if(!id[s]){
            vector<int> st = {s};
            id[s] = ++cnt;
            while(!st.empty()){
                int u = st.back();
                st.pop_back();
                for(int v:rev[u]) if(!id[v]){
                    id[v] = cnt;
                    st.push_back(v);
                }
            }
        }
        for(int i=1;i<=n;i++){
            int u = 2*(i-1);
            if(id[u]==id[u+1]) return {};
            ans[i] = id[u+1]>id[u];
        }
        return ans;
    }
};

// 使用示例（放在 solve 里）
// TwoSAT t(2);
// t.add(1,true,1,true); // 强制 x1 为真
// t.add(1,false,2,true);
// auto a = t.solve();
// assert(!a.empty() && a[1] && a[2]);
