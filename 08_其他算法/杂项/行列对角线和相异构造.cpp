#include <bits/stdc++.h>
using namespace std;
using ll = long long;
void solve(){
    int n,st = 1; cin>>n;
    vector<vector<int>> ans(n,vector<int>(n));
    for(int i=0;i<n;i++){
        for(int j=0;j<n-1;j++)ans[i][j] = st++;
    }
    for(int i=0;i<n;i++) ans[i][n-1] = st++;
    for(auto& a:ans) {
        for(auto& b:a) cout<<b<<' ';
        cout<<'\n';
    }
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    // freopen("ain","r",stdin);
    // freopen("ans","w",stdout);
    ll t = 1;
    // cin >> t;
    while (t--){
        solve();
    }
    return 0;
}
