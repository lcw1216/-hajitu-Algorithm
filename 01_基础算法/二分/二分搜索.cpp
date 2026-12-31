#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 在整数闭区间 [l,r] 找最后一个满足 check 的位置，条件必须先真后假
// 无解返回 nullopt，允许答案为负数。O(log(区间长度+1))
template<class F>
optional<int> bins(int l,int r,F check){
    ll lo = l,hi = r;
    optional<int> ans;
    while(lo<=hi){
        int mid = lo+(hi-lo)/2;
        if(check(mid)){
            ans = mid;
            lo = (ll)mid+1;
        }else hi = (ll)mid-1;
    }
    return ans;
}

// 使用示例（放在 solve 里）
// auto pos = bins(-10,100,[](int x){return x<=42;});
// assert(pos && *pos==42);
// assert(!bins(1,5,[](int x){return x<0;}));
