// 线段树维护历史最值
// 优先级 B
// 区间加、区间历史最大值。标记包含最终偏移和最大前缀偏移。
class SegTree {
    struct Node {
        long long mx,his,tag,pre;
    } tr[N<<2];
    int n;

#define mid (((pr-pl)>>1)+pl)
#define ls (p<<1)
#define rs (p<<1|1)

    void add(int p,long long v,long long w) {
        auto &u=tr[p];
        u.his=max(u.his,u.mx+w),u.mx+=v;
        u.pre=max(u.pre,u.tag+w),u.tag+=v;
    }

    void pushdown(int p) {
        auto &u=tr[p];
        add(ls,u.tag,u.pre),add(rs,u.tag,u.pre);
        u.tag=u.pre=0;
    }

    void pushup(int p) {
        tr[p].mx=max(tr[ls].mx,tr[rs].mx);
        tr[p].his=max(tr[ls].his,tr[rs].his);
    }

    void build(int p,int pl,int pr,const int a[]) {
        tr[p]={};
        if(pl==pr) { tr[p].mx=tr[p].his=a[pl]; return; }
        build(ls,pl,mid,a),build(rs,mid+1,pr,a),pushup(p);
    }

    void modify(int p,int pl,int pr,int l,int r,long long d) {
        if(l<=pl&&pr<=r) { add(p,d,max(0LL,d)); return; }
        pushdown(p);
        if(l<=mid) modify(ls,pl,mid,l,r,d);
        if(mid+1<=r) modify(rs,mid+1,pr,l,r,d);
        pushup(p);
    }

    long long query(int p,int pl,int pr,int l,int r) {
        if(l<=pl&&pr<=r) return tr[p].his;
        pushdown(p);
        long long res=LLONG_MIN;
        if(l<=mid) res=max(res,query(ls,pl,mid,l,r));
        if(mid+1<=r) res=max(res,query(rs,mid+1,pr,l,r));
        return res;
    }

    public:
    void build(int _n,const int a[]) {
        n=_n;
        if(n) build(1,1,n,a);
    }

    void modify(int l,int r,long long d) {
        if(n&&l<=r) modify(1,1,n,l,r,d);
    }

    long long query(int l,int r) {
        return n&&l<=r?query(1,1,n,l,r):LLONG_MIN;
    }
} sgt;
#undef mid
#undef ls
#undef rs
