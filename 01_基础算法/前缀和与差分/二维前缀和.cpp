#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 矩形数组，O(行数*列数) 建表

// pre[i][j] 表示前 i 行、前 j 列的元素和，第 0 行与第 0 列为边界
vector<vector<ll>> td_prefix_sum(const vector<vector<ll>>& nums) {
    int m = nums.size();
    int n = m == 0 ? 0 : nums[0].size();
    vector<vector<ll>> pre(m + 1, vector<ll>(n + 1, 0));
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            pre[i][j] = pre[i - 1][j] + pre[i][j - 1] - pre[i - 1][j - 1] + nums[i - 1][j - 1];
        }
    }
    return pre;
}

// 行列从 0 开始，左上到右下的闭矩形，O(1)
ll range_sum(const vector<vector<ll>>& p,int x1,int y1,int x2,int y2){
    return p[x2+1][y2+1]-p[x1][y2+1]-p[x2+1][y1]+p[x1][y1];
}

// 使用示例（放在 solve 里）
// auto p = td_prefix_sum({{1,2},{3,4}});
// assert(range_sum(p,0,1,1,1)==6);
