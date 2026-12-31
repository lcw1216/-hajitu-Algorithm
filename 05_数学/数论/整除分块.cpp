#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// n>=0，按 n/i 相同的区间枚举 i=1..n，O(sqrt(n)) 次调用
// 每次将闭区间 [l,r] 和商 q 传给函数 work，无需保存所有区间
template<class F>
void divide_blocks(ll n,F work){
    for(ll l=1;l<=n;){
        ll q = n/l;
        ll r = n/q; // 商仍为 q 的最右位置
        work(l,r,q);
        if(r==n) break;
        l = r+1;
    }
}

// 使用示例（放在 solve 里）
// // 计算 sum floor(n/i)，大数据时注意答案是否超出 ll
// ll n = 5,ans = 0;
// divide_blocks(n,[&](ll l,ll r,ll q){
//     ans += (r-l+1)*q;
// });
// assert(ans==10); // 5+2+1+1+1
