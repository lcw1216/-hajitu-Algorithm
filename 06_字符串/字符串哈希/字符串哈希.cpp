#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 整串多项式哈希，时间 O(n)，空间 O(1)，按无符号字节编码
int get_hash(const string& s){
    ll h = 0;
    for(unsigned char c:s) h = (h*131071+c+1)%1000000007;
    return h;
}

// 哈希相同仍可能碰撞，最后核对原串。仅比较两串可直接用 ==
bool cmp(const string& s,const string& t){
    return s.size()==t.size() && get_hash(s)==get_hash(t) && s==t;
}

// 使用示例（放在 solve 里）
// assert(cmp("abc","abc") && !cmp("ab","ba"));
