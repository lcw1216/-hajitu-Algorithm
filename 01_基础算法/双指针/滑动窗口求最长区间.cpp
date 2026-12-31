#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 非负数组，求和不超过 k 的最长连续子数组长度，无解返回 0
// 下标从 0 开始，要求总和能用 ll 表示。左右指针各走至多 n 步，O(n)
int longest_window(const vector<ll>& a,ll k){
    if(k<0) return 0;
    int l = 0,ans = 0;
    ll sum = 0;
    for(int r=0;r<(int)a.size();r++){
        sum += a[r];
        // 右端扩张后，从左边删到重新满足条件。含负数时不能这样做
        while(sum>k) sum -= a[l++];
        ans = max(ans,r-l+1);
    }
    return ans;
}

// 使用示例（放在 solve 里）
// vector<ll> a = {5,1,2,1,6};
// int len = longest_window(a,4);
// assert(len==3); // 1,2,1
