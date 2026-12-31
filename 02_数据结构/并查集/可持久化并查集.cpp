#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 点编号 1..n，版本 0 为初始状态。用持久化数组存父亲，根存负的集合大小
// 按大小合并，不压缩路径。查询和合并 O(log² n)，每次成功合并新增 O(log n) 节点
struct PersistentDSU{
    struct Node{int l=0,r=0,val=-1;};
    vector<Node> t = {{}};
    vector<int> root = {0};
    int n;
    PersistentDSU(int n):n(n){}
    int set_val(int old,int l,int r,int x,int v){
        int u = t.size();
        t.push_back(t[old]);
        if(l==r) t[u].val = v;
        else{
            int m = (l+r)/2;
            if(x<=m) t[u].l = set_val(t[old].l,l,m,x,v);
            else t[u].r = set_val(t[old].r,m+1,r,x,v);
        }
        return u;
    }
    int get(int ver,int x) const{
        int u = root[ver],l = 1,r = n;
        while(l<r){
            int m = (l+r)/2;
            if(x<=m) u = t[u].l,r = m;
            else u = t[u].r,l = m+1;
        }
        return t[u].val;
    }
    int find(int ver,int x) const{
        while(true){
            int p = get(ver,x);
            if(p<0) return x;
            x = p;
        }
    }
    bool same(int ver,int x,int y) const{return find(ver,x)==find(ver,y);}
    // 从任意旧版本派生新版本，已经连通也会产生新版本号
    int join(int ver,int x,int y){
        x = find(ver,x);
        y = find(ver,y);
        int u = root[ver];
        if(x!=y){
            if(get(ver,x)>get(ver,y)) swap(x,y);
            u = set_val(u,1,n,x,get(ver,x)+get(ver,y));
            u = set_val(u,1,n,y,x);
        }
        root.push_back(u);
        return (int)root.size()-1;
    }
};

// 使用示例（放在 solve 里）
// PersistentDSU d(3);
// int a = d.join(0,1,2);
// int b = d.join(0,2,3);
// assert(d.same(a,1,2) && !d.same(b,1,2));
