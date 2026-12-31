#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#include <charconv>
// 无符号 64 位整数与二进制串互转，不带 0b 前缀，时间 O(位数)
string int_to_bit(unsigned long long x){
    string s;
    do{
        s += char('0'+(x&1));
        x >>= 1;
    }while(x);
    reverse(s.begin(),s.end());
    return s;
}

// 可有前导零，空串、非法字符或溢出返回 nullopt
optional<unsigned long long> bit_to_int(string_view s){
    if(s.empty()) return nullopt;
    unsigned long long x;
    auto [p,ec] = from_chars(s.data(),s.data()+s.size(),x,2);
    if(ec!=errc{} || p!=s.data()+s.size()) return nullopt;
    return x;
}

// 使用示例（放在 solve 里）
// assert(int_to_bit(0)=="0" && bit_to_int("00101")==5);
// assert(!bit_to_int("102"));
