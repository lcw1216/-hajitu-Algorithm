#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 1..n 初值相同，维护区间赋值和全局不同值个数。修改涉及 k 段时 O((k+1)log n)
struct ODT{
    map<int,ll> seg;
    map<ll,int> cnt;
    ODT(int n,ll x=0):seg{{1,x},{n+1,0}},cnt{{x,n}}{}
    // n+1 是哨兵，确保右端点等于 n 时也能安全分裂
    auto split(int x){
        auto it = seg.lower_bound(x);
        if(it->first==x) return it;
        return seg.emplace_hint(it,x,prev(it)->second);
    }
    void assign(int l,int r,ll x){
        auto end = split(r+1);
        auto it = split(l);
        while(it!=end){
            ll v = it->second;
            cnt[v] -= next(it)->first-it->first;
            if(cnt[v]==0) cnt.erase(v);
            it = seg.erase(it);
        }
        seg[l] = x;
        cnt[x] += r-l+1;
    }
    // 按闭区间块访问，work 接收左右端点和值，遍历中不要修改树
    template<class F>
    void perform(int l,int r,F work) const{
        for(auto it=prev(seg.upper_bound(l));it->first<=r;++it)
            work(max(l,it->first),min(r,next(it)->first-1),it->second);
    }
    int distinct() const{return cnt.size();}
};

// 使用示例（放在 solve 里）
// ODT t(5);
// t.assign(2,5,7);
// ll sum = 0;
// t.perform(1,5,[&](int l,int r,ll x){sum += (r-l+1)*x;});
// assert(t.distinct()==2 && sum==28);
