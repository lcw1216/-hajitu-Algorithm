#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 返回模式串 p 在 s 中所有匹配起点，0 起，允许重叠。空模式匹配全部 n+1 个间隙
// 时间 O(n+m)，额外空间 O(m)，不计结果
vector<int> kmp(const string& s,const string& p){
    int n = s.size(),m = p.size();
    vector<int> pi(m),ans;
    if(!m){
        ans.resize(n+1);
        iota(ans.begin(),ans.end(),0);
        return ans;
    }
    for(int i=1,j=0;i<m;i++){
        while(j && p[i]!=p[j]) j = pi[j-1];
        if(p[i]==p[j]) j++;
        pi[i] = j;
    }
    for(int i=0,j=0;i<n;i++){
        while(j && s[i]!=p[j]) j = pi[j-1];
        if(s[i]==p[j]) j++;
        if(j==m){
            ans.push_back(i+1-m);
            j = pi[j-1];
        }
    }
    return ans;
}

// 使用示例（放在 solve 里）
// auto pos = kmp("ababa","aba");
// assert(pos==vector<int>({0,2})); // 题目要求从 1 开始时，输出位置加 1
