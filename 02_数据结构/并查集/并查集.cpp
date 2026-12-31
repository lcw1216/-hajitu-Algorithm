#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 点编号 1..n，按大小合并和路径压缩，均摊 O(α(n))
struct DSU{
    vector<int> fa,sz;
    DSU(int n):fa(n+1),sz(n+1,1){
        iota(fa.begin(),fa.end(),0);
    }
    int find(int x){
        if(fa[x]!=x) fa[x] = find(fa[x]);
        return fa[x];
    }
    // 已连通返回 false，否则合并并返回 true
    bool join(int x,int y){
        x = find(x);
        y = find(y);
        if(x==y) return false;
        if(sz[x]<sz[y]) swap(x,y);
        fa[y] = x;
        sz[x] += sz[y];
        return true;
    }
    int size(int x){return sz[find(x)];}
};

// 使用示例（放在 solve 里）
// DSU d(4);
// d.join(1,3);
// assert(d.find(1)==d.find(3) && d.size(1)==2);
