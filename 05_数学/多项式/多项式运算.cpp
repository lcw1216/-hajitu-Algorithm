#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 自带 NTT，可单独复制。系数从常数项开始，所有运算模 998244353
namespace Poly{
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

// 加减法 O(n)，sub=true 表示 a-b，保留高位零
vector<int> add(vector<int> a,const vector<int>& b,bool sub=false){
    a.resize(max(a.size(),b.size()));
    for(int i=0;i<(int)a.size();i++){
        ll y = i<(int)b.size() ? b[i] : 0;
        a[i] = ((a[i]+(sub ? -y : y))%mod+mod)%mod;
    }
    return a;
}

// 牛顿迭代求 a 的乘法逆元前 n 项，要求常数项非零模 mod，1<=n<=2^22
// 若 a*b=1 mod x^k，改成 b*(2-a*b) 后误差阶数翻倍，O(n log n)
vector<int> inverse(const vector<int>& a,int n){
    if(a.empty() || a[0]%mod==0 || n<1 || n>(1<<22)) throw invalid_argument("inverse");
    vector<int> b = {power((a[0]%mod+mod)%mod,mod-2)};
    while((int)b.size()<n){
        int len = min(n,2*(int)b.size());
        vector<int> f(a.begin(),a.begin()+min(len,(int)a.size()));
        auto c = multiply(f,b);
        c.resize(len);
        for(int& x:c) x = (mod-x)%mod;
        c[0] = (c[0]+2)%mod;
        b = multiply(b,c);
        b.resize(len);
    }
    return b;
}

// 求导和积分均为 O(n)，积分常数取 0，输入长度小于 mod
vector<int> derivative(const vector<int>& a){
    vector<int> b;
    for(int i=1;i<(int)a.size();i++) b.push_back(((ll)i*a[i]%mod+mod)%mod);
    return b;
}
vector<int> integral(const vector<int>& a){
    vector<int> b(a.size()+1),inv(a.size()+2,1);
    for(int i=1;i<=(int)a.size();i++){
        if(i>1) inv[i] = (ll)(mod-mod/i)*inv[mod%i]%mod;
        b[i] = ((ll)a[i-1]*inv[i]%mod+mod)%mod;
    }
    return b;
}
}

// 使用示例（放在 solve 里）
// auto b = Poly::inverse({1,-1},4); // 1/(1-x)
// assert(b==vector<int>({1,1,1,1}));
// assert(Poly::derivative(Poly::integral(b))==b);
// assert(Poly::add({3,5},{1,2},true)==vector<int>({2,3}));
