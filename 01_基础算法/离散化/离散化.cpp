#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// O(n log n)，返回排序去重后的原值表，原数组不变
vector<ll> discrete(vector<ll> a){
    sort(a.begin(),a.end());
    a.erase(unique(a.begin(),a.end()),a.end());
    return a;
}

// 在原值表 b 中查 x 的编号，从 0 开始，不存在返回 -1
int get_id(const vector<ll>& b,ll x){
    int i = lower_bound(b.begin(),b.end(),x)-b.begin();
    if(i == (int)b.size() || b[i] != x) return -1;
    return i;
}

// 使用示例（放在 solve 里）
// vector<ll> a = {50,-7,50,20};
// auto b = discrete(a);
// int id = get_id(b,20);
// assert(id == 1 && b[id] == 20);
// assert(get_id(b,30) == -1);
// // 用于下标从 1 开始的树状数组时，已存在的值用 id+1
