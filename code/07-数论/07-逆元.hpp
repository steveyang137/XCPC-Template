// 逆元
// 优先级 S
// m>1。不互质时返回 nullopt，适用于合数模数。
optional<long long> inv(long long a,long long m) {
    a%=m;
    if(a<0) a+=m;
    long long u=a,v=m,x=1,y=0;
    while(v) {
        long long q=u/v;
        u%=v,swap(u,v);
        x-=(__int128)q*y,swap(x,y);
    }
    if(u!=1) return nullopt;
    return x<0?x+m:x;
}
