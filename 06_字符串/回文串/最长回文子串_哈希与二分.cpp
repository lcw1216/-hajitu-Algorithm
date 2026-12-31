#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 枚举奇偶中心，二分最大回文半径。时间 O(n log n)，空间 O(n)
// 使用无符号 64 位自然溢出哈希，有碰撞可能，需精确结果时用 Manacher
int palindrome_hash(const string& s){
    using U = unsigned long long;
    const U base = 131071;
    int n = s.size(),ans = 0;
    vector<U> h(n+1),rev(n+1),p(n+1,1);
    for(int i=0;i<n;i++){
        p[i+1] = p[i]*base;
        h[i+1] = h[i]*base+(unsigned char)s[i]+1;
        rev[i+1] = rev[i]*base+(unsigned char)s[n-1-i]+1;
    }
    // 原串半开区间 [l,r) 对应反串 [n-r,n-l)
    auto check = [&](int l,int r){
        return h[r]-h[l]*p[r-l]==rev[n-l]-rev[n-r]*p[r-l];
    };
    for(int i=0;i<n;i++) for(int odd=0;odd<=1;odd++){
        int l = 0,r = min(i,n-i-odd);
        while(l<r){
            int mid = (l+r+1)/2;
            if(check(i-mid,i+mid+odd)) l = mid;
            else r = mid-1;
        }
        ans = max(ans,2*l+odd);
    }
    return ans;
}

// 使用示例（放在 solve 里）
// assert(palindrome_hash("abba")==4 && palindrome_hash("aba")==3);
