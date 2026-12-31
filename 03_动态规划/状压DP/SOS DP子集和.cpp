#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// a[mask] 是集合 mask 的权值，长度必须是 2^n，所有中间和须在 ll 内
// 默认返回每个集合所有子集的权值和，super=true 改为超集和
// inverse=true 对同方向的结果反演。时间 O(n*2^n)，额外存储一份数组
vector<ll> sos(vector<ll> a,bool super=false,bool inverse=false){
    size_t n = a.size();
    assert(n && !(n&(n-1)));
    for(size_t bit=1;bit<n;bit<<=1){
        for(size_t s=0;s<n;s++){
            if(bool(s&bit)==super) continue;
            if(inverse) a[s] -= a[s^bit];
            else a[s] += a[s^bit];
        }
    }
    return a;
}

// 使用示例（放在 solve 里）
// vector<ll> a = {1,2,3,4};
// auto f = sos(a);
// assert(f==vector<ll>({1,3,4,10}));
// assert(sos(f,false,true)==a && sos(a,true)[0]==10);
