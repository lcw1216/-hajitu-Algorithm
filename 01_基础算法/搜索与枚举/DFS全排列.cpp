#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 按字典序枚举不同排列，每个排列传给 work，避免保存全部结果
// 适合小 n，最坏 O(n*n!)，空数组有一种空排列
template<class F>
void permutations(vector<int> a,F work){
    sort(a.begin(),a.end());
    vector<int> cur,used(a.size());
    function<void()> dfs = [&](){
        if(cur.size()==a.size()){
            work(as_const(cur));
            return;
        }
        for(int i=0;i<(int)a.size();i++){
            if(used[i] || (i && a[i]==a[i-1] && !used[i-1])) continue;
            used[i] = 1;
            cur.push_back(a[i]);
            dfs();
            cur.pop_back();
            used[i] = 0;
        }
    };
    dfs();
}

// 使用示例（放在 solve 里）
// int cnt = 0;
// permutations({1,1,2},[&](const vector<int>& p){cnt += p[0]==1;});
// assert(cnt==2);
// // STL 写法先 sort，再用 do{处理当前排列}while(next_permutation(a.begin(),a.end()));
