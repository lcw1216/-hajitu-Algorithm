#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 判断 0 起闭区间 [l,r] 是否恰好由 1..k 各两份组成，k 为区间长度的一半
// 预处理 O(n)，查询 O(1)。无符号随机哈希有碰撞可能，可指定 seed 复现
struct PairHash{
    using U = unsigned long long;
    vector<U> pre,target;
    vector<int> bad;
    PairHash(const vector<int>& a,U seed=chrono::steady_clock::now().time_since_epoch().count()){
        int n = a.size();
        mt19937_64 rng(seed);
        vector<U> h(n/2+1);
        target.resize(h.size());
        for(int i=1;i<=n/2;i++){
            h[i] = rng();
            target[i] = target[i-1]+2*h[i];
        }
        pre.resize(n+1);
        bad.resize(n+1);
        for(int i=0;i<n;i++){
            bool ok = a[i]>=1 && a[i]<=n/2;
            pre[i+1] = pre[i]+(ok ? h[a[i]] : 0);
            bad[i+1] = bad[i]+!ok;
        }
    }
    bool query(int l,int r) const{
        int len = r-l+1;
        return len%2==0 && bad[r+1]==bad[l] && pre[r+1]-pre[l]==target[len/2];
    }
};

// 使用示例（放在 solve 里）
// PairHash t({2,1,2,1,0},42);
// assert(t.query(0,3) && !t.query(1,2) && !t.query(3,4));
