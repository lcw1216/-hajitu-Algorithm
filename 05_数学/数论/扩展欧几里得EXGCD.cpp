#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 输入非负整数 a,b，返回 gcd(a,b)，同时通过引用写回一组解 x,y
// 满足 a*x+b*y=gcd(a,b)，时间 O(log(min(a,b)+2))
ll exgcd(ll a,ll b,ll& x,ll& y){
    if(b==0){
        x = 1;
        y = 0;
        return a;
    }
    ll d = exgcd(b,a%b,y,x);
    y -= a/b*x;
    return d;
}

// 求 a 在模 mod 下的乘法逆元，mod>1，无解返回 -1，mod 不必是质数
ll inv_mod(ll a,ll mod){
    a %= mod;
    if(a<0) a += mod;
    ll x,y;
    if(exgcd(a,mod,x,y)!=1) return -1;
    return x<0 ? x+mod : x;
}

// 使用示例（放在 solve 里）
// ll x,y;
// ll d = exgcd(30,18,x,y);
// assert(d==6 && 30*x+18*y==6);
// assert(inv_mod(3,10)==7 && inv_mod(4,10)==-1);
