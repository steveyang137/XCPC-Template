// CRT
// 优先级 S*
// 模数均为正且两两互素，总乘积不超过 LLONG_MAX。
long long crt(const vector<pair<long long,long long> > &a) {
    long long MODP=1;
    for(auto [r,m]:a) {
        if((__int128)MODP*m>LLONG_MAX) throw overflow_error("CRT");
        MODP*=m;
    }
    long long ans=0;
    for(auto [r,m]:a) {
        long long p=MODP/m,u=p%m,v=m,x=1,y=0;
        while(v) {
            long long q=u/v;
            u%=v,swap(u,v);
            x-=(__int128)q*y,swap(x,y);
        }
        if(u!=1) throw invalid_argument("CRT");
        long long c=(__int128)r*x%m;
        if(c<0) c+=m;
        ans=((__int128)ans+(__int128)c*p)%MODP;
    }
    return ans;
}
