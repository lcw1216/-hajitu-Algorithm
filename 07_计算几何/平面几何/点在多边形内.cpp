#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 简单多边形顶点按边界顺序给出，整数坐标绝对值 <= 10^18
// 返回 1 内部，0 边界，-1 外部。时间 O(n)，支持凹多边形
int point_in_polygon(const vector<pair<ll,ll>>& p,pair<ll,ll> q){
    auto [x,y] = q;
    bool inside = false;
    int n = p.size();
    for(int i=0;i<n;i++){
        auto [a,b] = p[i];
        auto [c,d] = p[(i+1)%n];
        __int128 cross = (__int128)(c-a)*(y-b)-(__int128)(d-b)*(x-a);
        if(!cross && min(a,c)<=x && x<=max(a,c) && min(b,d)<=y && y<=max(b,d))
            return 0;
        // 向右发射水平射线，纵坐标区间只包含下端，避免重复计算顶点
        if((b>y)!=(d>y) && (cross>0)==(d>b)) inside = !inside;
    }
    return inside ? 1 : -1;
}

// 使用示例（放在 solve 里）
// vector<pair<ll,ll>> p = {{0,0},{4,0},{4,4},{0,4}};
// assert(point_in_polygon(p,{2,2})==1);
// assert(point_in_polygon(p,{0,2})==0);
// assert(point_in_polygon(p,{5,2})==-1);
