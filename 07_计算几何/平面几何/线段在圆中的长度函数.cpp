#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 计算线段 AB 落在若干圆盘并集内的长度，重叠部分只算一次
// circles 每项是 {圆心 x,圆心 y,非负半径}，时间 O(m log m)
using Real = long double;
Real circle_length(Real ax,Real ay,Real bx,Real by,const vector<array<Real,3>>& circles){
    Real dx = bx-ax,dy = by-ay,len = hypot(dx,dy);
    if(len==0) return 0;
    dx /= len;
    dy /= len;
    vector<pair<Real,Real>> seg;
    for(auto [x,y,r]:circles){
        // 投影到以 A 为原点、AB 为正方向的数轴
        Real mid = (x-ax)*dx+(y-ay)*dy;
        Real h = abs((x-ax)*dy-(y-ay)*dx);
        if(h>=r) continue;
        Real half = sqrt((r-h)*(r+h));
        Real l = max(0.0L,mid-half),right = min(len,mid+half);
        if(l<right) seg.push_back({l,right});
    }
    sort(seg.begin(),seg.end());
    Real ans = 0,end = 0;
    for(auto [l,r]:seg){
        if(r>end) ans += r-max(l,end);
        end = max(end,r);
    }
    return ans;
}

// 使用示例（放在 solve 里）
// auto len = circle_length(-3,0,3,0,{{0,0,1},{1,0,1}});
// assert(abs(len-3)<1e-10);
