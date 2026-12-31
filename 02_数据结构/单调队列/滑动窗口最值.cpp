#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ans[i] 是 a[i..i+k-1] 的最大值，传 false 求最小值
// 下标从 0 开始，k 不在 [1,n] 时返回空数组，O(n)
vector<ll> window(const vector<ll>& a,int k,bool get_max=true){
    int n = a.size();
    vector<ll> ans;
    if(k<1 || k>n) return ans;
    deque<int> q;
    for(int i=0;i<n;i++){
        if(!q.empty() && q.front() <= i-k) q.pop_front();
        while(!q.empty() && (get_max ? a[q.back()]<=a[i] : a[q.back()]>=a[i]))
            q.pop_back();
        q.push_back(i);
        if(i>=k-1) ans.push_back(a[q.front()]);
    }
    return ans;
}

// 使用示例（放在 solve 里）
// vector<ll> a = {3,1,4,2};
// assert(window(a,2) == vector<ll>({3,4,4}));
// assert(window(a,2,false) == vector<ll>({1,1,2}));
