const ll INF = (ll)1e18;
bool check(int k){

}
//方向和check都自己定
int bins(int l,int r){
    int l = 0,r = INF;
    while(l<=r){
        int mid = (l+r)/2;
        if(check(mid)){
            ans = mid;
            l = mid+1;
        }else r = mid-1;
    }
    return ans;
}
