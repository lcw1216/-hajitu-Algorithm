#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 点编号 1..n。初始化后调用 add 加有向边，无向边要加两个方向
// 允许负边，要求无负环且路径权值绝对值小于 INF
struct Floyd{
    static constexpr ll INF = 1LL<<60;
    int n;
    vector<vector<ll>> d;
    Floyd(int n):n(n),d(n+1,vector<ll>(n+1,INF)){
        for(int i=1;i<=n;i++) d[i][i] = 0;
    }

    void add(int u,int v,ll w){
        d[u][v] = min(d[u][v],w); // 重边取最小值
    }

    // 全部加边后调用一次，d[i][j] 为最短距离，INF 表示不可达
    // 时间 O(n^3)，空间 O(n^2)，适合点数较少的图
    void run(){
        for(int k=1;k<=n;k++)
            for(int i=1;i<=n;i++){
                if(d[i][k]==INF) continue;
                for(int j=1;j<=n;j++){
                    if(d[k][j]==INF) continue;
                    d[i][j] = min(d[i][j],d[i][k]+d[k][j]);
                }
            }
    }
};

// 使用示例（放在 solve 里）
// Floyd f(3);
// f.add(1,2,5);
// f.add(2,3,-2);
// f.run();
// assert(f.d[1][3] == 3 && f.d[3][1] == Floyd::INF);
