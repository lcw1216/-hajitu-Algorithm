#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 解 x ≡ a[i] (mod m[i])，等长数组，正模数可以不互质，允许负余数
// 返回 {最小非负解,最小正周期}，无解 {-1,0}，周期超出 ll {-2,0}
// 每次合并用扩展欧几里得，k 个方程时间 O(k log 最大模数)
pair<ll,ll> excrt(const vector<ll>& a,const vector<ll>& m){
    using I = __int128;
    ll x = 0,M = 1;
    for(int i=0;i<(int)m.size();i++){
        // 求 M*t ≡ a[i]-x (mod m[i])，先判断公因数能否整除右边
        ll u = M%m[i],v = m[i];
        I p = 1,q = 0;
        while(v){
            ll k = u/v;
            u %= v;
            swap(u,v);
            p -= k*q;
            swap(p,q);
        }
        I diff = (I)a[i]-x;
        if(diff%u) return {-1,0};
        ll mod = m[i]/u;
        if(M>LLONG_MAX/mod) return {-2,0};
        ll t = diff/u%mod*p%mod;
        if(t<0) t += mod;
        x += M*t;
        M *= mod;
    }
    return {x,M};
}

// 使用示例（放在 solve 里）
// auto [x,period] = excrt({2,5},{6,9});
// assert(x==14 && period==18);
// assert(excrt({0,1},{2,4}).first==-1);
