#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 插入整条直线 y=kx+b，查询整数 x 处的最小值。定义域 [L,R] 为 int
// 动态开点，单次 O(log(R-L+2))，空间 O(插入次数)，空树返回 nullopt
struct LiChao{
    using I = __int128;
    struct Line{
        ll k,b;
        I at(int x) const{return (I)k*x+b;}
    };
    struct Node{Line f; int left=-1,right=-1;};
    vector<Node> t;
    int L,R,root = -1;
    LiChao(int l,int r):L(l),R(r){}
    int insert(int u,int l,int r,Line f){
        if(u<0){
            t.push_back({f,-1,-1});
            return (int)t.size()-1;
        }
        int m = l+((ll)r-l)/2;
        // 中点较优的直线留在当前节点，另一条最多只在一侧更优
        if(f.at(m)<t[u].f.at(m)) swap(f,t[u].f);
        if(f.at(l)<t[u].f.at(l)) t[u].left = insert(t[u].left,l,m,f);
        else if(f.at(r)<t[u].f.at(r)) t[u].right = insert(t[u].right,m+1,r,f);
        return u;
    }
    void add(ll k,ll b){root = insert(root,L,R,{k,b});}
    optional<I> query(int x) const{
        assert(L<=x && x<=R);
        optional<I> ans;
        int l = L,r = R,u = root;
        while(u>=0){
            I y = t[u].f.at(x);
            if(!ans || y<*ans) ans = y;
            int m = l+((ll)r-l)/2;
            if(x<=m) u = t[u].left,r = m;
            else u = t[u].right,l = m+1;
        }
        return ans;
    }
};

// 使用示例（放在 solve 里）
// LiChao t(-10,10);
// t.add(2,1);
// t.add(-1,4);
// auto ans = t.query(3);
// assert(ans && *ans==1);
