#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// h 传入凸包模板 convex_hull 的结果，逆时针，无重复首点和边上中间点
// 整数坐标绝对值 <= 10^18，返回最远点对距离的平方，O(n)
__int128 diameter2(const vector<pair<ll,ll>>& h){
    using I = __int128;
    int n = h.size();
    auto dis = [&](int i,int j){
        I x = h[i].first-h[j].first,y = h[i].second-h[j].second;
        return x*x+y*y;
    };
    if(n<2) return 0;
    if(n==2) return dis(0,1);
    I ans = 0;
    int j = 1;
    for(int i=0;i<n;i++){
        int k = (i+1)%n;
        auto area = [&](int v){
            auto [x,y] = h[i];
            return (I)(h[k].first-x)*(h[v].second-y)-(I)(h[k].second-y)*(h[v].first-x);
        };
        // 对边 i -> k，沿凸包找到离这条直线最远的顶点
        while(area((j+1)%n)>area(j)) j = (j+1)%n;
        ans = max({ans,dis(i,j),dis(k,j)});
    }
    return ans;
}

// 使用示例（放在 solve 里）
// vector<pair<ll,ll>> h = {{0,0},{3,0},{3,4},{0,4}};
// auto d2 = diameter2(h);
// assert(d2==25);
// long double d = sqrt((long double)d2);
// assert(d==5);
