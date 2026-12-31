#include <bits/stdc++.h>
using namespace std;
using ll = long long;
//保证连通下求MST，否则需要用used判断一下连通性
//必须1base,也就是点从1算起
struct edge{
    int w,to;
};
int n;
vector<vector<edge>> adj;
ll prim(){
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq;
    pq.push({0,1});
    vector<bool> used(n+1,false);
    ll total = 0;
    while(!pq.empty()){
        auto [w,d] = pq.top(); pq.pop();
        if(used[d])continue;
        used[d] = true; total += w;
        for(edge x:adj[d]){
            if(used[x.to])continue;
            pq.push({x.w,x.to});
        }
    }
    return total;
}
void solve(){
    int m;cin>>n>>m;
    adj.assign(n+1,{});
    for(int i=0;i<m;i++){
        int u,v,w;cin>>u>>v>>w;
        adj[u].push_back({w,v});
        adj[v].push_back({w,u});
    }
    ll ans = prim();
    cout<<ans<<endl;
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