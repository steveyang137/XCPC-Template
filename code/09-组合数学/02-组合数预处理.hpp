// 组合数预处理
// 优先级 S
// p 为质数，0<=n<p；peng 和 ipeng 用于 O(1) 组合数查询。
long long peng[N],ipeng[N],MODP;

long long qpow(long long a,long long b) {
    long long ans=1;
    for(;b;b>>=1,a=(__int128)a*a%MODP) if(b&1) ans=(__int128)ans*a%MODP;
    return ans;
}

void pre(int n,long long p) {
    MODP=p,peng[0]=1;
    for(int i=1;i<=n;i++) peng[i]=(__int128)peng[i-1]*i%MODP;
    ipeng[n]=qpow(peng[n],p-2);
    for(int i=n;i;i--) ipeng[i-1]=(__int128)ipeng[i]*i%MODP;
}

long long C(int n,int m) {
    if(n<0||m<0||m>n) return 0;
    return (__int128)peng[n]*ipeng[m]%MODP*ipeng[n-m]%MODP;
}
