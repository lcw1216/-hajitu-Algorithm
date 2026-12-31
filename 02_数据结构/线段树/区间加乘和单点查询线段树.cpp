#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 非空数组，0 起闭区间加、乘，单点查询，均为 O(log n)
// 标记表示 x -> mul*x+add，父节点的新变换接在儿子的旧变换之后
struct AffineTree{
    static constexpr ll MOD = 998244353;
    int n;
    vector<ll> a;
    struct Node {
        int mul = 1;
        int add = 0;
        void Mul(ll x) {
            mul = (ll)mul * x % MOD;
            add = (ll)add * x % MOD;
        }
        void Add(ll x) {
            add = (add + x) % MOD;
        }
        ll Op(ll x) {
            return (x * mul + add) % MOD;
        }
        void AddTag(const Node& other) {
            mul = (ll)mul * other.mul % MOD;
            add = ((ll)add * other.mul + other.add) % MOD;
        }
    };

    vector<Node> xds;

    void Pushdown(int p) {
        xds[p << 1].AddTag(xds[p]);
        xds[p << 1 | 1].AddTag(xds[p]);
        xds[p] = {};
    }

    void Add(int l, int r, ll v, int p, int lp, int rp) {
        if (r < lp || rp < l) {return;}
        if (l <= lp && rp <= r) {
            xds[p].Add(v);
            return;
        }
        int mid = (lp + rp) >> 1;
        Pushdown(p);
        Add(l, r, v, p << 1, lp, mid);
        Add(l, r, v, p << 1 | 1, mid + 1, rp);
    }

    void Mul(int l, int r, ll v, int p, int lp, int rp) {
        if (r < lp || rp < l) {return;}
        if (l <= lp && rp <= r) {
            xds[p].Mul(v);
            return;
        }
        int mid = (lp + rp) >> 1;
        Pushdown(p);
        Mul(l, r, v, p << 1, lp, mid);
        Mul(l, r, v, p << 1 | 1, mid + 1, rp);
    }

    ll Val(ll x, int p, int l, int r) {
        if (l == r) {
            return xds[p].Op(a[x]);
        }
        int mid = (l + r) >> 1;
        Pushdown(p);
        if (x <= mid) {
            return Val(x, p << 1, l, mid);
        }
        return Val(x, p << 1 | 1, mid + 1, r);
    }
    static ll norm(ll x){return (x%MOD+MOD)%MOD;}
    AffineTree(vector<ll> v):n(v.size()),a(std::move(v)),xds(4*n+1){
        for(ll& x:a) x = norm(x);
    }
    void add(int l,int r,ll x){Add(l,r,norm(x),1,0,n-1);}
    void mul(int l,int r,ll x){Mul(l,r,norm(x),1,0,n-1);}
    ll query(int i){return Val(i,1,0,n-1);}
};

// 使用示例（放在 solve 里）
// AffineTree t({1,2,3});
// t.add(0,1,2);
// t.mul(1,2,3);
// assert(t.query(1)==12 && t.query(2)==9);
