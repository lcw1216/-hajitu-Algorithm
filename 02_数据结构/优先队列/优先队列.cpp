#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 堆顶 O(1)，插入和弹出 O(log n)，访问堆顶前先判空
using MaxHeap = priority_queue<ll>;
using MinHeap = priority_queue<ll,vector<ll>,greater<ll>>;

struct Node{int x,y;};
struct Cmp{
    // 优先取 y 大的，y 相同取 x 小的
    bool operator()(const Node& a,const Node& b) const{
        return a.y==b.y ? a.x>b.x : a.y<b.y;
    }
};
using NodeHeap = priority_queue<Node,vector<Node>,Cmp>;

// 使用示例（放在 solve 里）
// MaxHeap mx;
// MinHeap mn;
// for(int x:{3,1,2}){mx.push(x); mn.push(x);}
// assert(mx.top()==3 && mn.top()==1);
// NodeHeap q;
// q.push({2,9});
// q.push({1,9});
// assert(q.top().x==1);
// q.pop();
