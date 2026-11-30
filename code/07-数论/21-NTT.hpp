// NTT
// 优先级 S*
// 适用 需要在 998244353 下精确做普通卷积。
// 用法 传 0-based 系数给 solve(a,b)，它会进行取模及补齐。补齐长度不超过 2^23。
// 模 998244353，生成元 3，卷积补齐长度至多 2^23。
constexpr int MODP=998244353;

int qpow(int a,int b) {
    int ans=1;
    for(;b;b>>=1,a=a*a%MODP) if(b&1) ans=ans*a%MODP;
    return ans;
}

void ntt(vector<int> &a,bool inv) {
    int n=a.size();
    for(int i=1,j=0;i<n;i++) {
        int k=n/2;
        for(;j&k;k>>=1) j^=k;
        j^=k;
        if(i<j) swap(a[i],a[j]);
    }
    for(int l=1;l<n;l*=2) {
        int wn=qpow(inv?qpow(3,MODP-2):3,(MODP-1)/(l*2));
        for(int i=0;i<n;i+=l*2) {
            int w=1;
            for(int j=0;j<l;j++,w=w*wn%MODP) {
                int x=a[i+j],y=a[i+j+l]*w%MODP;
                a[i+j]=(x+y)%MODP,a[i+j+l]=(x-y+MODP)%MODP;
            }
        }
    }
    if(inv) {
        int k=qpow(n,MODP-2);
        for(auto &v:a) v=v*k%MODP;
    }
}

vector<int> solve(vector<int> a,vector<int> b) {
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
