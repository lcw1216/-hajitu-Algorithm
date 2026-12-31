#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 可重复有序集合，操作期望 O(log n)，空间与累计插入次数成正比
struct Treap{
    struct Node{ll val; unsigned pri; int l,r,sz;};
    vector<Node> t = {{}};
    mt19937 rng{random_device{}()};
    int root = 0;
    void pull(int u){t[u].sz = 1+t[t[u].l].sz+t[t[u].r].sz;}
    // 拆成 <x 和 >=x 两棵树，避免 x-1 溢出
    void split(int u,ll x,int& a,int& b){
        if(!u){a = b = 0; return;}
        if(t[u].val<x){
            a = u;
            split(t[u].r,x,t[u].r,b);
        }else{
            b = u;
            split(t[u].l,x,a,t[u].l);
        }
        pull(u);
    }
    int merge(int a,int b){
        if(!a || !b) return a+b;
        if(t[a].pri<t[b].pri){
            t[a].r = merge(t[a].r,b);
            pull(a);
            return a;
        }
        t[b].l = merge(a,t[b].l);
        pull(b);
        return b;
    }
    void insert(ll x){
        int a,b,u = t.size();
        t.push_back({x,(unsigned)rng(),0,0,1});
        split(root,x,a,b);
        root = merge(merge(a,u),b);
    }
    int remove_one(int u,ll x){
        if(!u) return 0;
        if(t[u].val==x) return merge(t[u].l,t[u].r);
        if(x<t[u].val) t[u].l = remove_one(t[u].l,x);
        else t[u].r = remove_one(t[u].r,x);
        pull(u);
        return u;
    }
    void erase(ll x){root = remove_one(root,x);} // 删除一个，不存在则忽略
    int rank(ll x){ // 严格小于 x 的个数加一
        int a,b;
        split(root,x,a,b);
        int ans = t[a].sz+1;
        root = merge(a,b);
        return ans;
    }
    ll kth(int k){ // 要求 1<=k<=当前元素个数
        int u = root;
        while(u){
            int pos = t[t[u].l].sz+1;
            if(pos==k) return t[u].val;
            if(k<pos) u = t[u].l;
            else k -= pos,u = t[u].r;
        }
        throw out_of_range("k");
    }
};

// 使用示例（放在 solve 里）
// Treap t;
// for(int x:{4,2,2}) t.insert(x);
// assert(t.rank(4)==3 && t.kth(2)==2);
// t.erase(2);
// assert(t.kth(2)==4);
