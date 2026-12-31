#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 维护动态森林，点权数组从 1 开始，w[0] 占位。每次操作均摊 O(log n)
// 支持连边、断边、改单点、查询路径点权异或和
struct LCT{
    struct Node{int ch[2]={},fa=0; ll val=0,sum=0; bool rev=false;};
    vector<Node> t;
    LCT(const vector<ll>& w):t(w.size()){
        for(int i=1;i<(int)w.size();i++) t[i].val = t[i].sum = w[i];
    }
    bool root(int x){
        int p = t[x].fa;
        return t[p].ch[0]!=x && t[p].ch[1]!=x;
    }
    void pull(int x){
        t[x].sum = t[x].val^t[t[x].ch[0]].sum^t[t[x].ch[1]].sum;
    }
    void flip(int x){
        if(!x) return;
        swap(t[x].ch[0],t[x].ch[1]);
        t[x].rev ^= 1;
    }
    void push(int x){
        if(!t[x].rev) return;
        for(int v:t[x].ch) flip(v);
        t[x].rev = false;
    }
    void rotate(int x){
        int y = t[x].fa,z = t[y].fa,d = t[y].ch[1]==x,b = t[x].ch[d^1];
        if(!root(y)) t[z].ch[t[z].ch[1]==y] = x;
        t[x].fa = z;
        t[y].ch[d] = b;
        if(b) t[b].fa = y;
        t[x].ch[d^1] = y;
        t[y].fa = x;
        pull(y); pull(x);
    }
    void splay(int x){
        vector<int> st = {x};
        for(int u=x;!root(u);u=t[u].fa) st.push_back(t[u].fa);
        while(!st.empty()){
            push(st.back());
            st.pop_back();
        }
        while(!root(x)){
            int y = t[x].fa,z = t[y].fa;
            if(!root(y)) rotate((t[y].ch[1]==x)==(t[z].ch[1]==y) ? y : x);
            rotate(x);
        }
    }
    // 把从树根到 x 的路径放进同一棵辅助树
    void access(int x){
        for(int u=x,v=0;u;v=u,u=t[u].fa){
            splay(u);
            t[u].ch[1] = v;
            pull(u);
        }
        splay(x);
    }
    void make_root(int x){access(x); flip(x);}
    int find(int x){
        access(x);
        push(x);
        while(t[x].ch[0]){
            x = t[x].ch[0];
            push(x);
        }
        splay(x);
        return x;
    }
    bool link(int x,int y){
        make_root(x);
        if(find(y)==x) return false; // 加边会成环
        t[x].fa = y;
        return true;
    }
    bool cut(int x,int y){
        make_root(x);
        access(y);
        if(t[y].ch[0]!=x || t[x].ch[1]) return false; // 没有这条直接边
        t[y].ch[0] = t[x].fa = 0;
        pull(y);
        return true;
    }
    void update(int x,ll v){
        access(x);
        t[x].val = v;
        pull(x);
    }
    optional<ll> query(int x,int y){
        make_root(x);
        if(find(y)!=x) return nullopt;
        access(y);
        return t[y].sum;
    }
};

// 使用示例（放在 solve 里）
// LCT t({0,1,2,4});
// t.link(1,2);
// t.link(2,3);
// assert(t.query(1,3)==7);
// t.update(2,5);
// assert(t.query(1,3)==0);
// t.cut(1,2);
// assert(!t.query(1,3));
