// KD Tree
// 优先级 B*
// 适用 静态二维点集上多次查询最近邻，查询点不必在集合内。
// 用法 以 KDTree::P p[1..n] 调 init(n,p)，query({x,y}) 返回最近距离的平方，空集合返回无穷。
// 静态二维最近点。距离平方使用 long double，支持重合点。
class KDTree {
public:
    using P=array<long double,2>;

private:
    struct Node { P p,mn,mx; int ls,rs; } t[N];
    P a[N];
    int tot,root;

    int build(int l,int r,int d) {
        if(l>r) return 0;
        int mid=l+(r-l)/2,u=++tot;
        nth_element(a+l,a+mid,a+r+1,[&](P x,P y) { return x[d]<y[d]; });
        t[u]={a[mid],a[mid],a[mid],build(l,mid-1,d^1),build(mid+1,r,d^1)};
        for(int v:{t[u].ls,t[u].rs}) if(v)
            for(int j=0;j<2;j++)
                t[u].mn[j]=min(t[u].mn[j],t[v].mn[j]),t[u].mx[j]=max(t[u].mx[j],t[v].mx[j]);
        return u;
    }

    long double bound(int u,P x) {
        if(!u) return INFINITY;
        long double ans=0;
        for(int j=0;j<2;j++) {
            auto d=max({0.L,t[u].mn[j]-x[j],x[j]-t[u].mx[j]});
            ans+=d*d;
        }
        return ans;
    }

    void query(int u,P x,long double &ans) {
        if(!u) return;
        auto [a,b]=t[u].p;
        a-=x[0],b-=x[1],ans=min(ans,a*a+b*b);
        int l=t[u].ls,r=t[u].rs;
        long double d=bound(l,x),e=bound(r,x);
        if(d>e) swap(d,e),swap(l,r);
        if(d<ans) query(l,x,ans);
        if(e<ans) query(r,x,ans);
    }

public:
    void init(int n,const P p[]) {
        copy(p+1,p+n+1,a+1);
        tot=0,root=build(1,n,0);
    }

    long double query(P x) {
        long double ans=INFINITY;
        query(root,x,ans);
        return ans;
    }
};
