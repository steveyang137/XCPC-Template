// 树链剖分求 LCA
// 优先级 S
// 先用树链剖分板子的 hld.init(root)。
int lca(int u,int v) {
    auto &fa=hld.fa,&dep=hld.dep,&top=hld.top;
    while(top[u]!=top[v]) {
        if(dep[top[u]]<dep[top[v]]) swap(u,v);
        u=fa[top[u]];
    }
    return dep[u]<dep[v]?u:v;
}
