#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 统计 i<j 且 a[i]>a[j] 的对数，不改变原数组。时间 O(n log n)，空间 O(n)
ll inversion_count(vector<ll> a){
    vector<ll> tmp(a.size());
    function<ll(int,int)> dfs = [&](int l,int r)->ll{
        if(r-l<=1) return 0;
        int mid = l+(r-l)/2,i = l,j = mid;
        ll ans = dfs(l,mid)+dfs(mid,r);
        for(int k=l;k<r;k++){
            if(j==r || (i<mid && a[i]<=a[j])) tmp[k] = a[i++];
            else{
                tmp[k] = a[j++];
                ans += mid-i; // 左半段剩余的数都比当前数大
            }
        }
        copy(tmp.begin()+l,tmp.begin()+r,a.begin()+l);
        return ans;
    };
    return dfs(0,a.size());
}

// 使用示例（放在 solve 里）
// assert(inversion_count({3,1,1})==2);
// assert(inversion_count({})==0);
