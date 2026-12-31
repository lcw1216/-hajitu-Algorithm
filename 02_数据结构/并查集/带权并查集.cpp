#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 维护差值关系，编号 1..n，所有差值及中间计算需在 ll 范围内
// 按大小合并并压缩路径，单次均摊 O(α(n))
struct WeightedDSU{
    vector<int> fa,sz;
    vector<ll> d; // d[x] = 值[x] - 值[父亲]
    WeightedDSU(int n):fa(n+1),sz(n+1,1),d(n+1){
        iota(fa.begin(),fa.end(),0);
    }

    int find(int x){
        if(fa[x]==x) return x;
        int p = fa[x];
        fa[x] = find(p);
        d[x] += d[p]; // 压缩后改为相对根的差值
        return fa[x];
    }

    // 加入 值[y]-值[x]=w，矛盾时返回 false，保留已有关系
    bool join(int x,int y,ll w){
        int a = find(x),b = find(y);
        if(a==b) return d[y]-d[x]==w;
        ll delta = w+d[x]-d[y]; // 值[b]-值[a]
        if(sz[a]<sz[b]){
            swap(a,b);
            delta = -delta;
        }
        fa[b] = a;
        d[b] = delta;
        sz[a] += sz[b];
        return true;
    }

    // 已连通时把 值[y]-值[x] 写入 ans，否则返回 false
    bool query(int x,int y,ll& ans){
        int a = find(x),b = find(y);
        if(a!=b) return false;
        ans = d[y]-d[x];
        return true;
    }
};

// 使用示例（放在 solve 里）
// WeightedDSU t(3);
// t.join(1,2,5);
// t.join(2,3,-2);
// ll ans;
// bool ok = t.query(1,3,ans);
// assert(ok && ans==3);
// assert(!t.join(1,3,4)); // 与已有关系矛盾
