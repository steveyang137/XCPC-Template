// 狄利克雷卷积
// 优先级 A*
// h=f*g，h[n]=sum_{d|n} f[d]*g[n/d]。值及中间和须可表示。
void solve(int n,const long long f[],const long long g[],long long h[]) {
    fill(h+1,h+n+1,0);
    for(int i=1;i<=n;i++) for(int j=1;j<=n/i;j++) h[i*j]+=f[i]*g[j];
}
