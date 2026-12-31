#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// check 在 [l,r] 上先 false 后 true，要求 check(r) 为真
// 返回最左可行位置的近似值，固定 100 次，适合常规竞赛范围
template<class F>
double binary_real(double l,double r,F check){
    for(int i=0;i<100;i++){
        double mid = (l+r)/2;
        if(check(mid)) r = mid;
        else l = mid;
    }
    return r;
}

// 使用示例（放在 solve 里）
// // 求根号 2，换题时修改判断条件和搜索范围
// auto check = [](double x){return x*x>=2;};
// double ans = binary_real(0,2,check);
// assert(abs(ans-sqrt(2.0))<1e-9);
