#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 返回每个位置右边第一个严格更大的元素下标，找不到为 -1
// 下标从 0 开始，每个下标只入栈、出栈一次，O(n)
vector<int> next_greater(const vector<ll>& a){
    int n = a.size();
    vector<int> ans(n,-1);
    stack<int> st;
    for(int i=0;i<n;i++){
        // 改成 <= 就是找大于等于，改成 > 就是找严格更小
        while(!st.empty() && a[st.top()] < a[i]){
            ans[st.top()] = i;
            st.pop();
        }
        st.push(i);
    }
    return ans;
}

// 使用示例（放在 solve 里）
// auto ans = next_greater({2,2,5,1});
// assert(ans == vector<int>({2,2,-1,-1}));
