#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 统计子集和恰好为 target 的方案数，含空集，重复元素按下标区分
// 允许负数，所有加减须在 ll 范围内。建议 n<=40，时间 O(n*2^(n/2))
ll subset_count(const vector<ll>& a,ll target){
    auto sums = [&](int l,int r){
        vector<ll> s = {0};
        for(int i=l;i<r;i++){
            int n = s.size();
            for(int j=0;j<n;j++) s.push_back(s[j]+a[i]);
        }
        return s;
    };
    int mid = a.size()/2;
    auto x = sums(0,mid),y = sums(mid,a.size());
    sort(y.begin(),y.end());
    ll ans = 0;
    for(ll v:x){
        auto [l,r] = equal_range(y.begin(),y.end(),target-v);
        ans += r-l;
    }
    return ans;
}

// 使用示例（放在 solve 里）
// ll ans = subset_count({1,1,2,-1},2);
// assert(ans==4);
