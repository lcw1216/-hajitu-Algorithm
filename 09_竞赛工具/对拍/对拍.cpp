#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 对拍示例：求数组逆序对。换题时替换 generate、brute、stdSolve 三个函数
// 固定种子方便复现，直接运行本文件或在自己的 solve 内调用 stress
string generate(mt19937& rng){
    ostringstream out;
    int n = uniform_int_distribution<int>(1,15)(rng);
    out<<n<<'\n';
    for(int i=0;i<n;i++) out<<uniform_int_distribution<int>(-8,8)(rng)<<" ";
    return out.str()+"\n";
}

string brute(const string& input){
    istringstream in(input);
    int n;
    in>>n;
    vector<int> a(n);
    ll ans = 0;
    for(int i=0;i<n;i++){
        in>>a[i];
        for(int j=0;j<i;j++) ans += a[j]>a[i];
    }
    return to_string(ans);
}

// 用树状数组统计之前大于当前值的个数，O(n log n)
string stdSolve(const string& input){
    istringstream in(input);
    int n;
    in>>n;
    vector<int> a(n),tree(n+1);
    for(int& x:a) in>>x;
    auto b = a;
    sort(b.begin(),b.end());
    ll ans = 0;
    for(int i=0;i<n;i++){
        int p = lower_bound(b.begin(),b.end(),a[i])-b.begin()+1;
        ans += i;
        for(int j=p;j;j-=j&-j) ans -= tree[j];
        for(int j=p;j<=n;j+=j&-j) tree[j]++;
    }
    return to_string(ans);
}

// 忽略行末空格及末尾空行
string normalize(const string& s) {
    vector<string> lines;
    istringstream iss(s);
    string line;
    while (getline(iss, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        while (!line.empty() && (line.back() == ' ' || line.back() == '\t')) line.pop_back();
        lines.push_back(line);
    }
    while (!lines.empty() && lines.back().empty()) lines.pop_back();

    ostringstream out;
    for (const auto& l : lines) out << l << '\n';
    return out.str();
}

// file 非空时将首次出错的输入写入该路径，会覆盖同名文件
bool stress(int rounds=100,unsigned seed=42,const string& file=""){
    mt19937 rng(seed);
    for(int i=1;i<=rounds;i++){
        string input = generate(rng);
        auto expected = brute(input),got = stdSolve(input);
        if(normalize(expected)==normalize(got)) continue;
        cerr<<"WA seed="<<seed<<" test="<<i<<"\n"<<input;
        cerr<<"expected: "<<expected<<"\ngot: "<<got<<"\n";
        if(!file.empty() && !(ofstream(file)<<input)) cerr<<"保存失败\n";
        return false;
    }
    return true;
}

#ifndef STRESS_NO_MAIN
int main(){
    if(!stress(100,42,"1.in")) return 1;
    cout<<"All tests passed!\n";
    return 0;
}
#endif

// 使用示例（放在 solve 里）
// // 复制到已有程序时在文件顶部定义 STRESS_NO_MAIN，避免重复 main
// bool ok = stress(1000,42);
// assert(ok);
