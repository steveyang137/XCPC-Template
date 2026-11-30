// 李超线段树
// 优先级 A*
// 离散查询点 x[1..n] 严格递增。插入整条直线，查询最小值。
class SegTree {
    using I=__int128_t;
    struct Line {
        long long k,b;
        I get(long long x)const { return I(k)*x+b; }
    };
    struct Node {
        Line a;
        bool vis;
    } tr[N<<2];

#define mid (((pr-pl)>>1)+pl)
#define ls (p<<1)
#define rs (p<<1|1)

    long long x[N];
    int n;

    void modify(int p,int pl,int pr,Line a) {
        if(!tr[p].vis) { tr[p]={a,1}; return; }
        Line &b=tr[p].a;
        if(a.get(x[mid])<b.get(x[mid])) swap(a,b);
        if(pl==pr) return;
        if(a.get(x[pl])<b.get(x[pl])) modify(ls,pl,mid,a);
        else if(a.get(x[pr])<b.get(x[pr])) modify(rs,mid+1,pr,a);
    }

    public:
    void init(int m,const long long a[]) {
        n=m,copy(a+1,a+n+1,x+1);
        fill(tr,tr+(n<<2),Node{});
    }

    void add(long long k,long long b) { modify(1,1,n,{k,b}); }

    I query(int i) {
        I ans=I(1)<<126;
        for(int p=1,pl=1,pr=n;;) {
            if(tr[p].vis) ans=min(ans,tr[p].a.get(x[i]));
            if(pl==pr) return ans;
            if(i<=mid) p=ls,pr=mid;
            else p=rs,pl=mid+1;
        }
    }
} sgt;
#undef mid
#undef ls
#undef rs
