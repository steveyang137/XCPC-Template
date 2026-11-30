// 高斯消元（异或）
// 优先级 S*
// 适用 变量取 0/1、等式为异或关系，例如翻灯或奇偶约束。
// 用法 把系数及常数填进各 bitset 的第 1..m+1 位，再 gauss(n,m)，返回秩或 -1，解在 ans。
// a[1..n] 的 1..m 位为系数，第 m+1 位为常数。
bitset<N> a[N],ans;
int pos[N];

int gauss(int n,int m) {
    int rk=0;
    ans.reset(),fill(pos+1,pos+m+1,0);
    for(int j=1;j<=m;j++) {
        int i=rk+1;
        while(i<=n&&!a[i][j]) ++i;
        if(i>n) continue;
        swap(a[++rk],a[i]),pos[j]=rk;
        for(int k=1;k<=n;k++) if(k!=rk&&a[k][j]) a[k]^=a[rk];
    }
    for(int i=rk+1;i<=n;i++) if(a[i][m+1]) return -1;
    for(int j=1;j<=m;j++) if(pos[j]) ans[j]=a[pos[j]][m+1];
    return rk;
}
