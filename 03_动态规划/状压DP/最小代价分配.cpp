#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// n 个人分配 n 个任务，每人一个，每个任务只做一次，建议 n<=22
// cost[i][j] 是第 i 人做第 j 个任务的代价，均从 0 编号，可为负
// 返回最小总代价，要求任意部分和绝对值小于 2^60。时间 O(n*2^n)，空间 O(2^n)
ll min_cost(const vector<vector<ll>>& cost){
    int n = cost.size(),tot = 1<<n;
    vector<ll> dp(tot,1LL<<60);
    dp[0] = 0;
    for(int s=0;s<tot-1;s++){
        // 第 j 位为 1 表示任务 j 已分配，已分配的任务数就是下一个人的编号
        int i = __builtin_popcount(s);
        for(int j=0;j<n;j++){
            if(s&(1<<j)) continue;
            int t = s|(1<<j);
            dp[t] = min(dp[t],dp[s]+cost[i][j]);
        }
    }
    return dp.back();
}

// 使用示例（放在 solve 里）
// vector<vector<ll>> cost = {{7,2},{3,6}};
// ll ans = min_cost(cost);
// assert(ans==5); // 第 0 人做任务 1，第 1 人做任务 0
