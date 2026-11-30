// 高斯消元（模意义）
// 优先级 S*
// 适用 在质数模数下解线性方程组，非零主元可求逆。
// 用法 系数与常数归一到 [0,p)，gauss(n,m,p) 返回秩或 -1，随后从 ans 取解。
// 模数 p 为质数。a[1..n][m+1] 为增广矩阵，元素先取到 [0,p)。
int a[N][N],ans[N];
int pos[N];

int qpow(int a,int b,int p) {
    int v=1;
    for(;b;b>>=1,a=(__int128)a*a%p) if(b&1) v=(__int128)v*a%p;
    return v;
}

int gauss(int n,int m,int p) {
    int rk=0;
    fill(pos+1,pos+m+1,0),fill(ans+1,ans+m+1,0);
    for(int j=1;j<=m;j++) {
        int i=rk+1;
        while(i<=n&&!a[i][j]) ++i;
        if(i>n) continue;
        swap(a[++rk],a[i]),pos[j]=rk;
        int x=qpow(a[rk][j],p-2,p);
        for(int k=j;k<=m+1;k++) a[rk][k]=(__int128)a[rk][k]*x%p;
        for(int i=1;i<=n;i++) if(i!=rk&&a[i][j]) {
            x=a[i][j];
            for(int k=j;k<=m+1;k++) {
                int v=a[i][k]-(__int128)x*a[rk][k]%p;
                a[i][k]=v<0?v+p:v;
            }
        }
    }
    for(int i=rk+1;i<=n;i++) if(a[i][m+1]) return -1;
    for(int j=1;j<=m;j++) if(pos[j]) ans[j]=a[pos[j]][m+1];
    return rk; // -1 无解，自由元取 0
}
