#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 正整数 1<=l<=r，n>0，返回 [l,r] 内与 n 互质的数的个数
// k 是不同质因子数，时间 O(sqrt(n)+2^k)
ll coprime_count(ll l,ll r,ll n){
    vector<ll> primes;
    for(ll i=2;i<=n/i;i++) if(n%i==0){
        primes.push_back(i);
        while(n%i==0) n /= i;
    }
    if(n>1) primes.push_back(n);
    // 先排除不选当前质因子的情况中，同时能被它整除的数
    function<ll(int,ll)> dfs = [&](int i,ll prod)->ll{
        if(i==(int)primes.size()) return r/prod-(l-1)/prod;
        ll ans = dfs(i+1,prod);
        if(prod<=r/primes[i]) ans -= dfs(i+1,prod*primes[i]);
        return ans;
    };
    return dfs(0,1);
}

// 使用示例（放在 solve 里）
// assert(coprime_count(2,10,6)==2); // 5 和 7
