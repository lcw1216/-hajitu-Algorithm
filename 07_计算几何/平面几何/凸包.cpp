#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 整数点用 {x,y} 表示，坐标绝对值不超过 10^18
using P = pair<ll,ll>;
__int128 turn(P a,P b,P c){
    return (__int128)(b.first-a.first)*(c.second-a.second)
          -(__int128)(b.second-a.second)*(c.first-a.first);
}

// Andrew 单调链，O(n log n)。从字典序最小点开始逆时针返回凸包，不重复首点
// 自动去重，去掉边上的中间点，全共线只留两个端点
vector<P> convex_hull(vector<P> a){
    sort(a.begin(),a.end());
    a.erase(unique(a.begin(),a.end()),a.end());
    int n = a.size();
    if(n<=2) return a;
    vector<P> h;
    for(int pass=0;pass<2;pass++){
        int start = h.size();
        for(P p:a){
            // 非左转时弹出中间点，正序建下凸壳，逆序建上凸壳
            while((int)h.size()>=start+2 && turn(h[h.size()-2],h.back(),p)<=0)
                h.pop_back();
            h.push_back(p);
        }
        h.pop_back(); // 终点会在另一半作为起点加入
        reverse(a.begin(),a.end());
    }
    return h;
}

// 使用示例（放在 solve 里）
// vector<P> a = {{0,0},{1,0},{2,0},{0,2},{0,0}};
// auto h = convex_hull(a);
// assert(h==vector<P>({{0,0},{2,0},{0,2}}));
