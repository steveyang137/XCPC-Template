// 三维前缀和
// 优先级 B
// N、M、K 为三个维度的容量，0 平面保留为零。
long long pre[N][M][K];

void build(int n,int m,int k,const int a[][M][K]) {
    for(int i=1;i<=n;i++)
        for(int j=1;j<=m;j++)
            for(int z=1;z<=k;z++)
                pre[i][j][z]=a[i][j][z]+pre[i-1][j][z]+pre[i][j-1][z]+pre[i][j][z-1]
                    -pre[i-1][j-1][z]-pre[i-1][j][z-1]-pre[i][j-1][z-1]+pre[i-1][j-1][z-1];
}

long long query(int x,int y,int z,int u,int v,int w) {
    long long ans=0;
    for(int i=0;i<8;i++) {
        long long t=pre[i&1?x-1:u][i&2?y-1:v][i&4?z-1:w];
        ans+=__builtin_parity(i)?-t:t;
    }
    return ans;
}
