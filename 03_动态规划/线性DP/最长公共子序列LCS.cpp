#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 返回两个字符串的最长公共子序列长度，可跳过字符，不要求连续
// 时间 O(nm)，空间 O(m)，m 为 b 的长度
int lcs(const string& a,const string& b){
    int m = b.size();
    vector<int> dp(m+1);
    for(char c:a){
        int pre = 0;
        for(int j=1;j<=m;j++){
            int old = dp[j]; // 上一行同列，pre 是上一行左上角
            if(c==b[j-1]) dp[j] = pre+1;
            else dp[j] = max(dp[j],dp[j-1]);
            pre = old;
        }
    }
    return dp[m];
}

// 使用示例（放在 solve 里）
// int len = lcs("abcde","ace");
// assert(len==3);
