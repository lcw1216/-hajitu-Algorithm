#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 支持小写字母和数字。每次操作 O(串长)，节点动态开辟，删除后保留路径
struct Trie{
    struct Node{
        int next[36] = {},pass = 0,cnt = 0;
    };
    vector<Node> t = {{}};
    int id(char c) const{
        if(c>='a' && c<='z') return c-'a';
        if(c>='0' && c<='9') return c-'0'+26;
        throw invalid_argument("Trie: a-z, 0-9");
    }
    int find(const string& s) const{
        int u = 0;
        for(char c:s){
            u = t[u].next[id(c)];
            if(!u) return -1;
        }
        return u;
    }
    bool exists(const string& s) const{
        int u = find(s);
        return u>=0 && t[u].cnt>0;
    }
    // 返回这个串自上次删除以来的插入次数，重复插入只算一种
    int insert(const string& s){
        int u = 0;
        for(char c:s){
            int j = id(c);
            if(!t[u].next[j]){
                t[u].next[j] = t.size();
                t.emplace_back();
            }
            u = t[u].next[j];
        }
        if(++t[u].cnt==1){
            int v = 0;
            t[v].pass++;
            for(char c:s){
                v = t[v].next[id(c)];
                t[v].pass++;
            }
        }
        return t[u].cnt;
    }
    // 删除整个串及出现次数，不存在时返回 false
    bool erase(const string& s){
        if(!exists(s)) return false;
        int u = 0;
        t[u].pass--;
        for(char c:s){
            u = t[u].next[id(c)];
            t[u].pass--;
        }
        t[u].cnt = 0;
        return true;
    }
    int prefix_num(const string& s) const{
        int u = find(s);
        return u<0 ? 0 : t[u].pass;
    }
};

// 使用示例（放在 solve 里）
// Trie t;
// t.insert("a1");
// int times = t.insert("a1");
// t.insert("abc");
// assert(times==2 && t.prefix_num("a")==2);
// t.erase("a1");
// assert(!t.exists("a1") && t.prefix_num("a")==1);
