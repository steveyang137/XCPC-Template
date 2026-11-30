// 二维差分
// 优先级 A
// 每维多开一格；初始矩阵可逐点 add。
long long d[N][M];

void init(int n,int m) {
    for(int i=0;i<=n+1;i++) fill(d[i],d[i]+m+2,0);
}

void add(int x1,int y1,int x2,int y2,long long v) {
    d[x1][y1]+=v,d[x2+1][y2+1]+=v;
    d[x1][y2+1]-=v,d[x2+1][y1]-=v;
}

void build(int n,int m,long long a[][M]) {
    fill(a[0],a[0]+m+1,0);
    for(int i=1;i<=n;i++) {
        a[i][0]=0;
        for(int j=1;j<=m;j++)
            a[i][j]=d[i][j]+a[i-1][j]+a[i][j-1]-a[i-1][j-1];
    }
}
