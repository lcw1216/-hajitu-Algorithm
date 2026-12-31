#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 原地复数变换，长度为 2 的幂。inv=true 表示逆变换
using Complex = complex<long double>;
void fft(vector<Complex>& a,bool inv){
    int n = a.size();
    for(int i=1,j=0;i<n;i++){
        int bit = n>>1;
        while(j&bit) j ^= bit,bit >>= 1;
        j ^= bit;
        if(i<j) swap(a[i],a[j]);
    }
    for(int len=2;len<=n;len*=2){
        auto root = polar(1.0L,(inv ? -2 : 2)*acos(-1.0L)/len);
        for(int i=0;i<n;i+=len){
            Complex w = 1;
            for(int j=i;j<i+len/2;j++){
                Complex x = a[j],y = a[j+len/2]*w;
                a[j] = x+y;
                a[j+len/2] = x-y;
                w *= root;
            }
        }
    }
    if(inv) for(auto& x:a) x /= n;
}

// 整数多项式乘法，系数从常数项开始。O(n log n)，结果须在 ll 内
// 浮点误差超过 0.5 时取整会出错，大系数精确取模请用 NTT
vector<ll> fft_mul(const vector<ll>& a,const vector<ll>& b){
    if(a.empty() || b.empty()) return {};
    int need = a.size()+b.size()-1,n = 1;
    while(n<need) n *= 2;
    vector<Complex> x(n),y(n);
    for(int i=0;i<(int)a.size();i++) x[i] = a[i];
    for(int i=0;i<(int)b.size();i++) y[i] = b[i];
    fft(x,false);
    fft(y,false);
    for(int i=0;i<n;i++) x[i] *= y[i];
    fft(x,true);
    vector<ll> c(need);
    for(int i=0;i<need;i++) c[i] = llround(x[i].real());
    return c;
}

// 使用示例（放在 solve 里）
// auto c = fft_mul({1,2},{3,-1});
// assert(c==vector<ll>({3,5,-2}));
