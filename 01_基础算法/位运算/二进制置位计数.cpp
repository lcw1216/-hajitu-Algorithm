#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 统计无符号 64 位整数中 1 的个数，O(1)
// 负数按指定位宽解释时先转成相应无符号类型
int count_bits(unsigned long long x){
    return __builtin_popcountll(x);
}

// 使用示例（放在 solve 里）
// assert(count_bits((1ULL<<60)+3)==3);
// assert(count_bits((unsigned int)-1)==32);
