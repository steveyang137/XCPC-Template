// 二维前缀和
// 优先级 A
// N、M 分别为行列容量，0 行和 0 列保留为零。
long long pre[N][M];

void build(int n,int m,const int a[][M]) {
    for(int i=1;i<=n;i++)
        for(int j=1;j<=m;j++)
            pre[i][j]=pre[i-1][j]+pre[i][j-1]-pre[i-1][j-1]+a[i][j];
}

long long query(int x1,int y1,int x2,int y2) {
    return pre[x2][y2]-pre[x1-1][y2]-pre[x2][y1-1]+pre[x1-1][y1-1];
}
