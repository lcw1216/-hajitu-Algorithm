#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 计算 0 到 n 的异或和，n>=0。每连续四个从 4k 开始的数异或为 0
ll get_val(ll n){
    if(n%4==0) return n;
    if(n%4==1) return 1;
    if(n%4==2) return n+1;
    return 0;
}

// 非负闭区间 [l,r]，O(1)
ll xor_range(ll l,ll r){
    return get_val(r)^(l ? get_val(l-1) : 0);
}

// 使用示例（放在 solve 里）
// assert(get_val(3)==0);
// assert(xor_range(2,5)==(2^3^4^5));
