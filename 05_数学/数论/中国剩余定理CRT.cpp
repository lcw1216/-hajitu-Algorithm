#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 解 x ≡ a[i] (mod m[i])，两个数组等长，从 0 开始，余数可为负
// 模数必须为正且两两互质，乘积不超过 LLONG_MAX，否则返回 {-1,0}
// 成功返回 {最小非负解,周期}，时间 O(k log M)，k 为方程数，M 为最大模数
pair<ll,ll> crt(const vector<ll>& a,const vector<ll>& m){
    ll x = 0,period = 1;
    for(int i=0;i<(int)m.size();i++){
        ll mod = m[i];
        if(mod<=0 || period>LLONG_MAX/mod) return {-1,0};
        // 新解写成 x+period*t，用扩展欧几里得找 period 在模 mod 下的逆元
        ll u = period%mod,v = mod;
        __int128 p = 1,q = 0;
        while(v){
            ll k = u/v;
            u %= v;
            swap(u,v);
            p -= k*q;
            swap(p,q);
        }
        if(u!=1) return {-1,0};
        ll t = (((__int128)a[i]-x)%mod*p)%mod;
        if(t<0) t += mod;
        x += period*t;
        period *= mod;
    }
    return {x,period};
}

// 使用示例（放在 solve 里）
// auto [x,period] = crt({2,3,2},{3,5,7});
// assert(x==23 && period==105); // 所有解为 23+105*k
