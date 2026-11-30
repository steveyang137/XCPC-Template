// 三维差分
// 优先级 B
// N、M、K 各留一格给右端点之后。
long long d[N][M][K];

void init(int n,int m,int k) {
    for(int i=0;i<=n+1;i++)
        for(int j=0;j<=m+1;j++)
            fill(d[i][j],d[i][j]+k+2,0);
}

void add(int x,int y,int z,int u,int v,int w,long long a) {
    for(int i=0;i<8;i++)
        d[i&1?u+1:x][i&2?v+1:y][i&4?w+1:z]+=__builtin_parity(i)?-a:a;
}

// 原地还原，只调用一次。
void build(int n,int m,int k) {
    for(int i=1;i<=n;i++)
        for(int j=1;j<=m;j++)
            for(int z=1;z<=k;z++) {
                d[i][j][z]+=d[i-1][j][z]+d[i][j-1][z]+d[i][j][z-1]
                    -d[i-1][j-1][z]-d[i-1][j][z-1]-d[i][j-1][z-1]+d[i-1][j-1][z-1];
            }
}
