#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 相邻石堆合并，花费为两堆之和，返回合成一堆的最低费用
// 要求非负重量，所有费用在 ll 内。Knuth 优化，时间和空间均 O(n^2)
// 换题前需证明决策单调性，不能直接套到任意区间 DP
ll knuth_merge(const vector<ll>& a){
    int n = a.size();
    if(!n) return 0;
    vector<ll> pre(n+1);
    vector<vector<ll>> dp(n,vector<ll>(n));
    vector<vector<int>> opt(n,vector<int>(n));
    for(int i=0;i<n;i++){
        opt[i][i] = i;
        pre[i+1] = pre[i]+a[i];
    }
    for(int len=2;len<=n;len++) for(int l=0;l+len<=n;l++){
        int r = l+len-1;
        // opt[l][r-1] <= opt[l][r] <= opt[l+1][r]
        int lo = opt[l][r-1],hi = min(r-1,opt[l+1][r]);
        dp[l][r] = LLONG_MAX;
        for(int k=lo;k<=hi;k++){
            ll val = dp[l][k]+dp[k+1][r];
            if(val<=dp[l][r]){
                dp[l][r] = val;
                opt[l][r] = k;
            }
        }
        dp[l][r] += pre[r+1]-pre[l];
    }
    return dp[0][n-1];
}

// 使用示例（放在 solve 里）
// assert(knuth_merge({1,2,3})==9);
// assert(knuth_merge({0,0,0})==0);
