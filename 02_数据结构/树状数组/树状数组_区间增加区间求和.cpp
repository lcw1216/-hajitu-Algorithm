#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 初始全零，1..n 闭区间加和求和，均为 O(log n)。中间乘积需在 ll 内
struct RangeBIT{
    int n;
    vector<ll> a,b;
    RangeBIT(int n):n(n),a(n+1),b(n+1){}
    // 维护差分 d[i] 及 (i-1)*d[i]
    void change(int i,ll x){
        assert(i>0);
        for(int j=i;j<=n;j+=j&-j){
            a[j] += x;
            b[j] += x*(i-1);
        }
    }
    void add(int l,int r,ll x){
        change(l,x);
        if(r<n) change(r+1,-x);
    }
    ll pre(int i) const{
        ll sum = 0;
        for(int j=i;j;j-=j&-j) sum += a[j]*i-b[j];
        return sum;
    }
    ll query(int l,int r) const{return pre(r)-pre(l-1);}
};

// 使用示例（放在 solve 里）
// RangeBIT t(4);
// t.add(2,4,3000000000LL);
// t.add(3,3,-1);
// assert(t.query(1,3)==5999999999LL);
