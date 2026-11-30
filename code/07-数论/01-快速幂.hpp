// 快速幂
// 优先级 A
// MODP>0，指数非负。
long long qpow(long long x,unsigned long long y,long long MODP) {
    x%=MODP;
    if(x<0) x+=MODP;
    long long res=1%MODP;
    while(y) {
        if(y&1) res=(__int128)res*x%MODP;
        y>>=1;
        x=(__int128)x*x%MODP;
    }
    return res;
}
