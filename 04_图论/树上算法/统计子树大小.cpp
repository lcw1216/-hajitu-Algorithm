#include <bits/stdc++.h>
using namespace std;
using ll = long long;
void solve(){
    int n;cin>>n;
    vector<vector<int>> g(n+1);
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    if(n==2){cout<<2<<'\n';return ;}
    vector<int> fa(n+1,0),od;
    fa[1] = -1;
    od.push_back(1);
    for(int i=0;i<(int)od.size();i++){
        int u = od[i];
        for(int v:g[u]){
            if(v==fa[u])continue;
            fa[v] = u;
            od.push_back(v);
        }
    }
    vector<int> sz(n+1,1);
    for(int i=(int)od.size()-1;i>0;i--){
        int v = od[i];
        sz[fa[v]] += sz[v];
    }

    for(int i=2;i<=n;i++){
        cout<<i<<' '<<fa[i]<<endl;
        cout<<sz[i]<<' '<<n-sz[i]<<endl;
    }
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int t = 1;
    cin >> t;
    while (t--){
        solve();
    }
    return 0;
}