#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 多模式串匹配，模式串非空，所有字符为小写 a..z
// 返回每个模式串在文本中出现的次数，允许重叠和重复模式
// 模式总长 L，文本长度 n，时间 O(26L+n)，空间 O(26L)
vector<int> ac_count(const vector<string>& patterns,const string& s){
    vector<array<int,26>> go(1);
    vector<int> ends;
    for(const auto& p:patterns){
        int u = 0;
        for(char ch:p){
            int c = ch-'a';
            if(!go[u][c]){
                go[u][c] = go.size();
                go.push_back({});
            }
            u = go[u][c];
        }
        ends.push_back(u);
    }
    vector<int> fail(go.size()),cnt(go.size()),ord;
    for(int v:go[0]) if(v) ord.push_back(v);
    for(int i=0;i<(int)ord.size();i++){
        int u = ord[i];
        for(int c=0;c<26;c++){
            int v = go[u][c];
            if(v){
                fail[v] = go[fail[u]][c];
                ord.push_back(v);
            }else go[u][c] = go[fail[u]][c];
        }
    }
    int u = 0;
    for(char ch:s){
        u = go[u][ch-'a'];
        cnt[u]++;
    }
    // 逆序把命中次数累加到所有匹配的后缀
    reverse(ord.begin(),ord.end());
    for(int v:ord) cnt[fail[v]] += cnt[v];
    vector<int> ans;
    for(int v:ends) ans.push_back(cnt[v]);
    return ans;
}

// 使用示例（放在 solve 里）
// auto cnt = ac_count({"a","aa","ba","a"},"baaa");
// assert(cnt==vector<int>({3,2,1,3}));
