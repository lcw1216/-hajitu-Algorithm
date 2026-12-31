#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 输入二维点，返回 {圆心,半径}，空集返回原点和 0。随机增量法，期望 O(n)
// 坐标用 long double，按数据尺度调整 eps。传不同 seed 可更换打乱顺序
namespace MEC{
using D = long double;
using P = complex<D>;
struct Circle{P center; D r;};
Circle cover(vector<P> a,unsigned seed=42,D eps=1e-12L){
    shuffle(a.begin(),a.end(),mt19937(seed));
    auto diameter = [](P x,P y)->Circle{return {(x+y)/2.0L,abs(x-y)/2};};
    auto through = [&](P x,P y,P z)->Circle{
        P u = y-x,v = z-x;
        D det = 2*imag(conj(u)*v);
        if(det==0){
            // 三点共线，取最远两点为直径
            Circle c = diameter(x,y);
            for(auto t:{diameter(x,z),diameter(y,z)}) if(t.r>c.r) c = t;
            return c;
        }
        P delta((norm(u)*v.imag()-norm(v)*u.imag())/det,
                (norm(v)*u.real()-norm(u)*v.real())/det);
        return {x+delta,abs(delta)};
    };
    Circle c = {{0,0},0};
    auto outside = [&](P x){return abs(x-c.center)>c.r+eps;};
    // 新点在圆外时，重建后的边界必经过该点
    for(int i=0;i<(int)a.size();i++) if(i==0 || outside(a[i])){
        c = {a[i],0};
        for(int j=0;j<i;j++) if(outside(a[j])){
            c = diameter(a[i],a[j]);
            for(int k=0;k<j;k++) if(outside(a[k])) c = through(a[i],a[j],a[k]);
        }
    }
    return c;
}
}

// 使用示例（放在 solve 里）
// auto [center,r] = MEC::cover({{0,0},{4,0},{2,1}});
// assert(abs(center-MEC::P(2,0))<1e-9 && abs(r-2)<1e-9);
