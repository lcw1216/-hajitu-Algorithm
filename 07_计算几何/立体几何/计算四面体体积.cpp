#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 输入四个三维整数点，坐标绝对值不超过 10^12。混合积绝对值是体积的 6 倍，O(1)
using Point3 = array<ll,3>;
long double volume(Point3 a,Point3 b,Point3 c,Point3 d){
    array<__int128,3> u,v,w;
    for(int i=0;i<3;i++){
        u[i] = b[i]-a[i];
        v[i] = c[i]-a[i];
        w[i] = d[i]-a[i];
    }
    auto det = u[0]*(v[1]*w[2]-v[2]*w[1])
             - u[1]*(v[0]*w[2]-v[2]*w[0])
             + u[2]*(v[0]*w[1]-v[1]*w[0]);
    return abs((long double)det)/6;
}

// 使用示例（放在 solve 里）
// auto v = volume({0,0,0},{1,0,0},{0,2,0},{0,0,3});
// assert(v==1);
