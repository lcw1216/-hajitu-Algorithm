#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// fa[1..n] 存父亲编号，根用 0 或 -1。返回孩子在前的顺序，含环则返回空，O(n)
vector<int> tpsort(const vector<int>& fa){
    int n = fa.size()-1;
    vector<int> cnt(n+1),ans;
    for(int i=1;i<=n;i++) if(fa[i]>0) cnt[fa[i]]++;
    for(int i=1;i<=n;i++) if(!cnt[i]) ans.push_back(i);
    for(int i=0;i<(int)ans.size();i++){
        int p = fa[ans[i]];
        if(p>0 && --cnt[p]==0) ans.push_back(p);
    }
    if((int)ans.size()!=n) return {};
    return ans;
}

// 使用示例（放在 solve 里）
// auto order = tpsort({0,-1,1,1});
// assert(order.back()==1);
