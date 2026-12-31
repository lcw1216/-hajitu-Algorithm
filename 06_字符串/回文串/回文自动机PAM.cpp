#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 小写 a..z，节点 0 和 1 分别是长度 -1 和 0 的虚根
// 每个其他节点对应一种非空回文串。建表 O(26n)，空间 O(26n)
struct PAM{
    struct Node{
        int next[26] = {},len=0,fail=0,cnt=0,end=0;
    };
    vector<Node> t;
    string s;
    PAM(const string& str):t(2),s(str){
        t[0].len = -1;
        int last = 1;
        // 沿失配边找左侧也能补上 s[i] 的最长回文后缀
        auto find = [&](int u,int i){
            while(i-1-t[u].len<0 || s[i-1-t[u].len]!=s[i]) u = t[u].fail;
            return u;
        };
        for(int i=0;i<(int)s.size();i++){
            int c = s[i]-'a',u = find(last,i);
            if(!t[u].next[c]){
                int v = t.size();
                t.emplace_back();
                t[v].len = t[u].len+2;
                t[v].end = i;
                t[v].fail = t[v].len==1 ? 1 : t[find(t[u].fail,i)].next[c];
                t[u].next[c] = v;
            }
            last = t[u].next[c];
            t[last].cnt++;
        }
        for(int i=(int)t.size()-1;i>=2;i--) t[t[i].fail].cnt += t[i].cnt;
    }
    int distinct() const{return (int)t.size()-2;}
    // 节点 i>=2，返回首次出现的 0 起闭区间，出现次数为 t[i].cnt
    pair<int,int> range(int i) const{return {t[i].end-t[i].len+1,t[i].end};}
    ll total() const{
        ll ans = 0;
        for(int i=2;i<(int)t.size();i++) ans += t[i].cnt;
        return ans;
    }
};

// 使用示例（放在 solve 里）
// PAM p("aaa");
// assert(p.distinct()==3 && p.total()==6);
// auto [l,r] = p.range(3);
// assert(p.s.substr(l,r-l+1)=="aa" && p.t[3].cnt==2);
