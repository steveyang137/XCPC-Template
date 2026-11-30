// 树状数组
// 优先级 S
class BIT {
    int n;
    int t[N];
public:
    void init(int m) {
        n=m;
        fill(t+1,t+n+1,0);
    }

    void add(int k,int d) {
        for(;k<=n;k+=k&-k) t[k]+=d;
    }

    int query(int x) {
        int ans=0;
        for(;x;x-=x&-x) ans+=t[x];
        return ans;
    }

    int query(int l,int r) { return query(r)-query(l-1); }
};
