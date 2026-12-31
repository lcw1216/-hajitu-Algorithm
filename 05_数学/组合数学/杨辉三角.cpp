#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 生成第 0..n 行，a[i][j]=C(i,j)，0<=j<=i，时间与空间 O(n^2)
// mod>0 时取模，默认精确计算，n>66 的中间项会超过 ll
vector<vector<ll>> pascal(int n,ll mod=0){
    if(!mod && n>66) throw overflow_error("C(n,k)");
    vector<vector<ll>> a(n+1);
    for(int i=0;i<=n;i++){
        a[i].assign(i+1,mod==1 ? 0 : 1);
        for(int j=1;j<i;j++){
            __int128 x = (__int128)a[i-1][j]+a[i-1][j-1];
            a[i][j] = mod ? x%mod : x;
        }
    }
    return a;
}

// 使用示例（放在 solve 里）
// auto a = pascal(6);
// assert(a[6][2]==15 && pascal(6,7)[6][2]==1);
