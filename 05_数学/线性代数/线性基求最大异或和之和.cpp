#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 非负 ll 分成两组，允许空组，求两组异或和相加的最大值，O(63n)
// 总异或为 1 的位贡献固定，其余位由两组共同贡献两次
unsigned long long max_xor_sum(const vector<ll>& a){
    ll total = 0,b[63] = {};
    for(ll x:a) total ^= x;
    for(ll x:a){
        x &= ~total;
        for(int i=62;i>=0;i--) if(x>>i&1){
            if(!b[i]){
                b[i] = x;
                break;
            }
            x ^= b[i];
        }
    }
    ll best = 0;
    for(int i=62;i>=0;i--) best = max(best,best^b[i]);
    return total+2ULL*best;
}

// 使用示例（放在 solve 里）
// assert(max_xor_sum({1,2,3})==6);
