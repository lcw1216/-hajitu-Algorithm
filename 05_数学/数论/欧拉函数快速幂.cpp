#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 返回 [1,n^k] 中与 n 互质的整数个数对 mod 取模，n>=1，k>=0，mod>0
// k>0 时答案为 phi(n)*n^(k-1)，时间 O(sqrt(n)+log(k+1))
ll phi_power(ll n,ll k,ll mod=1000000007){
    if(!k) return 1%mod;
    ll phi = n,x = n;
    for(ll p=2;p<=x/p;p++) if(x%p==0){
        phi -= phi/p;
        while(x%p==0) x /= p;
    }
    if(x>1) phi -= phi/x;
    ll ans = phi%mod,a = n%mod;
    for(--k;k;k>>=1){
        if(k&1) ans = (__int128)ans*a%mod;
        a = (__int128)a*a%mod;
    }
    return ans;
}

// 使用示例（放在 solve 里）
// assert(phi_power(6,2)==12);
// ll ans = phi_power(2023,2023);
// assert(ans>=0 && ans<1000000007);
