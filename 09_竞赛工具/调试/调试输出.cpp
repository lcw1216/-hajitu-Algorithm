#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 定义 LOCAL 时向 cerr 输出行号、表达式及值，提交时不定义即可关闭
// 支持可直接输出的类型、pair 和嵌套 vector，时间与输出长度成正比
template<class T>
void print_debug(const T& x){cerr<<x;}
template<class T> void print_debug(const vector<T>& a);
template<class A,class B>
void print_debug(const pair<A,B>& p){
    cerr<<"(";
    print_debug(p.first);
    cerr<<", ";
    print_debug(p.second);
    cerr<<")";
}
template<class T>
void print_debug(const vector<T>& a){
    cerr<<"[";
    for(int i=0;i<(int)a.size();i++){
        if(i) cerr<<", ";
        print_debug(a[i]);
    }
    cerr<<"]";
}

template<class... Args>
void debug_log(int line,const char* names,const Args&... args){
    cerr<<"L"<<line<<" "<<names<<" = ";
    int i = 0;
    ((cerr<<(i++ ? " | " : ""),print_debug(args)),...);
    cerr<<'\n';
}
#ifdef LOCAL
#define dbg(...) debug_log(__LINE__,#__VA_ARGS__,__VA_ARGS__)
#else
#define dbg(...) ((void)0)
#endif

// 使用示例（放在 solve 里）
// // 本地编译加 -DLOCAL 或在模板最前面写 #define LOCAL
// vector<int> a = {2,5,8};
// dbg(a,a[1]); // 关闭时不求值，避免在里面写 i++ 等有副作用的表达式
