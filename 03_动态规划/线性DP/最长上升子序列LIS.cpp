#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 返回严格递增子序列的长度，允许跳过元素，空数组返回 0，O(n log n)
int lis(const vector<ll>& a){
    // d[i] 是长度为 i+1 的递增子序列能取到的最小末尾值
    vector<ll> d;
    for(ll x:a){
        // 求最长不下降子序列时把 lower_bound 换成 upper_bound
        auto it = lower_bound(d.begin(),d.end(),x);
        if(it == d.end()) d.push_back(x);
        else *it = x;
    }
    return d.size();
}

// 使用示例（放在 solve 里）
// assert(lis({3,1,2,2,5}) == 3); // 1,2,5
