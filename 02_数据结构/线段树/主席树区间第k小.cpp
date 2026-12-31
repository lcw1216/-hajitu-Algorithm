#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 静态数组，预处理时间、空间 O(n log n)，查询 O(log n)
struct Chairman{
    struct Node{int l=0,r=0,cnt=0;};
    vector<Node> t = {{}};
    vector<int> root = {0};
    vector<ll> b;
    // 从旧版本复制一条路径，其余节点共享
    int insert(int old,int l,int r,int x){
        int u = t.size();
        t.push_back(t[old]);
        t[u].cnt++;
        if(l==r) return u;
        int mid = (l+r)/2;
        if(x<=mid) t[u].l = insert(t[old].l,l,mid,x);
        else t[u].r = insert(t[old].r,mid+1,r,x);
        return u;
    }
    Chairman(const vector<ll>& a):b(a){
        sort(b.begin(),b.end());
        b.erase(unique(b.begin(),b.end()),b.end());
        for(ll x:a){
            int id = lower_bound(b.begin(),b.end(),x)-b.begin();
            root.push_back(insert(root.back(),0,b.size()-1,id));
        }
    }
    // 下标从 0 开始，求 [l,r] 第 k 小，1<=k<=r-l+1，重复值分别计数
    ll kth(int l,int r,int k){
        int u = root[l],v = root[r+1],L = 0,R = b.size()-1;
        while(L<R){
            int mid = (L+R)/2;
            int cnt = t[t[v].l].cnt-t[t[u].l].cnt;
            if(k<=cnt){
                u = t[u].l;
                v = t[v].l;
                R = mid;
            }else{
                k -= cnt;
                u = t[u].r;
                v = t[v].r;
                L = mid+1;
            }
        }
        return b[L];
    }
};

// 使用示例（放在 solve 里）
// Chairman t({4,2,5,2});
// assert(t.kth(1,3,2)==2);
