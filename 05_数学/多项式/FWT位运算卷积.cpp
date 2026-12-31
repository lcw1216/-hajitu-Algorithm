#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// a,b 等长且长度 n 是 2 的幂，返回 c[k]=所有 i op j=k 的 a[i]*b[j] 之和
// op 为 '|','&','^'，结果模 998244353，时间 O(n log n)
vector<int> fwt_mul(vector<int> a,vector<int> b,char op){
    const int mod = 998244353;
    int n = a.size();
    assert(n && !(n&(n-1)) && a.size()==b.size());
    assert(op=='|' || op=='&' || op=='^');
    auto trans = [&](vector<int>& v,bool inv){
        for(int& x:v) x = (x%mod+mod)%mod;
        for(int len=1;len<n;len*=2){
            for(int i=0;i<n;i+=len*2) for(int j=i;j<i+len;j++){
                int& x = v[j];
                int& y = v[j+len];
                if(op=='|') y = (y+(inv ? mod-x : x))%mod;
                else if(op=='&') x = (x+(inv ? mod-y : y))%mod;
                else{
                    int u = (x+y)%mod,vv = (x-y+mod)%mod;
                    // 逆变换每层除以 2，奇数先加模数
                    x = inv ? (u+(u&1)*mod)/2 : u;
                    y = inv ? (vv+(vv&1)*mod)/2 : vv;
                }
            }
        }
    };
    trans(a,false);
    trans(b,false);
    for(int i=0;i<n;i++) a[i] = (ll)a[i]*b[i]%mod;
    trans(a,true);
    return a;
}

// 使用示例（放在 solve 里）
// auto c = fwt_mul({1,2},{3,4},'^');
// assert(c==vector<int>({11,10}));
