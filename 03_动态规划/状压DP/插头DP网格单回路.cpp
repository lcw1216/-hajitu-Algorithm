#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// '.' 为可用格，'#' 为障碍。统计经过每个可用格恰好一次的无向单回路
// 只连上下左右，不区分起点和方向。返回方案数模 mod，要求 mod>0
// 矩形网格，列数 m<=14，建议把较短边作为列。每格最多 O(S*m)，S 为轮廓状态数
int plug_count(const vector<string>& g,int mod=1000000007){
    if(g.empty() || g[0].empty()) return 0;
    int n = g.size(),m = g[0].size(),last = -1;
    assert(m<=14 && mod>0);
    for(int i=0;i<n;i++) for(int j=0;j<m;j++)
        if(g[i][j]=='.') last = i*m+j;
    if(last<0) return 0;
    // 每个插头占 4 位，0 表示无边，相同非零编号表示同一条路径的两端
    using U = unsigned long long;
    unordered_map<U,int> dp,next;
    dp[0] = 1%mod;
    for(int i=0;i<n;i++) for(int j=0;j<m;j++){
        next.clear();
        for(const auto& item:dp){
            U state = item.first;
            int ways = item.second;
            // 位置 0 是左边，位置 1..m 是各列上边
            int a[15] = {};
            for(int k=0;k<=m;k++) a[k] = (state>>(4*k))&15;
            int x = a[0],y = a[j+1];
            a[0] = a[j+1] = 0;
            auto put = [&](int right,int down){
                a[0] = right;
                a[j+1] = down;
                // 按第一次出现的顺序重编号，合并等价状态
                int id[16] = {},cnt = 0;
                U key = 0;
                for(int k=0;k<=m;k++) if(a[k]){
                    if(!id[a[k]]) id[a[k]] = ++cnt;
                    key |= U(id[a[k]])<<(4*k);
                }
                int& v = next[key];
                v = ((ll)v+ways)%mod;
            };
            if(g[i][j]=='#'){
                if(!x && !y) put(0,0);
                continue;
            }
            bool right = j+1<m && g[i][j+1]=='.';
            bool down = i+1<n && g[i+1][j]=='.';
            if(!x && !y){
                if(right && down) put(15,15); // 开一条新路径
            }else if(!x || !y){
                if(right) put(x+y,0);
                if(down) put(0,x+y);
            }else if(x!=y){
                for(int& v:a) if(v==y) v = x;
                put(0,0);
            }else if(i*m+j==last){
                put(0,0); // 只允许在最后一个可用格闭合
            }
        }
        dp.swap(next);
    }
    return dp[0];
}

// 使用示例（放在 solve 里）
// assert(plug_count({"..",".."})==1);
// assert(plug_count({"...","...","..."})==0);
// assert(plug_count({"...",".#.","..."})==1);
