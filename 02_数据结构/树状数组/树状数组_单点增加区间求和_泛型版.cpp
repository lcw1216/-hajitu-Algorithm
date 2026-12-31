#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 下标 1..n，初值为零。add 单点增加，pre 前缀和，query 闭区间和，O(log n)
template<class T>
struct BIT{
    vector<T> tree;
    BIT(int n):tree(n+1){}
    void add(int i,T v){
        assert(i>0);
        for(;i<(int)tree.size();i+=i&-i) tree[i] += v;
    }
    T pre(int i) const{
        T sum{};
        for(;i>0;i-=i&-i) sum += tree[i];
        return sum;
    }
    T query(int l,int r) const{
        return l>r ? T{} : pre(r)-pre(l-1);
    }
    void update(int i,T v){add(i,v);}
};

// 使用示例（放在 solve 里）
// BIT<ll> t(5);
// t.add(2,10);
// assert(t.pre(2)==10 && t.query(2,4)==10);
