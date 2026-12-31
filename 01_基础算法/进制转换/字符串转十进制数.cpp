#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#include <charconv>
// 严格解析带可选正负号的十进制整数，允许前导零，时间 O(长度)
// 空串、空白、非法字符或超出 ll 范围时返回 nullopt
optional<ll> strto_num(string_view s){
    if(s.empty()) return nullopt;
    if(s[0]=='+'){
        s.remove_prefix(1);
        if(s.empty() || s[0]=='-') return nullopt;
    }
    ll x;
    auto [p,ec] = from_chars(s.data(),s.data()+s.size(),x);
    if(ec!=errc{} || p!=s.data()+s.size()) return nullopt;
    return x;
}

// 使用示例（放在 solve 里）
// auto x = strto_num("-00012");
// assert(x && *x==-12);
// assert(!strto_num("12x"));
