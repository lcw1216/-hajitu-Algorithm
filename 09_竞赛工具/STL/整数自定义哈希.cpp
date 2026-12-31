#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 适用于整数键的 unordered_map 和 unordered_set，单次查找期望 O(1)
// 进程内种子固定，相同键始终返回相同哈希值，不能消除所有碰撞
struct CustomHash{
    size_t operator()(uint64_t x) const{
        static const uint64_t seed = chrono::steady_clock::now().time_since_epoch().count();
        x += seed+0x9e3779b97f4a7c15ULL;
        x = (x^(x>>30))*0xbf58476d1ce4e5b9ULL;
        x = (x^(x>>27))*0x94d049bb133111ebULL;
        return x^(x>>31);
    }
};

// 使用示例（放在 solve 里）
// unordered_map<ll,int,CustomHash> cnt;
// cnt.reserve(1000);
// cnt[-10]++;
// assert(cnt[-10]==1);
