// 倍增
// 优先级 S
// f[i] 是下一点，0 为终点。L 须覆盖询问 k 的最高位。
constexpr int L=61;
int up[N][L];

void init(int n,const int f[]) {
    for(int i=1;i<=n;i++) up[i][0]=f[i];
    for(int j=1;j<L;j++)
        for(int i=1;i<=n;i++)
            up[i][j]=up[up[i][j-1]][j-1];
}

int jump(int u,unsigned long long k) {
    for(int j=0;j<L;j++)
        if(k>>j&1) u=up[u][j];
    return u;
}
