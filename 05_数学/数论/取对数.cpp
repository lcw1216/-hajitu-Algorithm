#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 自然对数 ln(x)，要求 x>0，O(1)
// long double 在 MinGW/Linux 下通常是 80 位扩展精度；MSVC 下等同于 double
long double ln_ld(long double x){
    return logl(x);
}

// 任意底对数 log_b(x)，换底公式 ln(x)/ln(b)，要求 x>0 且 b>0、b!=1，O(1)
long double log_base(long double x,long double b){
    return logl(x)/logl(b);
}

// 计算 ln(1+x)，要求 x>-1，O(1)
// 当 x 很小（如 1e-8）时，直接算 logl(1+x) 会因 1+x 舍入丢失精度，必须用 log1pl
long double ln1p_ld(long double x){
    return log1pl(x);
}

// a^b 的自然对数，要求 a>0、b>=0，O(1)
// 避免直接 pow 导致溢出；对数越大原数越大，但两个极大对数直接相减可能有精度损失
long double pow_ln(long double a,ll b){
    if(b==0) return 0.0L; // a^0=1，ln(1)=0
    return (long double)b*logl(a);
}

// 整数下取整对数 floor(log_base(n))，即满足 base^k<=n 的最大整数 k
// 要求 n>=1、base>=2，O(log_base(n))，使用 __int128 防乘法溢出
ll floor_log(ll n,ll base=2){
    ll k = 0;
    __int128 p = 1;
    while(p*base<=n){
        p *= base;
        ++k;
    }
    return k;
}

// 使用示例（放在 solve 里）
// assert(floor_log(1024,2)==10 && floor_log(1023,2)==9);
// assert(floor_log(1,2)==0);
// assert(fabsl(log_base(8,2)-3.0L)<1e-15);
// assert(fabsl(ln1p_ld(1e-8L)-log1pl(1e-8L))<1e-25);
// // 比较 x^(n-x) 的相邻两项 f(x+1)>f(x)，变形为 (n-x-1)*ln(1+1/x) > ln(x)
// ll n = 100,x = 24;
// bool go_right = (n-x-1)*ln1p_ld(1.0L/x) > ln_ld(x);
// assert(!go_right);
