#include <bits/stdc++.h>
using namespace std;
using ll = long long;
//孩子在前，父亲在后
vector<int> tpsort(vector<int> &fa){
    int n = fa.size()-1;
    vector<vector<int>> ch(n+1);
    for(int i=1;i<=n;i++) {
        if(fa[i]==-1)continue;
        ch[fa[i]].push_back(i);
    }
    vector<int> vis(n+1);
    for(int i=1;i<=n;i++)vis[i] = ch[i].size();
    deque<int> q;
    vector<int> ans;
    for(int i=1;i<=n;i++)if(vis[i]==0)q.push_back(i);
    while(!q.empty()){
        int x = q.front();q.pop_front();
        ans.push_back(x);
        int xx = fa[x];
        if(xx==-1)continue;
        vis[xx]--;
        if(vis[xx]==0)q.push_back(xx);
    }
    return ans;
}
void solve(){
    int n;cin>>n;
    vector<int> fa(n+1);
    for(int i=1;i<=n;i++)cin>>fa[i];
    vector<int> tp = tpsort(fa);
    for(int i=0;i<n;i++)cout<<tp[i]<<' ';
    cout<<endl;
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