#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 数组不带修改，预处理 O(n log n)，查询 O(1)
struct ST{
    vector<int> lg;
    vector<vector<ll>> st;
    bool get_max;

    // 默认求最大值，传 false 求最小值
    ST(const vector<ll>& a,bool get_max=true):get_max(get_max){
        int n = a.size();
        lg.resize(n+1);
        for(int i=2;i<=n;i++) lg[i] = lg[i/2]+1;
        st.push_back(a);
        for(int j=1;j<=lg[n];j++){
            int len = 1<<j;
            st.emplace_back(n-len+1);
            for(int i=0;i<=n-len;i++)
                st[j][i] = merge_val(st[j-1][i],st[j-1][i+len/2]);
        }
    }

    ll merge_val(ll x,ll y) const{
        return get_max ? max(x,y) : min(x,y);
    }

    // 闭区间 [l,r]，要求 0 <= l <= r < n
    ll query(int l,int r) const{
        int j = lg[r-l+1];
        return merge_val(st[j][l],st[j][r-(1<<j)+1]);
    }
};

// 使用示例（放在 solve 里）
// vector<ll> a = {7,2,5,3};
// ST mx(a),mn(a,false);
// assert(mx.query(1,3) == 5 && mn.query(0,2) == 2);
