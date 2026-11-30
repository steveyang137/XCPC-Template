// 线性同余方程
// 优先级 S
// a*x=b (mod m)，m>0。返回最小非负解及所有解之间的步长。
optional<pair<long long,long long> > solve(long long a,long long b,long long m) {
    a%=m;
    if(a<0) a+=m;
    long long x=1,y=0,u=a,v=m;
    while(v) {
        long long q=u/v;
        u%=v,swap(u,v);
        x-=(__int128)q*y,swap(x,y);
    }
    if(b%u) return nullopt;
    m/=u;
    long long r=(__int128)x*(b/u)%m;
    if(r<0) r+=m;
    return pair{r,m};
}
