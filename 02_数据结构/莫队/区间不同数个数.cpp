#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 无修改，qs 存从 0 开始的闭区间，按原询问顺序返回不同数个数
// 时间 O(n log n + q log q + (n+q)*sqrt(n))
vector<int> mo(const vector<ll>& a,const vector<pair<int,int>>& qs){
    int n = a.size(),q = qs.size(),B = max(1,(int)sqrt(n));
    auto b = a;
    sort(b.begin(),b.end());
    vector<int> id(n),cnt(n),ord(q),ans(q);
    for(int i=0;i<n;i++) id[i] = lower_bound(b.begin(),b.end(),a[i])-b.begin();
    iota(ord.begin(),ord.end(),0);
    sort(ord.begin(),ord.end(),[&](int i,int j){
        int x = qs[i].first/B,y = qs[j].first/B;
        if(x!=y) return x<y;
        return x%2 ? qs[i].second>qs[j].second : qs[i].second<qs[j].second;
    });
    int l = 0,r = -1,res = 0;
    // 换统计内容时主要改这两个函数
    auto add = [&](int i){if(++cnt[id[i]]==1) res++;};
    auto del = [&](int i){if(--cnt[id[i]]==0) res--;};
    for(int i:ord){
        auto [x,y] = qs[i];
        while(l>x) add(--l);
        while(r<y) add(++r);
        while(l<x) del(l++);
        while(r>y) del(r--);
        ans[i] = res;
    }
    return ans;
}

// 使用示例（放在 solve 里）
// auto ans = mo({3,2,3,1},{{1,3},{0,2}});
// assert(ans==vector<int>({3,2}));
