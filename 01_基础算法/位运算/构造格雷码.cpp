#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 无符号 64 位格雷码，相邻编号的编码恰好差一位
using ull = unsigned long long;
ull g(ull n){return n^(n>>1);}

// 从高位向低位做前缀异或，还原原编号，最多循环 64 次
ull rev_g(ull code){
    ull n = 0;
    for(;code;code>>=1) n ^= code;
    return n;
}

// 使用示例（放在 solve 里）
// assert(g(5)==7 && rev_g(7)==5);
