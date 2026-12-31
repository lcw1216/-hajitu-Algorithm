#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 输入均为非空非负十进制整数串，允许前导零。减法可返回负数，除法向下取整
// 加减 O(n+m)，乘除 O(n*m)，除零返回 "ERROR"
string trim_zero(const string& s){
    size_t i = s.find_first_not_of('0');
    return i==string::npos ? "0" : s.substr(i);
}

bool lt(string x,string y){
    x = trim_zero(x);
    y = trim_zero(y);
    if(x.size()!=y.size())return x.size()<y.size();
    return x<y;
}

string str_sum(string s1,string s2){
    s1 = trim_zero(s1);
    s2 = trim_zero(s2);
    int i = s1.length()-1;
    int j = s2.length()-1;
    int carry = 0;
    string ans;
    while(i>=0||j>=0||carry>0){
        int sum = carry;
        if(i>=0)sum+=(s1[i--]-'0');
        if(j>=0)sum+=(s2[j--]-'0');
        ans.push_back((sum%10)+'0');
        carry = sum/10;
    }
    reverse(ans.begin(),ans.end());
    return ans;
}

string str_sub(string a, string b) {
    a = trim_zero(a);
    b = trim_zero(b);
    bool neg = false;
    if (lt(a, b)) { swap(a, b); neg = true; }
    int i = a.size() - 1, j = b.size() - 1;
    int borrow = 0;
    string ans = "";
    while (i >= 0 || j >= 0) {
        int diff = -borrow;
        if (i >= 0) diff += (a[i--] - '0');
        if (j >= 0) diff -= (b[j--] - '0');
        if (diff < 0) { diff += 10; borrow = 1; } else { borrow = 0; }
        ans.push_back(diff + '0');
    }
    while (ans.size() > 1 && ans.back() == '0') ans.pop_back();
    if (neg) ans.push_back('-');
    reverse(ans.begin(), ans.end());
    return ans;
}

string str_mul(string a, string b) {
    if (a == "0" || b == "0") return "0";
    int n = a.size(), m = b.size();
    vector<int> res(n + m, 0);
    for (int i = n - 1; i >= 0; --i) {
        for (int j = m - 1; j >= 0; --j) {
            int mul = (a[i] - '0') * (b[j] - '0');
            int sum = mul + res[i + j + 1];
            res[i + j + 1] = sum % 10;
            res[i + j] += sum / 10;
        }
    }
    string ans = "";
    for (int num : res) {
        if (!(ans.empty() && num == 0)) ans.push_back(num + '0');
    }
    return ans.empty() ? "0" : ans;
}

// 长除法中乘一个十进制数字 b（0..9）
string str_mul_single(string a, int b) {
    a = trim_zero(a);
    if (a == "0" || b == 0) return "0";
    int carry = 0;
    string ans = "";
    for (int i = a.size() - 1; i >= 0; --i) {
        int prod = (a[i] - '0') * b + carry;
        ans.push_back((prod % 10) + '0');
        carry = prod / 10;
    }
    while (carry) { ans.push_back((carry % 10) + '0'); carry /= 10; }
    reverse(ans.begin(), ans.end());
    return ans;
}

string str_div(string a, string b) {
    a = trim_zero(a);
    b = trim_zero(b);
    if (b == "0") return "ERROR";
    if (lt(a, b)) return "0";
    string rem = "";
    string ans = "";
    for (char c : a) {
        rem.push_back(c);
        size_t pos = rem.find_first_not_of('0');
        if (pos != string::npos) rem = rem.substr(pos); else rem = "0";
        int q = 0;
        while (q < 9) {
            string tmp = str_mul_single(b, q + 1);
            if (!lt(rem, tmp)) q++; else break;
        }
        ans.push_back(q + '0');
        string sub_val = str_mul_single(b, q);
        rem = str_sub(rem, sub_val);
    }
    size_t pos = ans.find_first_not_of('0');
    if (pos != string::npos) ans = ans.substr(pos); else ans = "0";
    return ans;
}

// 使用示例（放在 solve 里）
// assert(str_sum("009","1")=="10");
// assert(str_sub("001","2")=="-1");
// assert(str_mul("123","45")=="5535");
// assert(str_div("123","004")=="30" && str_div("1","00")=="ERROR");
