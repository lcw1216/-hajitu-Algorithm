#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 求 1..n 的欧拉函数与莫比乌斯函数前缀和，n>=0
// 预筛 B 取 n^(2/3) 附近时，期望时间 O(n^(2/3))，空间 O(B+n/B)
// 多次查询可复用缓存，phi 前缀和用 __int128，输出可配合输出 int128 模板
struct DuSieve{
    using Ans = pair<__int128,ll>;
    int B;
    vector<ll> phi,mu;
    unordered_map<ll,Ans> memo;
    DuSieve(int limit):B(limit),phi(B+1),mu(B+1){
        assert(B>=1);
        vector<int> primes;
        phi[1] = mu[1] = 1;
        for(int i=2;i<=B;i++){
            if(!phi[i]){
                primes.push_back(i);
                phi[i] = i-1;
                mu[i] = -1;
            }
            for(int p:primes){
                if(p>B/i) break;
                if(i%p==0){
                    phi[i*p] = phi[i]*p;
                    break;
                }
                phi[i*p] = phi[i]*(p-1);
                mu[i*p] = -mu[i];
            }
        }
        for(int i=1;i<=B;i++){
            phi[i] += phi[i-1];
            mu[i] += mu[i-1];
        }
    }
    Ans query(ll n){
        if(n<=B) return {phi[n],mu[n]};
        auto it = memo.find(n);
        if(it!=memo.end()) return it->second;
        // 对所有约数求和：sum phi(d)=n，sum mu(d)=[n==1]
        __int128 a = (__int128)n*(n+(__int128)1)/2,b = 1;
        for(ll l=2;l<=n;){
            ll q = n/l,r = n/q;
            auto [x,y] = query(q);
            a -= x*(r-l+1);
            b -= (__int128)y*(r-l+1);
            if(r==n) break;
            l = r+1;
        }
        return memo[n] = {a,(ll)b};
    }
};

// 使用示例（放在 solve 里）
// DuSieve t(5);
// auto [phi,mu] = t.query(10);
// assert(phi==32 && mu==-1);
