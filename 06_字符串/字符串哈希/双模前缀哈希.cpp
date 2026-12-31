#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// O(n) 预处理，O(1) 查询。下标从 0 开始，闭区间，不支持修改
// 哈希相同仍有碰撞可能，要求绝对准确时再逐字符核对
struct StringHash{
    static constexpr ll mod[2] = {1000000007,1000000009};
    static constexpr ll base[2] = {131071,13331};
    vector<ll> h[2],p[2];

    StringHash(const string& s){
        int n = s.size();
        for(int j=0;j<2;j++){
            h[j].resize(n+1);
            p[j].resize(n+1);
            p[j][0] = 1;
            for(int i=0;i<n;i++){
                int x = (unsigned char)s[i]+1;
                h[j][i+1] = (h[j][i]*base[j]+x)%mod[j];
                p[j][i+1] = p[j][i]*base[j]%mod[j];
            }
        }
    }

    // 返回 s[l..r] 的两个哈希值，要求 0<=l<=r<n，可跨对象比较等长子串
    array<ll,2> get(int l,int r) const{
        array<ll,2> ans;
        for(int j=0;j<2;j++){
            ll x = h[j][r+1]-h[j][l]*p[j][r-l+1]%mod[j];
            ans[j] = (x+mod[j])%mod[j];
        }
        return ans;
    }

    // 比较本串的两个非空子串
    bool same(int l1,int r1,int l2,int r2) const{
        return r1-l1==r2-l2 && get(l1,r1)==get(l2,r2);
    }
};

// 使用示例（放在 solve 里）
// StringHash h("abcabc"),t("bc");
// assert(h.same(0,2,3,5));
// assert(!h.same(0,1,1,2));
// assert(h.get(1,2)==t.get(0,1));
