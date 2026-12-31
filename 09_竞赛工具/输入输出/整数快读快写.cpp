#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 使用 getchar 和 putchar，按十进制读写有符号整数，时间与字符数成正比
// 关闭同步后不要与 cin/cout 混用。输入保证在目标类型范围内，数字用空白分隔
template<class T>
bool read_int(T& x){
    static_assert(is_integral_v<T> && is_signed_v<T>);
    int c = getchar();
    while(c!=EOF && isspace(c)) c = getchar();
    bool neg = c=='-';
    if(neg || c=='+') c = getchar();
    if(c<'0' || c>'9') return false; // 文件结束或不是整数
    x = 0;
    while(c>='0' && c<='9'){
        int d = c-'0';
        x = x*10+(neg ? -d : d); // 负数直接累加，兼容 LLONG_MIN
        c = getchar();
    }
    return true;
}

// 默认换行，传空格可在同一行输出多个数，传 0 不输出分隔符
void write_int(ll x,char end_char='\n'){
    char s[20];
    int n = 0;
    if(x<0) putchar('-');
    do{
        s[n++] = '0'+abs(int(x%10));
        x /= 10;
    }while(x);
    while(n) putchar(s[--n]);
    if(end_char) putchar(end_char);
}

// 使用示例（放在 solve 里）
// // 输入 3 和三个整数，逐个原样输出
// int n;
// if(!read_int(n)) return;
// for(int i=0;i<n;i++){
//     ll x;
//     if(!read_int(x)) return;
//     write_int(x,i+1==n ? '\n' : ' ');
// }
