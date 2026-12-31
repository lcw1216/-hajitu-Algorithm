#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 有向直线 a->b 左侧（含边界）为保留区域，要求 a!=b
// 求所有半平面与 [-bound,bound]^2 的交，按逆时针返回顶点
// 只处理有面积的交集，无解或退化为点、线段返回空。无界区域会被方框截断
// 若要原始有界交集，bound 需覆盖全部顶点。时间 O(n log n)，空间 O(n)
namespace HPI{
using D = long double;
using P = complex<D>;
struct Line{P a,b;};
D cross(P a,P b){return imag(conj(a)*b);}
vector<P> intersect(vector<Line> lines,D bound,D eps=1e-12L){
    P a(-bound,-bound),b(bound,-bound),c(bound,bound),d(-bound,bound);
    lines.insert(lines.end(),{{a,b},{b,c},{c,d},{d,a}});
    struct Half{P p,v; D angle;};
    vector<Half> h;
    for(auto line:lines){
        P v = line.b-line.a;
        v /= abs(v);
        D angle = arg(v);
        if(angle<0) angle += 2*acos(-1.0L);
        h.push_back({line.a,v,angle});
    }
    sort(h.begin(),h.end(),[](const Half& x,const Half& y){return x.angle<y.angle;});
    auto outside = [&](const Half& l,P p){return cross(l.v,p-l.p)<-eps;};
    auto meet = [](const Half& x,const Half& y){
        return x.p+x.v*(cross(y.p-x.p,y.v)/cross(x.v,y.v));
    };
    vector<Half> unique_lines;
    for(auto l:h){
        if(!unique_lines.empty() && l.angle-unique_lines.back().angle<=eps){
            // 同方向只留限制更强的一条
            if(outside(l,unique_lines.back().p)) unique_lines.back() = l;
        }else unique_lines.push_back(l);
    }
    deque<Half> q;
    for(auto l:unique_lines){
        while(q.size()>1 && outside(l,meet(q[q.size()-2],q.back()))) q.pop_back();
        while(q.size()>1 && outside(l,meet(q[0],q[1]))) q.pop_front();
        if(!q.empty() && abs(cross(q.back().v,l.v))<=eps) return {};
        q.push_back(l);
    }
    while(q.size()>2 && outside(q.front(),meet(q[q.size()-2],q.back()))) q.pop_back();
    while(q.size()>2 && outside(q.back(),meet(q[0],q[1]))) q.pop_front();
    if(q.size()<3 || abs(cross(q.front().v,q.back().v))<=eps) return {};
    vector<P> ans;
    for(int i=0;i<(int)q.size();i++){
        P p = meet(q[i],q[(i+1)%q.size()]);
        if(ans.empty() || abs(p-ans.back())>eps) ans.push_back(p);
    }
    if(ans.size()>1 && abs(ans.front()-ans.back())<=eps) ans.pop_back();
    D area = 0;
    for(int i=2;i<(int)ans.size();i++) area += cross(ans[i-1]-ans[0],ans[i]-ans[0]);
    if(area<=eps*eps) return {};
    return ans;
}
}

// 使用示例（放在 solve 里）
// // y>=0，x>=0，x+y<=2，交集为三角形
// vector<HPI::Line> lines = {{{0,0},{1,0}},{{0,1},{0,0}},{{2,0},{0,2}}};
// auto p = HPI::intersect(lines,10);
// assert(p.size()==3);
