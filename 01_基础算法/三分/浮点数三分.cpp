#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 连续函数在 [l,r] 上先严格递增后严格递减，返回最大值所在的 x
// 传 false 求先减后增函数的最小值位置。固定 100 轮，每轮计算两次函数值
template<class F>
double ternary(double l,double r,F f,bool get_max=true){
    for(int i=0;i<100;i++){
        double x = l+(r-l)/3,y = r-(r-l)/3;
        double a = f(x),b = f(y);
        if(get_max ? a<b : a>b) l = x;
        else r = y;
    }
    return (l+r)/2;
}

// 使用示例（放在 solve 里）
// auto f = [](double x){return (x-3)*(x-3)+2;};
// double x = ternary(-10,10,f,false);
// assert(abs(x-3)<1e-6 && abs(f(x)-2)<1e-9);
