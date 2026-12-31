#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 小写 a..z，一次建好后查询。建表时间和空间 O(26n)，匹配 O(模式串长)
struct SAM{
    struct Node{
        int next[26] = {},link = -1,len = 0,cnt = 0;
    };
    vector<Node> t = {{}};
    int last = 0;
private:
    void extend(int c){
        int cur = t.size(),p = last;
        t.emplace_back();
        t[cur].len = t[last].len+1;
        t[cur].cnt = 1;
        while(p!=-1 && !t[p].next[c]){
            t[p].next[c] = cur;
            p = t[p].link;
        }
        if(p==-1) t[cur].link = 0;
        else{
            int q = t[p].next[c];
            if(t[p].len+1==t[q].len) t[cur].link = q;
            else{
                int clone = t.size();
                t.push_back(t[q]);
                t[clone].len = t[p].len+1;
                t[clone].cnt = 0; // 克隆状态不对应新增的结束位置
                while(p!=-1 && t[p].next[c]==q){
                    t[p].next[c] = clone;
                    p = t[p].link;
                }
                t[q].link = t[cur].link = clone;
            }
        }
        last = cur;
    }
public:
    SAM(const string& s){
        for(char c:s) extend(c-'a');
        // 按长度降序沿后缀链接累加结束位置数
        vector<int> cnt(s.size()+1),ord(t.size());
        for(auto& u:t) cnt[u.len]++;
        for(int i=1;i<(int)cnt.size();i++) cnt[i] += cnt[i-1];
        for(int i=0;i<(int)t.size();i++) ord[--cnt[t[i].len]] = i;
        for(int i=(int)ord.size()-1;i>=1;i--){
            int u = ord[i];
            t[t[u].link].cnt += t[u].cnt;
        }
    }
    // 模式串出现次数，允许重叠，空模式匹配 n+1 个间隙
    int count(const string& p) const{
        int u = 0;
        for(char c:p){
            u = t[u].next[c-'a'];
            if(!u) return 0;
        }
        return t[u].cnt+p.empty();
    }
    // 不同非空子串个数，O(n)
    ll distinct() const{
        ll ans = 0;
        for(int i=1;i<(int)t.size();i++) ans += t[i].len-t[t[i].link].len;
        return ans;
    }
};

// 使用示例（放在 solve 里）
// SAM t("ababa");
// assert(t.distinct()==9 && t.count("aba")==2);
// assert(t.count("abc")==0);
