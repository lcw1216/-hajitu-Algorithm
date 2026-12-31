#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// fa 和 w 从 1 开始，根为 1，fa[1]=0。每次独立地把 y 挂到 x 下方
// 返回从根到任意点的最大点权和，含起终点。不能移动根，x 必须在 y 子树外
// DFS 序中子树连续，预处理子树内最大值和区间外最大值，建表 O(n)，查询 O(1)
struct MoveTree{
    vector<int> fa,L,R;
    vector<ll> sum,mx,pre,suf;
    MoveTree(const vector<int>& parent,const vector<ll>& w):fa(parent){
        int n = fa.size()-1;
        vector<vector<int>> child(n+1);
        for(int i=2;i<=n;i++) child[fa[i]].push_back(i);
        L.resize(n+1);
        R.resize(n+1);
        sum.resize(n+1);
        mx.resize(n+1);
        pre.assign(n+2,LLONG_MIN);
        suf = pre;
        vector<int> st = {1},ord(n+1);
        for(int i=1;i<=n;i++){
            int u = st.back();
            st.pop_back();
            ord[i] = u;
            L[u] = R[u] = i;
            mx[u] = sum[u] = sum[fa[u]]+w[u];
            pre[i] = max(pre[i-1],sum[u]);
            for(int v:child[u]) st.push_back(v);
        }
        for(int i=n;i>=1;i--){
            int u = ord[i],p = fa[u];
            suf[i] = max(suf[i+1],sum[u]);
            R[p] = max(R[p],R[u]);
            mx[p] = max(mx[p],mx[u]);
        }
    }
    ll query(int y,int x) const{
        assert(y!=1 && (L[x]<L[y] || L[x]>R[y]));
        ll inside = mx[y]-sum[fa[y]]+sum[x];
        return max({inside,pre[L[y]-1],suf[R[y]+1]});
    }
};

// 使用示例（放在 solve 里）
// MoveTree t({0,0,1,1},{0,1,2,3});
// assert(t.query(2,3)==6);
// assert(t.query(2,1)==4); // 上次移动不保留
