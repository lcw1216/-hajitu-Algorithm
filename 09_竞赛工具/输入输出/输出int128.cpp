#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 有符号 __int128 转十进制字符串，支持最小负数，时间 O(位数)
string to_string128(__int128 x){
    unsigned __int128 u = x;
    if(x<0) u = 0-u; // 在无符号类型中取绝对值，避免最小负数取反溢出
    string s;
    do{
        s += char('0'+u%10);
        u /= 10;
    }while(u);
    if(x<0) s += '-';
    reverse(s.begin(),s.end());
    return s;
}

// 默认不输出换行，可传入其他输出流
void print(__int128 x,ostream& out=cout){
    out<<to_string128(x);
}

// 使用示例（放在 solve 里）
// ostringstream out;
// print(-(__int128)10000000000LL*10000000000LL,out);
// assert(out.str()=="-100000000000000000000");
