#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 比较两手各五张牌。点数 23456789TJQKA，花色 CDHS，输入合法且手内无重复牌
// 返回 {牌型等级,同牌型比较键}，等级 1..9 从高牌到同花顺，A2345 为最小顺子
using Card = pair<int,int>;
Card to_p(const string& s){
    static const string rank = "23456789TJQKA",suit = "CDHS";
    if(s.size()!=2 || rank.find(s[0])==string::npos || suit.find(s[1])==string::npos)
        throw invalid_argument("card");
    return {(int)rank.find(s[0])+2,(int)suit.find(s[1])};
}

pair<int,ll> to_pos(vector<Card> a){
    assert(a.size()==5);
    sort(a.begin(),a.end());
    bool flush = true,straight = true;
    map<int,int> cnt;
    for(int i=0;i<5;i++){
        if(a[i].second!=a[0].second) flush = false;
        if(a[i].first!=a[0].first+i) straight = false;
        cnt[a[i].first]++;
    }
    bool wheel = cnt.size()==5 && a[3].first==5 && a[4].first==14;
    if(straight || wheel) return {flush ? 9 : 5,wheel ? 5 : a[4].first};
    vector<pair<int,int>> groups;
    for(auto [x,c]:cnt) groups.push_back({c,x});
    sort(groups.rbegin(),groups.rend());
    ll key = 0;
    for(auto group:groups) key = key*100+group.second;
    int x = groups[0].first,y = groups[1].first;
    if(x==4) return {8,key};
    if(x==3 && y==2) return {7,key};
    if(flush) return {6,key};
    if(x==3) return {4,key};
    if(y==2) return {3,key};
    return {x==2 ? 2 : 1,key};
}

// 第一手胜返回 1，平局 0，负 -1。固定五张，O(1)
int cmp_hand(const vector<string>& x,const vector<string>& y){
    vector<Card> a,b;
    for(auto& s:x) a.push_back(to_p(s));
    for(auto& s:y) b.push_back(to_p(s));
    auto u = to_pos(a),v = to_pos(b);
    return (u>v)-(u<v);
}

// 使用示例（放在 solve 里）
// vector<string> a = {"AS","2H","3C","4D","5S"};
// vector<string> b = {"2S","3H","4C","5D","6S"};
// assert(cmp_hand(a,b)==-1);
