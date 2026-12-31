#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 批量分解正整数，构造时传入所有输入的平方根上界，例如 10^12 用 10^6
// 线性筛 O(limit)，每次试除至多遍历所有筛出的质数
struct FactorTable{
    int limit;
    vector<int> primes;
    FactorTable(int limit):limit(limit){
        vector<bool> vis(limit+1);
        for(int i=2;i<=limit;i++){
            if(!vis[i]) primes.push_back(i);
            for(int p:primes){
                if(p>limit/i) break;
                vis[i*p] = true;
                if(i%p==0) break;
            }
        }
    }
    // 返回按质数递增的 {质数,指数}，1 返回空表
    vector<pair<ll,int>> ft(ll n) const{
        if(n<1 || n>=(limit+1LL)*(limit+1LL)) throw out_of_range("factor table");
        vector<pair<ll,int>> ans;
        for(int p:primes){
            if(1LL*p*p>n) break;
            if(n%p) continue;
            int cnt = 0;
            while(n%p==0){
                n /= p;
                cnt++;
            }
            ans.emplace_back(p,cnt);
        }
        if(n>1) ans.emplace_back(n,1);
        return ans;
    }
};

// 使用示例（放在 solve 里）
// FactorTable t(100);
// auto f = t.ft(72);
// assert((f==vector<pair<ll,int>>{{2,3},{3,2}}));
