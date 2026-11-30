// 线段树分裂
// 优先级 A*
// 适用 把一棵权值线段树中的一段值域拆成独立的树。
// 用法 tot 设为已分配的最大节点号。q=sgt.split(p,pl,pr,l,r) 会改写 p，返回拆出的 q。
// 将 [l,r] 内权值从 p 移到返回根，M 预留新节点。
class SegTree {
    public:
    struct Node {
        array<int,2> son;
        int sum;
    } tr[M];

#define mid (((pr-pl)>>1)+pl)
#define ls (tr[p].son[0])
#define rs (tr[p].son[1])

    int tot;

    int split(int &p,int pl,int pr,int l,int r) {
        if(!p||r<pl||pr<l) return 0;
        if(l<=pl&&pr<=r) {
            int v=p;
            p=0;
            return v;
        }
        int a=split(ls,pl,mid,l,r),b=split(rs,mid+1,pr,l,r);
        tr[p].sum=tr[ls].sum+tr[rs].sum;
        if(!a&&!b) return 0;
        int v=++tot;
        tr[v]={{a,b},tr[a].sum+tr[b].sum};
        return v;
    }
} sgt;
#undef mid
#undef ls
#undef rs
