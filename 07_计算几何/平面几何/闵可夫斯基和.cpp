#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 输入两个逆时针凸包，可直接传 convex_hull 的结果，不重复首点，无边上中间点
// 坐标绝对值 <=10^18，输出所有点对之和的凸包，从最低最左点开始，O(n+m)
// 支持空集、单点、两点线段。叉积使用 __int128
namespace Minkowski{
using P = pair<ll,ll>;
P add(P a,P b){return {a.first+b.first,a.second+b.second};}
P sub(P a,P b){return {a.first-b.first,a.second-b.second};}
vector<P> sum(vector<P> a,vector<P> b){
    if(a.empty() || b.empty()) return {};
    auto prepare = [](vector<P>& h){
        auto it = min_element(h.begin(),h.end(),[](P x,P y){
            return tie(x.second,x.first)<tie(y.second,y.first);
        });
        rotate(h.begin(),it,h.end());
        vector<P> e;
        if(h.size()>1) for(int i=0;i<(int)h.size();i++)
            e.push_back(sub(h[(i+1)%h.size()],h[i]));
        return e;
    };
    auto x = prepare(a),y = prepare(b);
    auto half = [](P v){return v.second<0 || (!v.second && v.first<0);};
    auto less_angle = [&](P u,P v){
        if(half(u)!=half(v)) return half(u)<half(v);
        return (__int128)u.first*v.second>(__int128)u.second*v.first;
    };
    vector<P> h = {add(a[0],b[0])};
    size_t i = 0,j = 0;
    // 两组边已按极角排序，同方向边合并后只走一步
    while(i<x.size() || j<y.size()){
        P step;
        if(j==y.size() || (i<x.size() && less_angle(x[i],y[j]))) step = x[i++];
        else if(i==x.size() || less_angle(y[j],x[i])) step = y[j++];
        else step = add(x[i++],y[j++]);
        h.push_back(add(h.back(),step));
    }
    if(h.size()>1) h.pop_back();
    return h;
}
}

// 使用示例（放在 solve 里）
// auto h = Minkowski::sum({{0,0},{2,0}},{{0,0},{0,3}});
// assert(h.size()==4 && h[2]==make_pair(2LL,3LL));
