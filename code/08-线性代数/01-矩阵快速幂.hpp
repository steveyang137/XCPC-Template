// 矩阵快速幂
// 优先级 S
// 方阵，下标 1..n。m>0，矩阵元素先化到 [0,m)。N 取小容量。
struct Mat { long long a[N][N]; };

Mat mul(const Mat &a,const Mat &b,int n,long long m) {
    Mat c{};
    for(int i=1;i<=n;i++)
        for(int k=1;k<=n;k++) if(a.a[i][k])
            for(int j=1;j<=n;j++)
                c.a[i][j]=((__int128)a.a[i][k]*b.a[k][j]+c.a[i][j])%m;
    return c;
}

Mat qpow(Mat a,int n,unsigned long long k,long long m) {
    Mat ans{};
    for(int i=1;i<=n;i++) ans.a[i][i]=1%m;
    for(;k;k>>=1,a=mul(a,a,n,m))
        if(k&1) ans=mul(ans,a,n,m);
    return ans;
}
