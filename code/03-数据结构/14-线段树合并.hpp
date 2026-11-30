// 线段树合并
// 优先级 A*
// 权值线段树。两个输入根不可共享节点，合并后只保留返回根。
class SegTree {
    public:
    struct Node {
        array<int,2> son;
        long long sum;
    } tr[M];

#define mid (((pr-pl)>>1)+pl)
#define ls (tr[p].son[0])
#define rs (tr[p].son[1])

    int merge(int p,int q,int pl,int pr) {
        if(!p||!q) return p?p:q;
        tr[p].sum+=tr[q].sum;
        if(pl==pr) return p;
        ls=merge(ls,tr[q].son[0],pl,mid);
        rs=merge(rs,tr[q].son[1],mid+1,pr);
        return p;
    }
} sgt;
#undef mid
#undef ls
#undef rs
