#include <bits/stdc++.h>
using namespace std;

// 对拍模板（整合自原「对拍」文件夹下的 4 个文件：数据生成器、暴力代码、预期的标准代码、检查代码）
// 用法：
//   1. 在 generate() 中编写数据生成逻辑（注意保证数据合法性）。
//   2. 在 brute() 中编写暴力/对拍基准逻辑（从参数读入，写到返回值）。
//   3. 在 stdSolve() 中编写你的正解逻辑（同样从参数读入，写到返回值）。
//   4. 直接编译运行本文件即可，无需分别编译多个 exe，也无需外部 fc 命令。
//   5. 一旦发现答案不一致，会自动把出错测试点写入当前目录的 1.in 并停止。

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

// 生成 [x, y] 内的随机整数（闭区间）
int getInt(int x, int y) {
    return uniform_int_distribution<int>(x, y)(rng);
}

// 1. 数据生成器（原 数据生成器.cpp，原先生成 1.in）
string generate() {
    ostringstream out;
    int n = getInt(5, 10);
    out << n << '\n';
    for (int i = 1; i <= n; i++) {
        out << getInt(1, 10) << (i == n ? '\n' : ' ');
    }
    return out.str();
}

// 2. 暴力代码（原 暴力代码.cpp，原先生成 1.ans）
//    当前保留原占位逻辑：原样输出每个数；请替换为真正的暴力解法
string brute(const string& input) {
    istringstream in(input);
    ostringstream out;
    int n;
    if (!(in >> n)) return "";
    int x;
    for (int i = 0; i < n && (in >> x); i++) {
        out << x << '\n';
    }
    return out.str();
}

// 3. 预期的标准代码（原 预期的标准代码.cpp，原先生成 1.out）
//    当前保留原占位逻辑：与暴力一致；请替换为待测试的正解
string stdSolve(const string& input) {
    istringstream in(input);
    ostringstream out;
    int n;
    if (!(in >> n)) return "";
    int x;
    for (int i = 0; i < n && (in >> x); i++) {
        out << x << '\n';
    }
    return out.str();
}

// 规范化输出：去掉每行行尾空白和末尾空行，避免因换行符/空格差异误判 WA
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

// 4. 检查代码（原 检查代码.cpp）
int main() {
    const int maxTests = 100; // 对拍轮数，可改成 while (true) 无限对拍直到 WA
    for (int t = 1; t <= maxTests; t++) {
        string input = generate();
        string expected = brute(input);
        string got = stdSolve(input);

        if (normalize(expected) != normalize(got)) {
            // 保存出错数据，方便复现和调试
            ofstream fout("1.in");
            fout << input;
            fout.close();

            cout << "WA! on test " << t << " (bad case saved to 1.in)\n";
            cout << "----- Input -----\n" << input;
            cout << "----- Expected (brute) -----\n" << expected;
            cout << "----- Got (std) -----\n" << got;
            return 0;
        }
        cout << "AC on test " << t << '\n';
    }
    cout << "All " << maxTests << " tests passed!\n";
    return 0;
}
