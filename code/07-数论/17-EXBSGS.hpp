// EXBSGS
// 优先级 A*
// 适用 求离散对数，但底数可能和模数不互质。
// 用法 m>0 时调用 exbsgs(a,b,m)，返回最小非负指数，若无解返回 -1。
// m>0，允许 gcd(a,m)>1。求最小非负指数，无解返回 -1。
int inv(int a,int m) {
    int u=a,v=m,x=1,y=0;
    while(v) {
        int q=u/v;
        u%=v,swap(u,v);
        x-=(__int128)q*y,swap(x,y);
    }
    return x<0?x+m:x;
}

int bsgs(int a,int b,int m) {
    if(m==1) return 0;
    a%=m,b%=m;
    if(a<0) a+=m;
    if(b<0) b+=m;
    if(b==1) return 0;
    int k=sqrtl(m)+1,x=1;
    unordered_map<int,int> mp;
    for(int i=0;i<k;i++) {
        mp.emplace(x,i);
        x=(__int128)x*a%m;
    }
    int v=inv(x,m);
    for(int i=0;i<=m/k;i++,b=(__int128)b*v%m) {
        auto it=mp.find(b);
        if(it!=mp.end()) return i*k+it->second;
    }
    return -1;
}

int exbsgs(int a,int b,int m) {
    if(m==1) return 0;
    a%=m,b%=m;
    if(a<0) a+=m;
    if(b<0) b+=m;
    int k=0,x=1;
    for(int g;(g=gcd(a,m))>1;) {
        if(x==b) return k;
        if(b%g) return -1;
        b/=g,m/=g,++k;
        x=(__int128)x*(a/g)%m;
    }
    if(m==1) return k;
    int ans=bsgs(a,(__int128)b*inv(x,m)%m,m);
    return ans<0?-1:ans+k;
}
