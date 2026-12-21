#include<bits/stdc++.h>
using namespace std;
mt19937 rnd(time(0));
int getInt(int x,int y){
    return rnd()%(y-x+1)+x;
}
int main(){
    freopen("1.in","w",stdout);
    int n=getInt(5,10);
    cout<<n<<"\n";
    for(int i=1;i<=n;i++){
        cout<<getInt(1,10)<<" ";
    }
}