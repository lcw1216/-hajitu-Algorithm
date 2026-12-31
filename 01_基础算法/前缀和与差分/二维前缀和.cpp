#include <bits/stdc++.h>
using namespace std;

// pre[i][j] 表示前 i 行、前 j 列的元素和，第 0 行与第 0 列为边界
vector<vector<int>> td_prefix_sum(const vector<vector<int>>& nums) {
    int m = nums.size();
    int n = m == 0 ? 0 : nums[0].size();
    vector<vector<int>> pre(m + 1, vector<int>(n + 1, 0));
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            pre[i][j] = pre[i - 1][j] + pre[i][j - 1] - pre[i - 1][j - 1] + nums[i - 1][j - 1];
        }
    }
    return pre;
}

// 使用示例：
// vector<vector<int>> nums = {{1, 2}, {3, 4}};
// auto pre = td_prefix_sum(nums);
// 子矩阵和 pre[x2][y2] - pre[x1-1][y2] - pre[x2][y1-1] + pre[x1-1][y1-1]
// 其中 x1、y1、x2、y2 是从 1 开始的闭区间坐标
