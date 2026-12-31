#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 从 s 按顺序选出 t 的方案数。默认精确计数，超过 ll 返回 -1
// 传入正 mod 时改为取模，时间 O(nm)，空间 O(m)
ll numDistinct(const string& s,const string& t,ll mod=0){
    int m = t.size();
    if(s.size()<t.size()) return 0;
    vector<__int128> dp(m+1);
    dp[0] = mod==1 ? 0 : 1;
    for(char c:s){
        // 倒序避免一个字符在同一轮被重复使用
        for(int j=m;j>=1;j--) if(c==t[j-1]){
            dp[j] += dp[j-1];
            if(mod) dp[j] %= mod;
            else dp[j] = min(dp[j],(__int128)LLONG_MAX+1);
        }
    }
    return dp[m]>LLONG_MAX ? -1 : (ll)dp[m];
}

// 使用示例（放在 solve 里）
// assert(numDistinct("aaa","aa")==3);
// assert(numDistinct("aaa","aa",2)==1);
