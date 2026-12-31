#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 返回 phi[1..n]，phi[i] 表示 1 到 i 中与 i 互质的数的个数
// n>=1，时间和空间均为 O(n)
vector<int> phi_sieve(int n){
    vector<int> phi(n+1),primes;
    phi[1] = 1;
    for(int i=2;i<=n;i++){
        if(!phi[i]){
            primes.push_back(i);
            phi[i] = i-1;
        }
        for(int p:primes){
            if(p>n/i) break;
            if(i%p==0){
                phi[i*p] = phi[i]*p;
                break; // 每个合数只用它的最小质因子筛一次
            }
            phi[i*p] = phi[i]*(p-1);
        }
    }
    return phi;
}

// 使用示例（放在 solve 里）
// auto phi = phi_sieve(100);
// assert(phi[10]==4); // 1,3,7,9
