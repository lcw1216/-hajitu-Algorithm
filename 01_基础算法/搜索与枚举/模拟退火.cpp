#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 在有限区间 [l,r] 近似最小化 f，返回 {位置,函数值}，不保证全局最优
// temp>0 取典型目标差值，rounds 为重启次数，固定 seed 可复现
// 每轮 3000 步，坐标步长和接受劣解的温度一起衰减
template<class F>
pair<double,double> anneal(double l,double r,F f,double temp=1,int rounds=10,unsigned seed=42){
    mt19937 rng(seed);
    uniform_real_distribution<double> rand01(0,1);
    pair<double,double> best = {l,f(l)};
    if(double y=f(r);y<best.second) best = {r,y};
    while(rounds-->0){
        double x = l+(r-l)*rand01(rng),y = f(x);
        if(y<best.second) best = {x,y};
        double rate = 1;
        for(int i=0;i<3000;i++,rate*=0.994){
            double nx = clamp(x+(rand01(rng)*2-1)*(r-l)*rate,l,r);
            double ny = f(nx);
            if(ny<best.second) best = {nx,ny};
            if(ny<=y || rand01(rng)<exp((y-ny)/(temp*rate))){
                x = nx;
                y = ny;
            }
        }
    }
    return best;
}

// 使用示例（放在 solve 里）
// auto f = [](double x){return (x-2)*(x-2);};
// auto [x,y] = anneal(-10,10,f);
// assert(abs(x-2)<1e-4 && y<1e-8);
