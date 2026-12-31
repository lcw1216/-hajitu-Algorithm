#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 固定整数坐标范围 [L,R]，跨度须能用 ll 表示，区间和也需在 ll 内
// 单点增加、闭区间求和 O(log(跨度+2))，只在修改时开点
struct SparseTree{
    struct Node{int left=0,right=0; ll sum=0;};
    vector<Node> t = {{}};
    ll L,R;
    int root = 0;
    SparseTree(ll l,ll r):L(l),R(r){}
    int update(int u,ll l,ll r,ll x,ll v){
        if(!u){
            u = t.size();
            t.emplace_back();
        }
        t[u].sum += v;
        if(l==r) return u;
        ll mid = l+(r-l)/2;
        if(x<=mid) t[u].left = update(t[u].left,l,mid,x,v);
        else t[u].right = update(t[u].right,mid+1,r,x,v);
        return u;
    }
    ll get(int u,ll l,ll r,ll x,ll y){
        if(!u || r<x || y<l) return 0;
        if(x<=l && r<=y) return t[u].sum;
        ll mid = l+(r-l)/2;
        return get(t[u].left,l,mid,x,y)+get(t[u].right,mid+1,r,x,y);
    }
    void add(ll x,ll v){root = update(root,L,R,x,v);}
    ll query(ll l,ll r){return get(root,L,R,l,r);}
};

// 使用示例（放在 solve 里）
// SparseTree t(-1000000000,1000000000);
// t.add(-7,5);
// t.add(100,3);
// assert(t.query(-8,0)==5);
