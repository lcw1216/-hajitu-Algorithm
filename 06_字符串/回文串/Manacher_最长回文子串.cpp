#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 下标从 0 开始。变换后字符 s[i] 在 2*i+1，偶数位置是字符间隙
// p[i] 直接表示以该位置为中心的最长回文在原串中的长度，O(n)
vector<int> manacher(const string& s){
    int n = 2*s.size()+1;
    vector<int> t(n,-1),p(n);
    for(int i=0;i<(int)s.size();i++) t[2*i+1] = (unsigned char)s[i];
    int mid = 0,r = 0;
    for(int i=0;i<n;i++){
        if(i<r) p[i] = min(p[2*mid-i],r-i);
        while(i-p[i]>0 && i+p[i]+1<n && t[i-p[i]-1]==t[i+p[i]+1]) p[i]++;
        if(i+p[i]>r){
            mid = i;
            r = i+p[i];
        }
    }
    return p;
}

int longestPalindrome(const string& s){
    auto p = manacher(s);
    return *max_element(p.begin(),p.end());
}

// 使用示例（放在 solve 里）
// assert(longestPalindrome("abba")==4);
// assert(longestPalindrome("^.$.^")==5 && longestPalindrome("")==0);
