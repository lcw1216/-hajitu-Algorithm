#include <bits/stdc++.h>
using namespace std;

// pre[i] 表示 nums 前 i 个元素之和，pre[0] = 0
vector<int> prefix_sum(const vector<int>& nums) {
    vector<int> pre(nums.size() + 1, 0);
    for (size_t i = 0; i < nums.size(); ++i) {
        pre[i + 1] = pre[i] + nums[i];
    }
    return pre;
}

// 使用示例：
// vector<int> nums = {1, 2, 3};
// auto pre = prefix_sum(nums); // {0, 1, 3, 6}
