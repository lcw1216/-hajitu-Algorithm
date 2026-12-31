#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 返回 mu[1..n]，n>=1，时间和空间 O(n)
// 含平方质因子时为 0，否则为 (-1)^不同质因子数
vector<int> mobius(int n){
    vector<int> mu(n+1),primes,vis(n+1);
    mu[1] = 1;
    for(int i=2;i<=n;i++){
        if(!vis[i]){
            primes.push_back(i);
            mu[i] = -1;
        }
        for(int p:primes){
            if(p>n/i) break;
            vis[i*p] = 1;
            if(i%p==0) break; // 含 p 的平方，保留初值 0
            mu[i*p] = -mu[i];
        }
    }
    return mu;
}

// 使用示例（放在 solve 里）
// auto mu = mobius(30);
// assert(mu[4]==0 && mu[6]==1 && mu[30]==-1);
