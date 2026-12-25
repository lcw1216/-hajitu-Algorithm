#include <bits/stdc++.h>
using namespace std;

// diff 的长度应为 n + 2，l、r 为从 1 开始的闭区间下标
void range_add(vector<int>& diff, int l, int r, int value) {
    diff[l] += value;
    diff[r + 1] -= value;
}

// 将差分数组表示的增量应用到原数组，原数组不被修改
vector<int> apply_diff(const vector<int>& nums, const vector<int>& diff) {
    vector<int> ans = nums;
    int delta = 0;
    for (size_t i = 1; i <= nums.size(); ++i) {
        delta += diff[i];
        ans[i - 1] += delta;
    }
    return ans;
}

// 使用示例：
// vector<int> a = {1, 2, 3};
// vector<int> diff(a.size() + 2, 0);
// range_add(diff, 1, 2, 5);
// auto ans = apply_diff(a, diff); // {6, 7, 3}
