#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 返回 [2,n] 内所有质数，n>=0，时间 O(n log log n)，空间 O(n)
vector<int> primes_up_to(int n){
    vector<bool> vis(n+1);
    vector<int> ans;
    for(int i=2;i<=n;i++){
        if(vis[i]) continue;
        ans.push_back(i);
        for(ll j=1LL*i*i;j<=n;j+=i) vis[j] = true;
    }
    return ans;
}

// 使用示例（放在 solve 里）
// assert(primes_up_to(10)==vector<int>({2,3,5,7}));
