#include <bits/stdc++.h>
using namespace std;
using ll = long long;
//检查是否有两个长度为k的相同子数组
//哈希的用法很多，这只是一个例子
constexpr ll M = 1e9 + 7;
constexpr ll B = 911382323LL;
bool check(int k,vector<ll>& h,vector<ll>& p,vector<int>& nums){
    map<ll,int> mp;
    int n = nums.size();
    for(int l=0;l+k<=n;l++){
        int r = l+k;
        ll key = (h[r] - h[l]*p[k]%M + M)%M;
        mp[key]++;
    }
    for(auto [u,v]:mp)if(v==1)return true;
    return false;
}
bool smallestUniqueSubarray(vector<int>& nums,int k) {
    int n = nums.size();
    vector<ll> h(n+1),p(n+1);
    p[0] = 1;
    for(int i=0;i<n;i++){
        h[i+1] = (h[i] * B + nums[i])%M;
        p[i+1] = p[i] * B % M;
    }
    return (check(k,h,p,nums));
}
void solve(){
    int n,k;cin>>n>>k;
    vector<int> nums(n);
    for(int i=0;i<n;i++)cin>>nums[i];
    bool bl = smallestUniqueSubarray(nums,k);
    if(bl)cout<<"Yes"<<endl;
    else cout<<"No"<<endl;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int t = 1;
    //cin >> t;
    while (t--){
        solve();
    }
    return 0;
}