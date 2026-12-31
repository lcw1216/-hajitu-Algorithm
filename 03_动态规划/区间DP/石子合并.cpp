#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 每次合并相邻两堆，花费为两堆之和，求合成一堆的最小总花费
// 从 0 编号，时间 O(n^3)，空间 O(n^2)，费用与中间和须在 ll 内
ll merge_stones(const vector<ll>& a){
    int n = a.size();
    if(n==0) return 0;
    vector<ll> pre(n+1);
    for(int i=0;i<n;i++) pre[i+1] = pre[i]+a[i];
    vector<vector<ll>> dp(n,vector<ll>(n));
    for(int len=2;len<=n;len++){
        for(int l=0;l+len<=n;l++){
            int r = l+len-1;
            dp[l][r] = LLONG_MAX;
            // 枚举最后一次合并前的分界点
            for(int k=l;k<r;k++)
                dp[l][r] = min(dp[l][r],dp[l][k]+dp[k+1][r]);
            dp[l][r] += pre[r+1]-pre[l];
        }
    }
    return dp[0][n-1];
}

// 使用示例（放在 solve 里）
// assert(merge_stones({1,2,3})==9);
