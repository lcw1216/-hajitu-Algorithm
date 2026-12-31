#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 下标从 0 开始，sa[i] 是排名 i 的后缀起点，rk[pos] 是起点 pos 的排名
// height[i] 是排名 i-1 与 i 的最长公共前缀长度，height[0]=0
// 倍增加计数排序，时间 O(n log n)，空间 O(n)
struct SuffixArray{
    vector<int> sa,rk,height;
    SuffixArray(const string& s){
        int n = s.size();
        if(!n) return;
        sa.resize(n);
        rk.resize(n);
        height.resize(n);
        vector<int> tmp(n),id(n);
        int kinds = 256;
        for(int i=0;i<n;i++) rk[i] = (unsigned char)s[i];
        iota(id.begin(),id.end(),0);
        auto sort_rank = [&](){
            vector<int> cnt(kinds);
            for(int x:rk) cnt[x]++;
            for(int i=1;i<kinds;i++) cnt[i] += cnt[i-1];
            for(int i=n-1;i>=0;i--) sa[--cnt[rk[id[i]]]] = id[i];
        };
        sort_rank();
        for(int k=1;k<n;k*=2){
            // 后半段为空的排最前，其余按上一轮的排名平移
            int p = 0;
            for(int i=n-k;i<n;i++) id[p++] = i;
            for(int x:sa) if(x>=k) id[p++] = x-k;
            sort_rank();
            auto second_key = [&](int x){return x+k<n ? rk[x+k] : -1;};
            tmp[sa[0]] = 0;
            kinds = 1;
            for(int i=1;i<n;i++){
                int x = sa[i-1],y = sa[i];
                if(rk[x]!=rk[y] || second_key(x)!=second_key(y)) kinds++;
                tmp[y] = kinds-1;
            }
            rk.swap(tmp);
            if(kinds==n) break;
        }
        rk[sa[0]] = 0;
        for(int i=0,k=0;i<n;i++){
            if(!rk[i]){k = 0; continue;}
            int j = sa[rk[i]-1];
            while(i+k<n && j+k<n && s[i+k]==s[j+k]) k++;
            height[rk[i]] = k;
            if(k) k--;
        }
    }
};

// 使用示例（放在 solve 里）
// SuffixArray t("banana");
// assert(t.sa==vector<int>({5,3,1,0,4,2}));
// assert(t.height[2]==3); // ana 与 anana
