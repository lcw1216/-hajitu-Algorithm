#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// n,k>=0，计算 i=1..n 的 k%i 之和，O(min(n,sqrt(k)+1))
// 结果用 __int128 保存，大数可配合输出 int128 模板
__int128 remainder_sum(ll n,ll k){
    __int128 ans = 0;
    for(ll l=1;l<=n;){
        ll q = k/l,r = q ? min(n,k/q) : n;
        // [l,r] 上商相同，首尾余数构成等差数列
        ans += ((__int128)(k%l)+k%r)*(r-l+1)/2;
        if(r==n) break;
        l = r+1;
    }
    return ans;
}

// 使用示例（放在 solve 里）
// assert(remainder_sum(5,7)==7); // 0+1+1+3+2
