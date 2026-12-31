#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 增广矩阵 n 行 m+1 列，最后一列是常数项，n,m>=1，传入副本
// 返回 {解的类型,一组解}，0 无解，1 唯一解，2 无穷多解（自由元置 0）
// 浮点运算按数据范围调整 eps，时间 O(n*m*min(n,m))
pair<int,vector<double>> gauss(vector<vector<double>> a,double eps=1e-9){
    int n = a.size(),m = a[0].size()-1,r = 0;
    vector<int> pos(m,-1);
    for(int j=0;j<m && r<n;j++){
        int p = r;
        for(int i=r+1;i<n;i++) if(abs(a[i][j])>abs(a[p][j])) p = i;
        if(abs(a[p][j])<=eps) continue;
        swap(a[p],a[r]);
        pos[j] = r;
        double v = a[r][j];
        for(int k=j;k<=m;k++) a[r][k] /= v;
        for(int i=0;i<n;i++) if(i!=r){
            double t = a[i][j];
            for(int k=j;k<=m;k++) a[i][k] -= t*a[r][k];
        }
        r++;
    }
    for(int i=r;i<n;i++) if(abs(a[i][m])>eps) return {0,{}};
    vector<double> x(m);
    for(int j=0;j<m;j++) if(pos[j]!=-1) x[j] = a[pos[j]][m];
    return {r==m ? 1 : 2,x};
}

// 使用示例（放在 solve 里）
// auto [type,x] = gauss({{1,1,5},{1,-1,1}});
// assert(type==1 && abs(x[0]-3)<1e-8 && abs(x[1]-2)<1e-8);
