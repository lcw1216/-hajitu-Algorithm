#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#include <charconv>
// 无符号整数转 2..36 进制，默认二进制，非法进制返回空串，时间 O(位数)
string to_b(unsigned long long x,int base=2){
    if(base<2 || base>36) return "";
    char buf[65];
    auto res = to_chars(buf,buf+65,x,base);
    return string(buf,res.ptr);
}

// 不带前缀，大小写均可。非法输入或超出无符号 64 位范围返回 nullopt
optional<unsigned long long> to_v(string_view s,int base=2){
    if(s.empty() || base<2 || base>36) return nullopt;
    unsigned long long x;
    auto [p,ec] = from_chars(s.data(),s.data()+s.size(),x,base);
    if(ec!=errc{} || p!=s.data()+s.size()) return nullopt;
    return x;
}

// 使用示例（放在 solve 里）
// assert(to_b(0)=="0" && to_b(255,16)=="ff");
// assert(to_v("FF",16)==255 && !to_v("2",2));
