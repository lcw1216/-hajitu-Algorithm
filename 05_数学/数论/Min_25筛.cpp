#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 示例：求 1..n 的欧拉函数和，也可取质数个数与质数和。建议 n<=10^10
// 只保存 n/i 的不同值，空间 O(sqrt(n))，时间约 O(n^(3/4)/log n)
// 所有和使用 __int128。换积性函数时需同步调整质数贡献及质数幂贡献
struct Min25{
    using I = __int128;
    ll n;
    int B;
    vector<int> primes;
    vector<ll> w,cnt;
    vector<I> sum,pre = {0};
    // x 必须是正的 floor(n/i)，按从大到小的顺序编号
    int id(ll x) const{return x<=B ? (int)w.size()-(int)x : (int)(n/x)-1;}
    Min25(ll n):n(n),B(sqrt((long double)n)){
        assert(n>=1 && n<=10000000000LL);
        while(1LL*(B+1)*(B+1)<=n) B++;
        while(1LL*B*B>n) B--;
        for(ll l=1;l<=n;){
            ll x = n/l;
            w.push_back(x);
            cnt.push_back(x-1);
            sum.push_back(I(x)*(x+1)/2-1);
            l = n/x+1;
        }
        // 从 2..x 中按最小质因子排除合数，分别维护个数和元素和
        for(int p=2;p<=B;p++){
            if(cnt[id(p)]==cnt[id(p-1)]) continue;
            int k = primes.size();
            for(int j=0;j<(int)w.size() && 1LL*p*p<=w[j];j++){
                int t = id(w[j]/p);
                cnt[j] -= cnt[t]-k;
                sum[j] -= I(p)*(sum[t]-pre[k]);
            }
            primes.push_back(p);
            pre.push_back(pre.back()+p);
        }
    }
    // 统计 2..x 中不含前 k 个质因子的数的 phi 之和
    I calc(ll x,int k) const{
        if(x<2 || (k && x<=primes[k-1])) return 0;
        int j = id(x);
        I ans = sum[j]-cnt[j]-(pre[k]-k); // 质数 p 贡献 p-1
        for(int i=k;i<(int)primes.size();i++){
            ll p = primes[i];
            if(p*p>x) break;
            for(ll pe=p;pe<=x/p;pe*=p){
                I phi = pe-pe/p;
                // p^e 乘一个最小质因子更大的数，另加纯质数幂 p^(e+1)
                ans += phi*calc(x/pe,i+1)+phi*p;
            }
        }
        return ans;
    }
    I phi_sum() const{return 1+calc(n,0);}
    ll prime_count() const{return cnt[0];}
    I prime_sum() const{return sum[0];}
};

// 使用示例（放在 solve 里）
// Min25 t(10);
// assert(t.prime_count()==4 && t.prime_sum()==17);
// assert(t.phi_sum()==32);
