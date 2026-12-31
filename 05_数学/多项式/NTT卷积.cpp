#include <bits/stdc++.h>
using namespace std;
using ll = long long;

namespace NTT{
const int mod = 998244353;
int power(int x,int k){
    int ans = 1;
    for(;k;k>>=1){
        if(k&1) ans = (ll)ans*x%mod;
        x = (ll)x*x%mod;
    }
    return ans;
}

// 原地变换，长度为 2 的幂，输入已归一化到 [0,mod)
void ntt(vector<int>& a,bool inv){
    int n = a.size();
    for(int i=1,j=0;i<n;i++){
        int bit = n>>1;
        while(j&bit) j ^= bit,bit >>= 1;
        j ^= bit;
        if(i<j) swap(a[i],a[j]);
    }
    for(int len=2;len<=n;len*=2){
        int root = power(3,(mod-1)/len);
        if(inv) root = power(root,mod-2);
        for(int i=0;i<n;i+=len){
            int w = 1;
            for(int j=i;j<i+len/2;j++){
                int x = a[j],y = (ll)a[j+len/2]*w%mod;
                a[j] = (x+y)%mod;
                a[j+len/2] = (x-y+mod)%mod;
                w = (ll)w*root%mod;
            }
        }
    }
    if(inv){
        int k = power(n,mod-2);
        for(int& x:a) x = (ll)x*k%mod;
    }
}

// 低次项在前，返回普通卷积模 998244353，结果长度最多 2^23，O(n log n)
vector<int> multiply(vector<int> a,vector<int> b){
    if(a.empty() || b.empty()) return {};
    if(a.size()+b.size()-1>(1<<23)) throw length_error("NTT");
    int need = a.size()+b.size()-1,n = 1;
    while(n<need) n *= 2;
    a.resize(n);
    b.resize(n);
    for(int& x:a) x = (x%mod+mod)%mod;
    for(int& x:b) x = (x%mod+mod)%mod;
    ntt(a,false);
    ntt(b,false);
    for(int i=0;i<n;i++) a[i] = (ll)a[i]*b[i]%mod;
    ntt(a,true);
    a.resize(need);
    return a;
}
}

// 使用示例（放在 solve 里）
// auto c = NTT::multiply({1,2},{3,-1});
// assert(c==vector<int>({3,5,998244351}));
