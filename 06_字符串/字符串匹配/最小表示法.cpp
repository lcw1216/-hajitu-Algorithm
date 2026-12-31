#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 返回字典序最小循环移位的起点，下标从 0 开始，空串返回 0
// 时间 O(n)，额外空间 O(1)
int min_rotation(const string& s){
    int n = s.size(),i = 0,j = 1,k = 0;
    while(i<n && j<n && k<n){
        unsigned char a = s[(i+k)%n],b = s[(j+k)%n];
        if(a==b){
            k++;
            continue;
        }
        // 前 k 位相同，较大的一方连同后续 k 个起点一并排除
        if(a>b) i += k+1;
        else j += k+1;
        if(i==j) j++;
        k = 0;
    }
    return min(i,j);
}

// 使用示例（放在 solve 里）
// string s = "baca";
// int i = min_rotation(s);
// assert(s.substr(i)+s.substr(0,i)=="abac");
