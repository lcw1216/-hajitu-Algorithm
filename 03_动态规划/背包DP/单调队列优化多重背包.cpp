#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 正重量 w、价值 v、非负件数 cnt 均从 0 开始，求容量 W 内最大价值
// 按重量余数分组，每种物品 O(W)，空间 O(W)，中间乘积须在 ll 内
ll queue_pack(const vector<int>& w,const vector<ll>& v,const vector<int>& cnt,int W){
    vector<ll> dp(W+1);
    for(int i=0;i<(int)w.size();i++){
        for(int r=0;r<w[i] && r<=W;r++){
            deque<pair<int,ll>> q;
            for(int k=0;k<=(W-r)/w[i];k++){
                int j = r+k*w[i];
                // 转移为 k*v 加上窗口 [k-cnt,k] 内旧 dp[r+t*w]-t*v 的最大值
                ll val = dp[j]-k*v[i];
                while(!q.empty() && q.front().first<k-cnt[i]) q.pop_front();
                while(!q.empty() && q.back().second<=val) q.pop_back();
                q.push_back({k,val});
                dp[j] = q.front().second+k*v[i];
            }
        }
    }
    return dp[W];
}

// 使用示例（放在 solve 里）
// assert(queue_pack({2,3},{3,4},{1,2},6)==8);
