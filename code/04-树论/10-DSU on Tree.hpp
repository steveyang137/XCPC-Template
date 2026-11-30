// DSU on Tree
// 优先级 A
// 子树不同颜色数。颜色先离散化，a[u] 为颜色编号。
vector<int> g[N];
int a[N],siz[N],hson[N],dfn[N],rev[N],tot,cnt[N],ans[N],cur;

void dfs1(int p,int fat) {
    dfn[p]=++tot,rev[tot]=p,siz[p]=1,hson[p]=0;
    for(int to:g[p]) if(to!=fat) {
        dfs1(to,p),siz[p]+=siz[to];
        if(siz[to]>siz[hson[p]]) hson[p]=to;
    }
}

void add(int u,int op) {
    int &v=cnt[a[u]];
    if(op==1) cur+=++v==1;
    else cur-=--v==0;
}

void dfs2(int p,int fat,bool keep) {
    for(int to:g[p]) if(to!=fat&&to!=hson[p]) dfs2(to,p,0);
    if(hson[p]) dfs2(hson[p],p,1);
    for(int to:g[p]) if(to!=fat&&to!=hson[p])
        for(int i=dfn[to];i<dfn[to]+siz[to];i++) add(rev[i],1);
    add(p,1),ans[p]=cur;
    if(!keep) for(int i=dfn[p];i<dfn[p]+siz[p];i++) add(rev[i],-1);
}

void solve(int root) {
    tot=cur=0,fill(cnt,cnt+N,0),dfs1(root,0),dfs2(root,0,0);
}
