#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// b>=0，整数快速幂，约定 0^0=1，超出 ll 时返回 nullopt，O(log(b+1))
optional<ll> fp(ll a,ll b){
    __int128 ans = 1;
    if(b<0) return nullopt;
    while(b){
        if(b&1){
            ans *= a;
            if(ans<LLONG_MIN || ans>LLONG_MAX) return nullopt;
        }
        b >>= 1;
        if(!b) break;
        __int128 sq = (__int128)a*a;
        if(sq>LLONG_MAX) return nullopt;
        a = sq;
    }
    return (ll)ans;
}

// 模快速幂，要求 mod>0 且 b>=0
ll mod_pow(ll a,ll b,ll mod){
    ll ans = 1%mod;
    a %= mod;
    if(a<0) a += mod;
    for(;b;b>>=1){
        if(b&1) ans = (__int128)ans*a%mod;
        a = (__int128)a*a%mod;
    }
    return ans;
}

// 使用示例（放在 solve 里）
// assert(fp(-2,3)==-8 && !fp(2,63));
// assert(mod_pow(-2,3,5)==2);
