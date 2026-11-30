// 线段树区间加、赋值、求和
// 优先级 S
class SegTree {
    struct Node {
        long long sum,tag,val;
        bool vis;
    } tr[N<<2];
    int n;

#define mid (((pr-pl)>>1)+pl)
#define ls (p<<1)
#define rs (p<<1|1)

    // 赋值清空旧加法，之后的加法直接累入赋值标记。
    void cover(int p,int len,long long d) { tr[p]={len*d,0,d,1}; }

    void inc(int p,int len,long long d) {
        auto &u=tr[p];
        u.sum+=len*d;
        if(u.vis) u.val+=d;
        else u.tag+=d;
    }

    void pushdown(int p,int pl,int pr) {
        auto &u=tr[p];
        if(!u.vis&&!u.tag) return;
        if(u.vis) {
            cover(ls,mid-pl+1,u.val),cover(rs,pr-mid,u.val);
            u.vis=0;
        } else {
            inc(ls,mid-pl+1,u.tag),inc(rs,pr-mid,u.tag);
            u.tag=0;
        }
    }

    void pushup(int p) { tr[p].sum=tr[ls].sum+tr[rs].sum; }

    void modify(int p,int pl,int pr,int l,int r,long long d,bool cov) {
        if(l<=pl&&pr<=r) {
            if(cov) cover(p,pr-pl+1,d);
            else inc(p,pr-pl+1,d);
            return;
        }
        pushdown(p,pl,pr);
        if(l<=mid) modify(ls,pl,mid,l,r,d,cov);
        if(mid+1<=r) modify(rs,mid+1,pr,l,r,d,cov);
        pushup(p);
    }

    void build(int p,int pl,int pr,const int a[]) {
        tr[p]={};
        if(pl==pr) { tr[p].sum=a[pl]; return; }
        build(ls,pl,mid,a),build(rs,mid+1,pr,a);
        pushup(p);
    }

    long long query(int p,int pl,int pr,int l,int r) {
        if(l<=pl&&pr<=r) return tr[p].sum;
        pushdown(p,pl,pr);
        long long res=0;
        if(l<=mid) res+=query(ls,pl,mid,l,r);
        if(mid+1<=r) res+=query(rs,mid+1,pr,l,r);
        return res;
    }

    public:
    void build(int _n,const int a[]) {
        n=_n;
        if(n) build(1,1,n,a);
    }

    void add(int l,int r,long long d) {
        if(n&&l<=r) modify(1,1,n,l,r,d,0);
    }

    void modify(int l,int r,long long d) {
        if(n&&l<=r) modify(1,1,n,l,r,d,1);
    }

    long long query(int l,int r) {
        return n&&l<=r?query(1,1,n,l,r):0;
    }
} sgt;
#undef mid
#undef ls
#undef rs
