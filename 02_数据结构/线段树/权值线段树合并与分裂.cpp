#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 下标 1..n，每棵树用 int 根编号表示，0 表示空树。维护非负频数，和不超过 ll
// 单点加、区间和、区间分裂 O(log n)，合并耗时与两树重叠节点数成正比
struct SplitTree{
    struct Node{int l=0,r=0; ll sum=0;};
    vector<Node> t = {{}};
    int n;
    SplitTree(int n):n(n){}
    int make(){
        t.emplace_back();
        return (int)t.size()-1;
    }
    void pull(int u){t[u].sum = t[t[u].l].sum+t[t[u].r].sum;}
    int change(int u,int l,int r,int x,ll v){
        if(!u) u = make();
        t[u].sum += v;
        if(l==r) return u;
        int m = l+(r-l)/2;
        if(x<=m) t[u].l = change(t[u].l,l,m,x,v);
        else t[u].r = change(t[u].r,m+1,r,x,v);
        return u;
    }
    void add(int& root,int x,ll v){root = change(root,1,n,x,v);}
    ll sum(int u,int l,int r,int a,int b) const{
        if(!u || r<a || l>b) return 0;
        if(a<=l && r<=b) return t[u].sum;
        int m = l+(r-l)/2;
        return sum(t[u].l,l,m,a,b)+sum(t[u].r,m+1,r,a,b);
    }
    ll query(int root,int l,int r) const{return sum(root,1,n,l,r);}
    int join(int u,int v){
        if(!u || !v) return u+v;
        t[u].sum += t[v].sum;
        t[u].l = join(t[u].l,t[v].l);
        t[u].r = join(t[u].r,t[v].r);
        return u;
    }
    // 把 b 并入 a，b 清空。根独占节点，不能复制根编号当作新树
    void merge(int& a,int& b){
        assert(&a!=&b);
        a = join(a,b);
        b = 0;
    }
    // 返回 {原树剩余部分,被移出的部分}，递归中不保存 vector 元素引用
    pair<int,int> cut(int u,int l,int r,int a,int b){
        if(!u || r<a || l>b) return {u,0};
        if(a<=l && r<=b) return {0,u};
        int m = l+(r-l)/2;
        auto [x,y] = cut(t[u].l,l,m,a,b);
        auto [p,q] = cut(t[u].r,m+1,r,a,b);
        int v = make();
        t[u].l = x; t[u].r = p;
        t[v].l = y; t[v].r = q;
        pull(u); pull(v);
        return {u,v};
    }
    int split(int& root,int l,int r){
        auto [a,b] = cut(root,1,n,l,r);
        root = a;
        return b;
    }
};

// 使用示例（放在 solve 里）
// SplitTree t(10);
// int a = 0;
// t.add(a,3,5);
// t.add(a,8,2);
// int b = t.split(a,2,4);
// assert(t.query(a,1,10)==2 && t.query(b,3,3)==5);
// t.merge(a,b);
// assert(b==0 && t.query(a,1,10)==7);
