// 高斯消元（实数）
// 优先级 S*
// 适用 实数线性方程组，需要判断无解、唯一解或多解。
// 用法 填增广矩阵 a 后 gauss(n,m,eps)。返回 -1 为无解，否则返回秩，ans 给一组解。
// n 行 m 个未知数；a[1..n][m+1] 为右端常数。原地化简。
long double a[N][N],ans[N];
int pos[N];

int gauss(int n,int m,long double eps=1e-10L) {
    int rk=0;
    fill(pos+1,pos+m+1,0),fill(ans+1,ans+m+1,0);
    for(int j=1;j<=m;j++) {
        int p=rk+1;
        for(int i=rk+2;i<=n;i++) if(fabsl(a[i][j])>fabsl(a[p][j])) p=i;
        if(p>n||fabsl(a[p][j])<=eps) continue;
        swap(a[++rk],a[p]),pos[j]=rk;
        long double x=a[rk][j];
        for(int k=j;k<=m+1;k++) a[rk][k]/=x;
        for(int i=1;i<=n;i++) if(i!=rk) {
            x=a[i][j];
            for(int k=j;k<=m+1;k++) a[i][k]-=x*a[rk][k];
        }
    }
    for(int i=rk+1;i<=n;i++) if(fabsl(a[i][m+1])>eps) return -1;
    for(int j=1;j<=m;j++) if(pos[j]) ans[j]=a[pos[j]][m+1];
    return rk; // -1 无解，rk==m 唯一解，自由元取 0
}
