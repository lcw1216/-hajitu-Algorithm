#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 费马小定理，要求 p 为质数。a 是 p 的倍数时无逆元，返回 -1，O(log p)
// 合数模请用扩展欧几里得模板
ll prime_inv(ll a,ll p=1000000007){
    a %= p;
    if(!a) return -1;
    if(a<0) a += p;
    ll ans = 1;
    for(ll k=p-2;k;k>>=1){
        if(k&1) ans = (__int128)ans*a%p;
        a = (__int128)a*a%p;
    }
    return ans;
}

// 使用示例（放在 solve 里）
// ll inv = prime_inv(3,7);
// assert(inv==5 && 2*inv%7==3); // 模 7 下的 2/3
// assert(prime_inv(7,7)==-1);
