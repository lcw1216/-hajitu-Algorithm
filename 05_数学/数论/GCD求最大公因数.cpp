#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 辗转相除求非负最大公因数，支持负数和 LLONG_MIN，约定 gcd(0,0)=0
// 时间 O(log(min(|a|,|b|)+2))
unsigned long long gcd_ll(ll a,ll b){
    unsigned long long x = a,y = b;
    if(a<0) x = 0-x;
    if(b<0) y = 0-y;
    while(y){
        x %= y;
        swap(x,y);
    }
    return x;
}

// 使用示例（放在 solve 里）
// assert(gcd_ll(-18,12)==6 && gcd_ll(0,0)==0);
