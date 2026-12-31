#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 非空数组，下标从 0 开始，值和掩码均为非负 int
// 每位维护 1 的个数，异或时用区间长度减去原个数。单次 O(31 log n)
struct XorTree{
    static constexpr int WEI = 31;
    struct Node {
        int tag = 0;
        array<int, WEI> cnt{};
        Node() = default;
        Node(int a) {
            for (int i = 0; i < WEI; i++) {
                cnt[i] = (a >> i) & 1;
            }
        }
        void AddTag(int x, int l, int r) {
            int len = r - l + 1;
            for (int i = 0; i < WEI; i++) {
                if (x & (1 << i)) {
                    cnt[i] = len - cnt[i];
                }
            }
            tag ^= x;
        }
        ll Sum() {
            ll res = 0;
            for (int i = 0; i < WEI; i++) {
                res += (ll)cnt[i] << i;
            }
            return res;
        }
        void Update(const Node& a, const Node& b) {
            for (int i = 0; i < WEI; i++) {
                cnt[i] = a.cnt[i] + b.cnt[i];
            }
        }
    };

    int n;

    vector<int> a;
    vector<Node> xds;

    void Pushdown(int p, int l, int r) {
        if (xds[p].tag) {
            int mid = (l + r) >> 1;
            xds[p << 1].AddTag(xds[p].tag, l, mid);
            xds[p << 1 | 1].AddTag(xds[p].tag, mid + 1, r);
            xds[p].tag = 0;
        }
    }

    void Update(int p) {
        xds[p].Update(xds[p << 1], xds[p << 1 | 1]);
    }

    void Build(int p, int l, int r) {
        if (l == r) {
            xds[p] = a[l];
            return;
        }
        int mid = (l + r) >> 1;
        Build(p << 1, l, mid);
        Build(p << 1 | 1, mid + 1, r);
        Update(p);
    }

    void Xor(int l, int r, int k, int p, int lp, int rp) {
        if (r < lp || rp < l) {
            return;
        }
        if (l <= lp && rp <= r) {
            xds[p].AddTag(k, lp, rp);
            return;
        }
        Pushdown(p, lp, rp);
        int mid = (lp + rp) >> 1;
        Xor(l, r, k, p << 1, lp, mid);
        Xor(l, r, k, p << 1 | 1, mid + 1, rp);
        Update(p);
    }

    ll Sum(int l, int r, int p, int lp, int rp) {
        if (r < lp || rp < l) {
            return 0;
        }
        if (l <= lp && rp <= r) {
            return xds[p].Sum();
        }
        Pushdown(p, lp, rp);
        int mid = (lp + rp) >> 1;
        return Sum(l, r, p << 1, lp, mid) + Sum(l, r, p << 1 | 1, mid + 1, rp);
    }
    XorTree(vector<int> v):n(v.size()),a(std::move(v)),xds(4*n+1){
        Build(1,0,n-1);
    }
    void update(int l,int r,int x){Xor(l,r,x,1,0,n-1);}
    ll query(int l,int r){return Sum(l,r,1,0,n-1);}
};

// 使用示例（放在 solve 里）
// XorTree t({0,1,2});
// t.update(0,1,1<<25);
// assert(t.query(0,2)==(1LL<<26)+3);
