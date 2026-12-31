#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 同阶方阵，模数为正，返回非负余数。乘法 O(d^3)
using Matrix = vector<vector<ll>>;
Matrix mul(const Matrix& a,const Matrix& b,ll mod=1000000007){
    int n = a.size();
    Matrix c(n,vector<ll>(n));
    for(int i=0;i<n;i++) for(int k=0;k<n;k++) if(a[i][k]){
        for(int j=0;j<n;j++){
            ll& x = c[i][j];
            x = (x+(__int128)a[i][k]*b[k][j])%mod;
            if(x<0) x += mod;
        }
    }
    return c;
}

// k>=0，零次幂返回单位矩阵对 mod 取模，O(d^3 log(k+1))
Matrix matrix_pow(Matrix a,ll k,ll mod=1000000007){
    int n = a.size();
    Matrix ans(n,vector<ll>(n));
    for(int i=0;i<n;i++) ans[i][i] = 1%mod;
    for(;k;k>>=1){
        if(k&1) ans = mul(ans,a,mod);
        a = mul(a,a,mod);
    }
    return ans;
}

// 原题应用：把 01 串重复 k 次，统计形如若干个 0 后接若干个 1 的非空子序列
ll count_sorted_subseq(const string& s,ll k){
    const ll mod = 1000000007;
    Matrix a = {{1,0},{0,1}};
    for(char c:s){
        if(c=='0') a[0][0] = 2*a[0][0]%mod;
        else{
            a[1][0] = (2*a[1][0]+a[0][0])%mod;
            a[1][1] = 2*a[1][1]%mod;
        }
    }
    auto b = matrix_pow(a,k);
    return (b[0][0]+b[1][0]+mod-1)%mod;
}

// 使用示例（放在 solve 里）
// auto f = matrix_pow({{1,1},{1,0}},10);
// assert(f[0][1]==55 && count_sorted_subseq("10",1)==2);
