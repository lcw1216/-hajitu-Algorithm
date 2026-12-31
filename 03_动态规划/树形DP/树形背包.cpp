#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 父节点必须先于孩子选，选至多 K 个点求最大价值，可不选
// 有根树编号 1..n，child 只存儿子，v[0] 占位。时间上界 O(n*K^2)
// 价值绝对值之和小于 2^60，深链注意递归栈
ll tree_pack(const vector<vector<int>>& child,const vector<ll>& v,int K,int root=1){
    if(K==0) return 0;
    function<vector<ll>(int)> dfs = [&](int u){
        // dp[i] 表示当前子树恰选 i 个点的最优值
        vector<ll> dp = {0,v[u]};
        for(int x:child[u]){
            auto f = dfs(x);
            int old = dp.size()-1,m = f.size()-1;
            dp.resize(min(K,old+m)+1,-(1LL<<60));
            for(int i=old;i>=1;i--)
                for(int j=1;j<=min(m,K-i);j++)
                    dp[i+j] = max(dp[i+j],dp[i]+f[j]);
        }
        return dp;
    };
    auto dp = dfs(root);
    return *max_element(dp.begin(),dp.end());
}

// 使用示例（放在 solve 里）
// vector<vector<int>> child = {{},{2,3},{},{}};
// assert(tree_pack(child,{0,-2,5,7},2)==5);
