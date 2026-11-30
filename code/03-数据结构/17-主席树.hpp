// 主席树
// 优先级 S
// a 已离散化为 [1,m]，k 从 1 开始。M 至少为 n*(ceil(log2(m))+1)+1。
class SegTree {
    struct Node {
        array<int,2> son;
        int sum;
    } tr[M];

#define mid (((pr-pl)>>1)+pl)
#define ls (tr[p].son[0])
#define rs (tr[p].son[1])

    int root[N],m,tot;

    int add(int p,int pl,int pr,int k) {
        int q=++tot;
        tr[q]=tr[p],++tr[q].sum;
        if(pl==pr) return q;
        if(k<=mid) tr[q].son[0]=add(ls,pl,mid,k);
        else tr[q].son[1]=add(rs,mid+1,pr,k);
        return q;
    }

    public:
    void build(int n,int v,const int a[]) {
        m=v,tot=root[0]=0,tr[0]={};
        for(int i=1;i<=n;i++) root[i]=add(root[i-1],1,m,a[i]);
    }

    int kth(int l,int r,int k) {
        int u=root[l-1],v=root[r],pl=1,pr=m;
        while(pl<pr) {
            int s=tr[tr[v].son[0]].sum-tr[tr[u].son[0]].sum;
            if(k<=s) u=tr[u].son[0],v=tr[v].son[0],pr=mid;
            else k-=s,u=tr[u].son[1],v=tr[v].son[1],pl=mid+1;
        }
        return pl;
    }
} sgt;
#undef mid
#undef ls
#undef rs
