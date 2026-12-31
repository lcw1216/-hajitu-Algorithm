#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 第 i 种重量 w[i]>0，价值 v[i]，最多取 cnt[i] 件，三个数组等长，从 0 开始
// W >= 0，返回总重量不超过 W 的最大价值，可不选。时间 O(W * sum(log(cnt[i]+1)))
ll multiple_pack(const vector<int>& w,const vector<ll>& v,const vector<int>& cnt,int W){
    vector<ll> dp(W+1);
    for(int i=0;i<(int)w.size();i++){
        int left = min(cnt[i],W/w[i]);
        // 例如 13 件拆成 1、2、4、6，每组当成一件 01 背包物品
        for(ll k=1;left>0;k*=2){
            int num = min<ll>(left,k);
            left -= num;
            int weight = num*w[i];
            ll val = num*v[i];
            for(int j=W;j>=weight;j--)
                dp[j] = max(dp[j],dp[j-weight]+val);
        }
    }
    return dp[W];
}

// 使用示例（放在 solve 里）
// assert(multiple_pack({2,3},{3,4},{1,2},6) == 8);
