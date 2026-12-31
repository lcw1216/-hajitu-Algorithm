#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// nxt[i] 表示 i 的下一站，编号 1..n，0 表示走到尽头，允许有环
// 预处理 O(63n)，查询 O(63)，适用于非负 ll 步数
struct Jump{
    vector<vector<int>> up;
    Jump(vector<int> nxt){
        nxt[0] = 0;
        up.assign(63,nxt);
        for(int j=1;j<63;j++)
            for(int i=1;i<(int)nxt.size();i++)
                up[j][i] = up[j-1][up[j-1][i]];
    }
    // 返回从 x 走 k 步的终点
    int query(int x,ll k){
        for(int j=0;k>0;j++,k>>=1) if(k&1) x = up[j][x];
        return x;
    }
};

// 使用示例（放在 solve 里）
// Jump t({0,2,3,1});
// assert(t.query(1,1000000000000000000LL)==2);
