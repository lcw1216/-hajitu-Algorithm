#include <bits/stdc++.h>
using namespace std;

// 按题目修改 check；在搜索范围内应满足先 false 后 true
bool check(int x) {
    return x <= 42;
}

// 返回 [l, r] 内最后一个满足 check 的整数，无解时返回 -1
int bins(int l, int r) {
    int ans = -1;
    while (l <= r) {
        int mid = l + (r - l) / 2;
        if (check(mid)) {
            ans = mid;
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }
    return ans;
}
