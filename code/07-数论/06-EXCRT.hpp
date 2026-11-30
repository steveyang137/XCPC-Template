// EXCRT
// 优先级 S*
// 合并任意正模数，返回 {最小非负解, lcm}；无解返回 nullopt。
optional<pair<long long,long long> > excrt(const vector<pair<long long,long long> > &a) {
    long long x=0,MODP=1;
    for(auto [r,m]:a) {
        r%=m;
        if(r<0) r+=m;
        long long u=MODP%m,v=m,p=1,q=0;
        while(v) {
            long long k=u/v;
            u%=v,swap(u,v);
            p-=(__int128)k*q,swap(p,q);
        }
        long long d=r-x%m;
        if(d%u) return nullopt;
        long long t=m/u,k=(__int128)p*(d/u)%t;
        if(k<0) k+=t;
        if((__int128)MODP*t>LLONG_MAX) throw overflow_error("EXCRT");
        x+=MODP*k,MODP*=t;
    }
    return pair{x,MODP};
}
