#include <bits/stdc++.h>
using namespace std;

// diff 的行列大小应分别为 m + 2、n + 2，坐标从 1 开始且区间为闭区间
void range_add(vector<vector<int>>& diff, int x1, int y1, int x2, int y2, int value) {
    diff[x1][y1] += value;
    diff[x1][y2 + 1] -= value;
    diff[x2 + 1][y1] -= value;
    diff[x2 + 1][y2 + 1] += value;
}

// 将差分数组表示的增量应用到原矩阵，原矩阵不被修改
vector<vector<int>> apply_diff(const vector<vector<int>>& nums, vector<vector<int>> diff) {
    int m = nums.size();
    int n = m == 0 ? 0 : nums[0].size();
    vector<vector<int>> ans = nums;
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            diff[i][j] += diff[i - 1][j] + diff[i][j - 1] - diff[i - 1][j - 1];
            ans[i - 1][j - 1] += diff[i][j];
        }
    }
    return ans;
}

// 使用示例：
// vector<vector<int>> a(2, vector<int>(3, 1));
// vector<vector<int>> diff(4, vector<int>(5, 0));
// range_add(diff, 1, 2, 2, 3, 10);
// auto ans = apply_diff(a, diff);
