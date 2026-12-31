#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 长度 k 的连续子数组可重叠，返回 {是否有重复,是否有只出现一次的子数组}
// 期望 O(n)，空间 O(n)。用两组无符号滚动哈希，仍有碰撞可能
pair<bool,bool> window_stats(const vector<int>& a,int k){
    using U = unsigned long long;
    if(k<=0 || k>(int)a.size()) return {false,false};
    const U B = 1000000007,C = 1000000009;
    U x = 0,y = 0,p = 1,q = 1;
    for(int i=0;i<k;i++) p *= B,q *= C;
    struct Hash{
        size_t operator()(pair<U,U> t) const{
            return t.first^(t.second+0x9e3779b97f4a7c15ULL+(t.first<<6)+(t.first>>2));
        }
    };
    unordered_map<pair<U,U>,int,Hash> cnt;
    bool repeat = false;
    for(int i=0;i<(int)a.size();i++){
        x = x*B+(unsigned)a[i];
        y = y*C+(unsigned)a[i];
        if(i>=k){
            x -= p*(unsigned)a[i-k];
            y -= q*(unsigned)a[i-k];
        }
        if(i>=k-1 && ++cnt[{x,y}]>1) repeat = true;
    }
    for(auto& it:cnt) if(it.second==1) return {repeat,true};
    return {repeat,false};
}

bool has_repeated_window(const vector<int>& a,int k){return window_stats(a,k).first;}
bool smallestUniqueSubarray(const vector<int>& a,int k){return window_stats(a,k).second;}

// 使用示例（放在 solve 里）
// auto [repeated,unique_one] = window_stats({1,2,1,2},2);
// assert(repeated && unique_one); // 12 两次，21 一次
// assert(!smallestUniqueSubarray({1,1,1},2));
