// 杜教筛
// 优先级 B*
// 适用 求上界很大的欧拉函数和莫比乌斯函数前缀和，无法直接筛到上界。
// 用法 Sieve 对象 init(B) 后调用 query(n)，读 {phi 前缀和,mu 前缀和}。多次查询可共用缓存。
// 求 phi、mu 的前缀和。N 为预筛容量，查询值与答案须在 有符号 64 位 范围。
class Sieve {
    int p[N],lp[N],m,cnt;
    int a[N],b[N];
    unordered_map<int,pair<int,int> > mp;

public:
    void init(int n) {
        m=n,cnt=0,mp.clear(),fill(lp+1,lp+m+1,0);
        a[0]=b[0]=0,a[1]=b[1]=1;
        for(int i=2;i<=m;i++) {
            if(!lp[i]) p[++cnt]=lp[i]=i,a[i]=i-1,b[i]=-1;
            for(int j=1;j<=cnt&&p[j]<=m/i;j++) {
                int x=i*p[j];
                lp[x]=p[j];
                if(i%p[j]==0) { a[x]=a[i]*p[j],b[x]=0; break; }
                a[x]=a[i]*(p[j]-1),b[x]=-b[i];
            }
        }
        for(int i=1;i<=m;i++) a[i]+=a[i-1],b[i]+=b[i-1];
    }

    pair<int,int> query(int n) {
        if(n<=m) return {a[n],b[n]};
        if(auto it=mp.find(n);it!=mp.end()) return it->second;
        __int128 x=(__int128)n*((__int128)n+1)/2,y=1;
        for(int l=2,r;l<=n;l=r+1) {
            int q=n/l;
            r=n/q;
            auto [u,v]=query(q);
            x-=(__int128)(r-l+1)*u,y-=(__int128)(r-l+1)*v;
            if(r==n) break;
        }
        return mp[n]={x,y};
    }
};
