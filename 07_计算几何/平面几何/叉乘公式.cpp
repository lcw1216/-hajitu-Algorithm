#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// cross(A,B,C) 为向量 AB 和 AC 的叉积，正数表示 C 在有向直线 AB 左边
long double cross(long double ax,long double ay,long double bx,long double by,
                  long double cx,long double cy){
    return (bx-ax)*(cy-ay)-(by-ay)*(cx-ax);
}

// 线段 CD 严格穿过 AB 时，从左到右返回 1，从右到左返回 -1
// 不相交、端点相接或共线返回 0。O(1)，按数据尺度调整绝对误差
using Point2 = pair<long double,long double>;
int crossing(Point2 a,Point2 b,Point2 c,Point2 d,long double eps=1e-12L){
    auto side = [&](Point2 p,Point2 q,Point2 r){
        auto x = cross(p.first,p.second,q.first,q.second,r.first,r.second);
        return (x>eps)-(x<-eps);
    };
    int s = side(a,b,c);
    if(s*side(a,b,d)>=0 || side(c,d,a)*side(c,d,b)>=0) return 0;
    return s;
}

// 使用示例（放在 solve 里）
// assert(crossing({0,0},{2,0},{1,1},{1,-1})==1);
