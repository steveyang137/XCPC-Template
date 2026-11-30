// NTT
// 优先级 S*
// 模 998244353，生成元 3，卷积补齐长度至多 2^23。
constexpr long long MODP=998244353;

long long qpow(long long a,int b) {
    long long ans=1;
    for(;b;b>>=1,a=a*a%MODP) if(b&1) ans=ans*a%MODP;
    return ans;
}

void ntt(vector<long long> &a,bool inv) {
    int n=a.size();
    for(int i=1,j=0;i<n;i++) {
        int k=n/2;
        for(;j&k;k>>=1) j^=k;
        j^=k;
        if(i<j) swap(a[i],a[j]);
    }
    for(int l=1;l<n;l*=2) {
        long long wn=qpow(inv?qpow(3,MODP-2):3,(MODP-1)/(l*2));
        for(int i=0;i<n;i+=l*2) {
            long long w=1;
            for(int j=0;j<l;j++,w=w*wn%MODP) {
                long long x=a[i+j],y=a[i+j+l]*w%MODP;
                a[i+j]=(x+y)%MODP,a[i+j+l]=(x-y+MODP)%MODP;
            }
        }
    }
    if(inv) {
        long long k=qpow(n,MODP-2);
        for(auto &v:a) v=v*k%MODP;
    }
}

vector<long long> solve(vector<long long> a,vector<long long> b) {
    if(a.empty()||b.empty()) return {};
    if(a.size()+b.size()-1>1ULL<<23) throw length_error("NTT");
    int m=a.size()+b.size()-1,n=1;
    while(n<m) n*=2;
    a.resize(n),b.resize(n);
    for(auto &x:a) x=(x%MODP+MODP)%MODP;
    for(auto &x:b) x=(x%MODP+MODP)%MODP;
    ntt(a,0),ntt(b,0);
    for(int i=0;i<n;i++) a[i]=a[i]*b[i]%MODP;
    ntt(a,1),a.resize(m);
    return a;
}
