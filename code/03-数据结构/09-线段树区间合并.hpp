// 线段树区间合并
// 优先级 S
// 最大非空子段和。查询时按左右顺序合并，空区间的 ans 为 LLONG_MIN。
class SegTree {
    struct Node {
        long long sum,pre,suf,ans;
        Node(long long x=0):sum(x),pre(x),suf(x),ans(x) {}
    } tr[N<<2];
    int n;

#define mid (((pr-pl)>>1)+pl)
#define ls (p<<1)
#define rs (p<<1|1)

    Node merge(Node a,Node b) {
        Node c;
        c.sum=a.sum+b.sum;
        c.pre=max(a.pre,a.sum+b.pre);
        c.suf=max(b.suf,b.sum+a.suf);
        c.ans=max({a.ans,b.ans,a.suf+b.pre});
        return c;
    }

    void pushup(int p) { tr[p]=merge(tr[ls],tr[rs]); }

    void build(int p,int pl,int pr,const int a[]) {
        if(pl==pr) { tr[p]=Node(a[pl]); return; }
        build(ls,pl,mid,a),build(rs,mid+1,pr,a),pushup(p);
    }

    void modify(int p,int pl,int pr,int k,int d) {
        if(pl==pr) { tr[p]=Node(d); return; }
        if(k<=mid) modify(ls,pl,mid,k,d);
        else modify(rs,mid+1,pr,k,d);
        pushup(p);
    }

    Node query(int p,int pl,int pr,int l,int r) {
        if(l<=pl&&pr<=r) return tr[p];
        if(r<=mid) return query(ls,pl,mid,l,r);
        if(mid+1<=l) return query(rs,mid+1,pr,l,r);
        return merge(query(ls,pl,mid,l,r),query(rs,mid+1,pr,l,r));
    }

    public:
    void build(int _n,const int a[]) {
        n=_n;
        if(n) build(1,1,n,a);
    }

    void modify(int k,int d) {
        if(n) modify(1,1,n,k,d);
    }

    Node query(int l,int r) {
        return n&&l<=r?query(1,1,n,l,r):Node(LLONG_MIN);
    }
} sgt;
#undef mid
#undef ls
#undef rs
