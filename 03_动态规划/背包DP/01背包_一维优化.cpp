#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 第 i 件重量 w[i]>=0，价值 v[i]，每件最多选一次。容量 W>=0
// 返回容量不超过 W 的最大价值，可不选。时间 O(nW)，空间 O(W)
ll zero_one_pack(const vector<int>& w,const vector<ll>& v,int W){
    vector<ll> dp(W+1);
    for(int i=0;i<(int)w.size();i++)
        for(int j=W;j>=w[i];j--)
            dp[j] = max(dp[j],dp[j-w[i]]+v[i]);
    return dp[W];
}

// 使用示例（放在 solve 里）
// assert(zero_one_pack({2,3},{3,4},4)==4);
