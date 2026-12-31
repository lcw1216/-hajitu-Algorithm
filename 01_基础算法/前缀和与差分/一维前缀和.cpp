#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// O(n) 建表，所有和须在 ll 内

// pre[i] 表示 nums 前 i 个元素之和，pre[0] = 0
vector<ll> prefix_sum(const vector<ll>& nums) {
    vector<ll> pre(nums.size() + 1, 0);
    for (size_t i = 0; i < nums.size(); ++i) {
        pre[i + 1] = pre[i] + nums[i];
    }
    return pre;
}

// 原数组下标从 0 开始，O(1) 查询闭区间 [l,r]
ll range_sum(const vector<ll>& pre,int l,int r){
    return pre[r+1]-pre[l];
}

// 使用示例（放在 solve 里）
// auto pre = prefix_sum({1,2,3});
// assert(range_sum(pre,1,2)==5);
