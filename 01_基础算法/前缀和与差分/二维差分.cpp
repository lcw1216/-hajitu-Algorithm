#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 每次修改 O(1)，最后统一还原 O(行数*列数)

// diff 的行列大小应分别为 m + 2、n + 2，坐标从 0 开始且区间为闭区间
void range_add(vector<vector<ll>>& diff, int x1, int y1, int x2, int y2, ll value) {
    // 内部留出第 0 行和第 0 列，便于还原
    ++x1; ++y1; ++x2; ++y2;
    diff[x1][y1] += value;
    diff[x1][y2 + 1] -= value;
    diff[x2 + 1][y1] -= value;
    diff[x2 + 1][y2 + 1] += value;
}

// 将差分数组表示的增量应用到原矩阵，原矩阵不被修改
vector<vector<ll>> apply_diff(const vector<vector<ll>>& nums, vector<vector<ll>> diff) {
    int m = nums.size();
    int n = m == 0 ? 0 : nums[0].size();
    vector<vector<ll>> ans = nums;
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            diff[i][j] += diff[i - 1][j] + diff[i][j - 1] - diff[i - 1][j - 1];
            ans[i - 1][j - 1] += diff[i][j];
        }
    }
    return ans;
}

// 使用示例（放在 solve 里）
// vector<vector<ll>> a(2,vector<ll>(3,1)),diff(4,vector<ll>(5));
// range_add(diff,0,1,1,2,10);
// auto ans = apply_diff(a,diff);
// assert(ans[0][0]==1 && ans[1][2]==11);
