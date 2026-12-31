#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 每次更新 O(1)，最后统一还原 O(n)

// diff 的长度应为 n + 1，l、r 为从 0 开始的闭区间下标
void range_add(vector<ll>& diff, int l, int r, ll value) {
    diff[l] += value;
    diff[r + 1] -= value;
}

// 将差分数组表示的增量应用到原数组，原数组不被修改
vector<ll> apply_diff(const vector<ll>& nums, const vector<ll>& diff) {
    vector<ll> ans = nums;
    ll delta = 0;
    for (size_t i = 0; i < nums.size(); ++i) {
        delta += diff[i];
        ans[i] += delta;
    }
    return ans;
}

// 使用示例（放在 solve 里）
// vector<ll> a = {1,2,3},diff(a.size()+1);
// range_add(diff,0,1,5);
// auto ans = apply_diff(a,diff);
// assert(ans==vector<ll>({6,7,3}));
