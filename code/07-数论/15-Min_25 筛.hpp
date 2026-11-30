// Min_25 筛
// 优先级 B*
// 适用 求大范围积性函数前缀和，素数处的函数值能拆成易筛的幂和。
// 用法 当前 solve(n) 对 f(p^e)=p^e(p^e-1) 求和再模 1e9+7。换函数要同步改素数贡献和递归贡献。
// 示例积性函数 f(p^e)=p^e*(p^e-1)，f(1)=1，模 1e9+7。
// 更换函数时同步修改 f、素数和的组合以及递归中的贡献。
class Min25 {
    static constexpr int MODP=1000000007;
    int n,s;
    vector<int> p,lo,hi;
    vector<int> w,g1,g2,pre1,pre2;

    int norm(int x) { x%=MODP; return x<0?x+MODP:x; }
    int f(int x) { x%=MODP; return norm(x*(x-1)); }
    int id(int x) { return x<=s?lo[x]:hi[n/x]; }

    int dfs(int x,int y) {
        if(x<2||(y&&p[y-1]>=x)) return 0;
        int k=id(x);
        int ans=norm(g2[k]-g1[k]-pre2[y]+pre1[y]);
        for(int i=y;i<(int)p.size()&&p[i]<=x/p[i];i++) {
            int u=p[i];
            for(int v=u;v<=x/u;v*=u)
                ans=norm(ans+f(v)*dfs(x/v,i+1)+f(v*u));
        }
        return ans;
    }

public:
    int solve(int x) {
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
            int v=i%MODP;
            pre1.push_back(norm(pre1.back()+v)),pre2.push_back(norm(pre2.back()+v*v));
            for(int j=1LL*i*i;j<=s;j+=i) vis[j]=1;
        }
        for(int l=1,r;l<=n;l=r+1) {
            int t=n/l,v=t%MODP;
            r=n/t;
            (t<=s?lo[t]:hi[l])=w.size();
            w.push_back(t);
            int a=v*(v+1)%MODP*500000004%MODP;
            g1.push_back(norm(a-1)),g2.push_back(norm(a*(2*v+1)%MODP*333333336%MODP-1));
            if(r==n) break;
        }
        for(int j=0;j<(int)p.size();j++) {
            int u=p[j],v=u%MODP,b=v*v%MODP;
            for(int i=0;i<(int)w.size()&&w[i]>=u*u;i++) {
                int k=id(w[i]/u);
                g1[i]=norm(g1[i]-v*(g1[k]-pre1[j]));
                g2[i]=norm(g2[i]-b*(g2[k]-pre2[j]));
            }
        }
        return norm(1+dfs(n,0));
    }
};
