// 双哈希
// 优先级 S
// 子串询问以 1 为起点，build 接收 0-based string。
class Hash {
    static constexpr long long MODP=1000000007,MODQ=1000000009,b=911382323;
    long long h[N],g[N],x[N],y[N];

public:
    void build(const string &s) {
        h[0]=g[0]=0,x[0]=y[0]=1;
        for(int i=1;i<=(int)s.size();i++) {
            int c=(unsigned char)s[i-1]+1;
            h[i]=(h[i-1]*b+c)%MODP,g[i]=(g[i-1]*b+c)%MODQ;
            x[i]=x[i-1]*b%MODP,y[i]=y[i-1]*b%MODQ;
        }
    }

    pair<long long,long long> query(int l,int r) {
        int d=r-l+1;
        return {(h[r]-h[l-1]*x[d]%MODP+MODP)%MODP,(g[r]-g[l-1]*y[d]%MODQ+MODQ)%MODQ};
    }
};
