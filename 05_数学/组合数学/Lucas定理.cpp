#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 求 C(n,k) mod p，p 必须为较小质数，n,k 为非负 ll
// 预处理时间和空间 O(p)，查询按 p 进制逐位计算，O(log_p n + 1)
struct Lucas{
    int p;
    vector<ll> fac,inv;
    Lucas(int p):p(p),fac(p,1),inv(p,1){
        for(int i=1;i<p;i++) fac[i] = fac[i-1]*i%p;
        // Wilson 定理：(p-1)! 与它的逆元都是 -1
        inv[p-1] = p-1;
        for(int i=p-1;i>0;i--) inv[i-1] = inv[i]*i%p;
    }
    ll C(ll n,ll k){
        ll ans = 1;
        while(k){
            int a = n%p,b = k%p;
            if(b>a) return 0;
            ans = ans*fac[a]%p*inv[b]%p*inv[a-b]%p;
            n /= p;
            k /= p;
        }
        return ans;
    }
};

// 使用示例（放在 solve 里）
// Lucas t(7);
// assert(t.C(10,2)==3 && t.C(3,4)==0);
