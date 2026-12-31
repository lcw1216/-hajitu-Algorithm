#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// w[i] 为正重量，v[i] 为价值，每种可无限取，数组从 0 开始
// 返回总重量不超过 W 的最大价值，W >= 0，可不选。时间 O(nW)
ll complete_pack(const vector<int>& w,const vector<ll>& v,int W){
    vector<ll> dp(W+1);
    for(int i=0;i<(int)w.size();i++){
        // 正序枚举，允许重复使用本轮的物品
        for(int j=w[i];j<=W;j++)
            dp[j] = max(dp[j],dp[j-w[i]]+v[i]);
    }
    return dp[W];
}

// 使用示例（放在 solve 里）
// assert(complete_pack({2,3},{3,4},6) == 9);
