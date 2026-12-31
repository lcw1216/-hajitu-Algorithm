#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 质数模数 p，要求 0<=n<p。O(n) 预处理，O(1) 查询
struct Comb{
    int p;
    vector<ll> fac,inv;
    Comb(int n,int p=1000000007):p(p),fac(n+1,1),inv(n+1,1){
        assert(n<p);
        for(int i=2;i<=n;i++) inv[i] = (p-p/i)*inv[p%i]%p;
        for(int i=1;i<=n;i++){
            fac[i] = fac[i-1]*i%p;
            inv[i] = inv[i-1]*inv[i]%p;
        }
    }
    // x 不超过预处理上界，y 越界时组合数为 0
    ll C(int x,int y) const{
        if(y<0 || y>x) return 0;
        assert(x<(int)fac.size());
        return fac[x]*inv[y]%p*inv[x-y]%p;
    }
};

// 使用示例（放在 solve 里）
// Comb t(100);
// assert(t.C(6,2)==15 && t.C(0,0)==1 && t.C(2,3)==0);
