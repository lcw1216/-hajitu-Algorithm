#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 下标从 0 开始，闭区间。建表 O(n)，修改、查询 O(sqrt(n))
// sum 已包含整块增量，单点实际值为 a[i]+tag[i/B]
struct Block{
    int B;
    vector<ll> a,sum,tag;
    Block(const vector<ll>& v):B(max(1,(int)sqrt(v.size()))),a(v){
        sum.resize(v.size()/B+1);
        tag.resize(sum.size());
        for(int i=0;i<(int)a.size();i++) sum[i/B] += a[i];
    }
    // [l,r] 每个数加 x
    void add(int l,int r,ll x){
        while(l<=r){
            int b = l/B;
            if(l%B==0 && r-l+1>=B){
                tag[b] += x;
                sum[b] += x*B;
                l += B;
            }else{
                a[l++] += x;
                sum[b] += x;
            }
        }
    }
    ll query(int l,int r){
        ll ans = 0;
        while(l<=r){
            int b = l/B;
            if(l%B==0 && r-l+1>=B){
                ans += sum[b];
                l += B;
            }else ans += a[l++]+tag[b];
        }
        return ans;
    }
};

// 使用示例（放在 solve 里）
// Block t({1,2,3,4});
// t.add(1,3,2);
// assert(t.query(0,2)==10);
