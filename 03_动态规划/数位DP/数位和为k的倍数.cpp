#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 统计 [0,n] 中数位和能被 k 整除的整数个数，包含 0，n<0 返回 0
// k 为正整数，n <= 10^18。前导零不改变数位和，时间 O(位数 * k * 10)
ll digit_count(ll n,int k){
    if(n<0) return 0;
    if(k>171) return 1; // 19 位数的数位和最多 19*9
    string s = to_string(n);
    vector<vector<ll>> dp(s.size(),vector<ll>(k,-1));

    // pos 为当前位，rem 为已填数位和的余数，limit 表示前缀与 n 相同
    function<ll(int,int,bool)> dfs = [&](int pos,int rem,bool limit)->ll{
        if(pos == (int)s.size()) return rem == 0;
        if(!limit && dp[pos][rem] != -1) return dp[pos][rem];
        int up = limit ? s[pos]-'0' : 9;
        ll ans = 0;
        for(int d=0;d<=up;d++){
            // 若改为判断整个数能否被 k 整除，余数改为 (rem*10+d)%k，并去掉上面的 171 限制
            ans += dfs(pos+1,(rem+d)%k,limit && d==up);
        }
        if(!limit) dp[pos][rem] = ans;
        return ans;
    };
    return dfs(0,0,true);
}

// 使用示例（放在 solve 里）
// ll l=1,r=12;
// assert(digit_count(r,3)-digit_count(l-1,3) == 4); // 3,6,9,12
