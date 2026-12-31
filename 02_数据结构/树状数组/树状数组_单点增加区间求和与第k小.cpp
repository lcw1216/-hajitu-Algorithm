#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 下标 1..n，初始全零。单点增加、前缀和、闭区间和、第 k 小均为 O(log n)
struct FreqBIT{
    vector<ll> tree;
    FreqBIT(int n):tree(n+1){}
    void add(int i,ll v){
        assert(i>0);
        for(;i<(int)tree.size();i+=i&-i) tree[i] += v;
    }
    ll pre(int i) const{
        ll sum{};
        for(;i>0;i-=i&-i) sum += tree[i];
        return sum;
    }
    ll query(int l,int r) const{
        return l>r ? ll{} : pre(r)-pre(l-1);
    }
    // 要求每个位置的频数非负，返回前缀和首次达到 k 的下标，越界返回 -1
    int kth(ll k) const{
        int n = tree.size()-1,pos = 0,step = 1;
        if(k<=0 || k>pre(n)) return -1;
        while(step<=n/2) step *= 2;
        for(;step;step>>=1){
            int next = pos+step;
            if(next<=n && tree[next]<k){
                pos = next;
                k -= tree[pos];
            }
        }
        return pos+1;
    }
};

// 使用示例（放在 solve 里）
// FreqBIT t(5);
// t.add(2,2);
// t.add(5,1);
// assert(t.kth(2)==2 && t.kth(3)==5 && t.kth(4)==-1);
