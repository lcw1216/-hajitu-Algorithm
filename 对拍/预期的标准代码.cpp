#include<bits/stdc++.h>
using namespace std;
mt19937 rnd(time(0));
int getInt(int x,int y){
    return rnd()%(y-x+1)+x;
}
int main(){
    freopen("1.in","r",stdin);
    freopen("1.out","w",stdout);
    int n,x;
    cin>>n;
    int ans=0;
    for(int i=1;i<=n;i++){
        cin>>x;
        cout<<x<<"\n";
    }
//  cout<<ans;
}