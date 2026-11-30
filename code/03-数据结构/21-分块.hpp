// 分块
// 优先级 A*
// 区间加、区间和，均摊 O(sqrt(n))。
class Block {
    int b;
    long long a[N],sum[N],tag[N];

    int id(int x) { return (x-1)/b+1; }

public:
    void init(int n,const int v[]) {
        b=max(1LL,(long long)sqrt(n));
        fill(sum+1,sum+id(n)+1,0),fill(tag+1,tag+id(n)+1,0);
        for(int i=1;i<=n;i++) sum[id(i)]+=a[i]=v[i];
    }

    void add(int l,int r,long long d) {
        while(l<=r&&(l-1)%b) a[l]+=d,sum[id(l)]+=d,++l;
        while(l+b-1<=r) tag[id(l)]+=d,l+=b;
        while(l<=r) a[l]+=d,sum[id(l)]+=d,++l;
    }

    long long query(int l,int r) {
        long long ans=0;
        while(l<=r&&(l-1)%b) ans+=a[l]+tag[id(l)],++l;
        while(l+b-1<=r) ans+=sum[id(l)]+tag[id(l)]*b,l+=b;
        while(l<=r) ans+=a[l]+tag[id(l)],++l;
        return ans;
    }
};
