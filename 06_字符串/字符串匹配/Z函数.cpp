#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// z[i] 表示 s 与从下标 i 开始的后缀的最长公共前缀长度
// 下标从 0 开始，这里约定 z[0]=n，空串返回空数组。时间 O(n)
vector<int> z_function(const string& s){
    int n = s.size();
    vector<int> z(n);
    if(n) z[0] = n;
    for(int i=1,l=0,r=0;i<n;i++){
        // [l,r) 是已知右端最远的前缀匹配区间
        if(i<r) z[i] = min(r-i,z[i-l]);
        while(i+z[i]<n && s[z[i]]==s[i+z[i]]) z[i]++;
        if(i+z[i]>r){
            l = i;
            r = i+z[i];
        }
    }
    return z;
}

// 使用示例（放在 solve 里）
// // 找模式串在文本中的所有起点，分隔符 # 不能出现在两串中
// string p = "aba",s = "ababa";
// auto z = z_function(p+"#"+s);
// vector<int> pos;
// for(int i=0;i<(int)s.size();i++)
//     if(z[p.size()+1+i]==(int)p.size()) pos.push_back(i);
// assert(pos==vector<int>({0,2}));
