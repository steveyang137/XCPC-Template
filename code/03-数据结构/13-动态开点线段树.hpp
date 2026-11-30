// 动态开点线段树
// 优先级 S
// 单点加、区间和。M 为节点池容量；坐标区间长度须可表示。
class SegTree {
    struct Node {
        array<int,2> son;
        long long sum;
    } tr[M];

#define mid (((pr-pl)>>1)+pl)
#define ls (tr[p].son[0])
#define rs (tr[p].son[1])

    int tot=0;

    public:
    void init() { tot=0,tr[0]={}; }

    void modify(int &p,long long pl,long long pr,long long k,long long d) {
        if(!p) p=++tot,tr[p]={};
        tr[p].sum+=d;
        if(pl==pr) return;
        if(k<=mid) modify(ls,pl,mid,k,d);
        else modify(rs,mid+1,pr,k,d);
    }

    long long query(int p,long long pl,long long pr,long long l,long long r) {
        if(!p||r<pl||pr<l) return 0;
        if(l<=pl&&pr<=r) return tr[p].sum;
        return query(ls,pl,mid,l,r)+query(rs,mid+1,pr,l,r);
    }
} sgt;
#undef mid
#undef ls
#undef rs
