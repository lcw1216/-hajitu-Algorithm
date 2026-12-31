#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 默认按时间初始化，传固定种子方便复现对拍失败的数据
struct Random{
    mt19937_64 rng;
    Random(uint64_t seed=chrono::steady_clock::now().time_since_epoch().count()):rng(seed){}
    // 均匀生成闭区间 [l,r] 的整数，要求 l<=r，期望 O(1)
    ll get(ll l,ll r){
        return uniform_int_distribution<ll>(l,r)(rng);
    }
    // 返回 1..n 的随机排列，数组下标从 0 开始，O(n)
    vector<int> perm(int n){
        vector<int> a(n);
        iota(a.begin(),a.end(),1);
        shuffle(a.begin(),a.end(),rng);
        return a;
    }
};

// 使用示例（放在 solve 里）
// Random rnd(42);
// ll x = rnd.get(-5,5);
// auto p = rnd.perm(10);
// assert(-5<=x && x<=5 && p.size()==10);
