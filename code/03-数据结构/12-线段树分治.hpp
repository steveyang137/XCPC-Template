// 线段树分治
// 优先级 S*
// 适用 边随时间加入或删除，且可以离线求每个时刻的连通块数。
// 用法 把每条边的有效期转成闭区间，sgt.init(n,q) 后 sgt.add(l,r,u,v)，最后 sgt.solve(res)。
// 时间区间挂边，查询每一时刻的连通分量数。撤销并查集只按大小合并。
class SegTree {
    struct Node {
        vector<array<int,2> > e;
    } tr[N<<2];

#define mid (((pr-pl)>>1)+pl)
#define ls (p<<1)
#define rs (p<<1|1)

    vector<int> st;
    int fa[N],siz[N],ans,q;

    int find(int u) {
        while(fa[u]!=u) u=fa[u];
        return u;
    }

    void merge(int u,int v) {
        u=find(u),v=find(v);
        if(u==v) return;
        if(siz[u]<siz[v]) swap(u,v);
        fa[v]=u,siz[u]+=siz[v],st.push_back(v),--ans;
    }

    void add(int p,int pl,int pr,int l,int r,int u,int v) {
        if(l<=pl&&pr<=r) { tr[p].e.push_back({u,v}); return; }
        if(l<=mid) add(ls,pl,mid,l,r,u,v);
        if(mid+1<=r) add(rs,mid+1,pr,l,r,u,v);
    }

    void solve(int p,int pl,int pr,int res[]) {
        int top=st.size();
        for(auto [u,v]:tr[p].e) merge(u,v);
        if(pl==pr) res[pl]=ans;
        else {
            solve(ls,pl,mid,res),solve(rs,mid+1,pr,res);
        }
        while((int)st.size()>top) {
            int u=st.back();
            st.pop_back();
            siz[fa[u]]-=siz[u],fa[u]=u,++ans;
        }
    }

    public:
    void init(int n,int _q) {
        q=_q;
        for(int i=1;i<=n;i++) fa[i]=i,siz[i]=1;
        for(int i=1;i<(q<<2);i++) tr[i].e.clear();
        st.clear(),ans=n;
    }

    void add(int l,int r,int u,int v) {
        if(q&&l<=r) add(1,1,q,l,r,u,v);
    }

    void solve(int res[]) {
        if(q) solve(1,1,q,res);
    }
} sgt;
#undef mid
#undef ls
#undef rs
