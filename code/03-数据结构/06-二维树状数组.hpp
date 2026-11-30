// 二维树状数组
// 优先级 A
class BIT {
    int n,m;
    long long t[N][M];
public:
    void init(int a,int b) {
        n=a,m=b;
        for(int i=1;i<=n;i++) fill(t[i]+1,t[i]+m+1,0);
    }

    void add(int x,int y,long long d) {
        for(int i=x;i<=n;i+=i&-i)
            for(int j=y;j<=m;j+=j&-j)
                t[i][j]+=d;
    }

    long long query(int x,int y) {
        long long ans=0;
        for(int i=x;i;i-=i&-i)
            for(int j=y;j;j-=j&-j)
                ans+=t[i][j];
        return ans;
    }

    long long query(int x,int y,int u,int v) {
        return query(u,v)-query(x-1,v)-query(u,y-1)+query(x-1,y-1);
    }
};
