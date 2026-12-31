#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 正整数数组分成若干连续段，每段花费为段和的平方加 C，求最小总花费
// C>=0，前缀和平方及总代价须能用 ll 表示，时间 O(n)
// dp[i]=s[i]^2+C+min(dp[j]+s[j]^2-2*s[j]*s[i])，斜率递减，查询点递增
ll partition_cost(const vector<ll>& a,ll C){
    using I = __int128;
    struct Line{
        ll k;
        I b;
        I get(ll x){return k*(I)x+b;}
    };
    deque<Line> q = {{0,0}};
    ll s = 0,dp = 0;
    for(ll x:a){
        s += x;
        while(q.size()>1 && q[0].get(s)>=q[1].get(s)) q.pop_front();
        dp = q.front().get(s)+(I)s*s+C;
        Line c = {-2*s,(I)dp+s*s};
        while(q.size()>1){
            auto b = q.back(),p = q[q.size()-2];
            // 交点顺序颠倒时，中间直线不会更优
            if((b.b-p.b)*(b.k-c.k)<(c.b-b.b)*(p.k-b.k)) break;
            q.pop_back();
        }
        q.push_back(c);
    }
    return dp;
}

// 使用示例（放在 solve 里）
// assert(partition_cost({1,2,3},2)==20);
