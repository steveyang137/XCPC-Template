// ST 表
// 优先级 S
// 静态区间最大值。N 为容量，L>log2(N-1)。
constexpr int L=20;
int st[L][N],lg[N];

void build(int n,const int a[]) {
    lg[1]=0;
    for(int i=2;i<=n;i++) lg[i]=lg[i/2]+1;
    for(int i=1;i<=n;i++) st[0][i]=a[i];
    for(int j=1;(1LL<<j)<=n;j++)
        for(int i=1;i+(1LL<<j)-1<=n;i++)
            st[j][i]=max(st[j-1][i],st[j-1][i+(1LL<<(j-1))]);
}

int query(int l,int r) {
    int j=lg[r-l+1];
    return max(st[j][l],st[j][r-(1LL<<j)+1]);
}
