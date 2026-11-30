// Min_25 筛
// 优先级 B*
// 示例积性函数 f(p^e)=p^e*(p^e-1)，f(1)=1，模 1e9+7。
// 更换函数时同步修改 f、素数和的组合以及递归中的贡献。
class Min25 {
    static constexpr long long MODP=1000000007;
    long long n,s;
    vector<int> p,lo,hi;
    vector<long long> w,g1,g2,pre1,pre2;

    long long norm(long long x) { x%=MODP; return x<0?x+MODP:x; }
    long long f(long long x) { x%=MODP; return norm(x*(x-1)); }
    int id(long long x) { return x<=s?lo[x]:hi[n/x]; }

    long long dfs(long long x,int y) {
        if(x<2||(y&&p[y-1]>=x)) return 0;
        int k=id(x);
        long long ans=norm(g2[k]-g1[k]-pre2[y]+pre1[y]);
        for(int i=y;i<(int)p.size()&&p[i]<=x/p[i];i++) {
            long long u=p[i];
            for(long long v=u;v<=x/u;v*=u)
                ans=norm(ans+f(v)*dfs(x/v,i+1)+f(v*u));
        }
        return ans;
    }

public:
    long long solve(long long x) {
        if(x<2) return x;
        n=x,s=sqrtl(n);
        while((s+1)<=n/(s+1)) ++s;
        while(s>n/s) --s;
        p.clear(),w.clear(),g1.clear(),g2.clear();
        lo.assign(s+1,0),hi.assign(s+1,0);
        pre1={0},pre2={0};
        vector<bool> vis(s+1);
        for(int i=2;i<=s;i++) if(!vis[i]) {
            p.push_back(i);
            long long v=i%MODP;
            pre1.push_back(norm(pre1.back()+v)),pre2.push_back(norm(pre2.back()+v*v));
            for(long long j=1LL*i*i;j<=s;j+=i) vis[j]=1;
        }
        for(long long l=1,r;l<=n;l=r+1) {
            long long t=n/l,v=t%MODP;
            r=n/t;
            (t<=s?lo[t]:hi[l])=w.size();
            w.push_back(t);
            long long a=v*(v+1)%MODP*500000004%MODP;
            g1.push_back(norm(a-1)),g2.push_back(norm(a*(2*v+1)%MODP*333333336%MODP-1));
            if(r==n) break;
        }
        for(int j=0;j<(int)p.size();j++) {
            long long u=p[j],v=u%MODP,b=v*v%MODP;
            for(int i=0;i<(int)w.size()&&w[i]>=u*u;i++) {
                int k=id(w[i]/u);
                g1[i]=norm(g1[i]-v*(g1[k]-pre1[j]));
                g2[i]=norm(g2[i]-b*(g2[k]-pre2[j]));
            }
        }
        return norm(1+dfs(n,0));
    }
};
