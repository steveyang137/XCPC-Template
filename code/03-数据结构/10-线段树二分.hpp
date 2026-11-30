// 线段树二分
// 优先级 S
// tr[p].mx 维护区间最大值。查询 [l,r] 首个 >= v 的位置，失败返回 0。
class SegTree {
    struct Node {
        int mx;
    } tr[N<<2];
    int n;

#define mid (((pr-pl)>>1)+pl)
#define ls (p<<1)
#define rs (p<<1|1)

    void pushup(int p) { tr[p].mx=max(tr[ls].mx,tr[rs].mx); }

    void build(int p,int pl,int pr,const int a[]) {
        if(pl==pr) { tr[p].mx=a[pl]; return; }
        build(ls,pl,mid,a),build(rs,mid+1,pr,a),pushup(p);
    }

    void modify(int p,int pl,int pr,int k,int d) {
        if(pl==pr) { tr[p].mx=d; return; }
        if(k<=mid) modify(ls,pl,mid,k,d);
        else modify(rs,mid+1,pr,k,d);
        pushup(p);
    }

    int find(int p,int pl,int pr,int l,int r,int v) {
        if(r<pl||pr<l||tr[p].mx<v) return 0;
        if(pl==pr) return pl;
        int res=find(ls,pl,mid,l,r,v);
        return res?res:find(rs,mid+1,pr,l,r,v);
    }

    public:
    void build(int _n,const int a[]) {
        n=_n;
        if(n) build(1,1,n,a);
    }

    void modify(int k,int d) {
        if(n) modify(1,1,n,k,d);
    }

    int find(int l,int r,int v) {
        return n&&l<=r?find(1,1,n,l,r,v):0;
    }
} sgt;
#undef mid
#undef ls
#undef rs
