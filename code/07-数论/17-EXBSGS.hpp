// EXBSGS
// 优先级 A*
// m>0，允许 gcd(a,m)>1。求最小非负指数，无解返回 -1。
long long inv(long long a,long long m) {
    long long u=a,v=m,x=1,y=0;
    while(v) {
        long long q=u/v;
        u%=v,swap(u,v);
        x-=(__int128)q*y,swap(x,y);
    }
    return x<0?x+m:x;
}

long long bsgs(long long a,long long b,long long m) {
    if(m==1) return 0;
    a%=m,b%=m;
    if(a<0) a+=m;
    if(b<0) b+=m;
    if(b==1) return 0;
    long long k=sqrtl(m)+1,x=1;
    unordered_map<long long,long long> mp;
    for(long long i=0;i<k;i++) {
        mp.emplace(x,i);
        x=(__int128)x*a%m;
    }
    long long v=inv(x,m);
    for(long long i=0;i<=m/k;i++,b=(__int128)b*v%m) {
        auto it=mp.find(b);
        if(it!=mp.end()) return i*k+it->second;
    }
    return -1;
}

long long exbsgs(long long a,long long b,long long m) {
    if(m==1) return 0;
    a%=m,b%=m;
    if(a<0) a+=m;
    if(b<0) b+=m;
    long long k=0,x=1;
    for(long long g;(g=gcd(a,m))>1;) {
        if(x==b) return k;
        if(b%g) return -1;
        b/=g,m/=g,++k;
        x=(__int128)x*(a/g)%m;
    }
    if(m==1) return k;
    long long ans=bsgs(a,(__int128)b*inv(x,m)%m,m);
    return ans<0?-1:ans+k;
}
