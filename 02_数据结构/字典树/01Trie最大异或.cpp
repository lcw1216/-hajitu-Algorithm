#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 维护 0..2^31-1 的整数，插入和查询均 O(31)
struct BitTrie{
    vector<array<int,2>> t = {{{0,0}}};
    void insert(int x){
        int u = 0;
        for(int i=30;i>=0;i--){
            int b = x>>i&1;
            if(!t[u][b]){
                t[u][b] = t.size();
                t.push_back({0,0});
            }
            u = t[u][b];
        }
    }
    // 返回集合中某个数与 x 异或后的最大值，空集合返回 -1
    int query(int x){
        if(t.size()==1) return -1;
        int u = 0,ans = 0;
        for(int i=30;i>=0;i--){
            int b = x>>i&1;
            if(t[u][b^1]){
                b ^= 1;
                ans |= 1<<i;
            }
            u = t[u][b];
        }
        return ans;
    }
};

// 使用示例（放在 solve 里）
// BitTrie t;
// t.insert(5);
// t.insert(2);
// assert(t.query(3)==6);
