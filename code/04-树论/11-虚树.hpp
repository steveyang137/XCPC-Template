// 虚树
// 优先级 S*
// 外部提供 dfn、lca；用 HLD 时可引用 hld.dfn。返回虚树有向边；根也写回 root。
vector<array<int,2> > build(vector<int> a,int &root) {
    root=0;
    if(a.empty()) return {};
    auto cmp=[](int u,int v) { return dfn[u]<dfn[v]; };
    sort(a.begin(),a.end(),cmp);
    int n=a.size();
    for(int i=1;i<n;i++) a.push_back(lca(a[i-1],a[i]));
    sort(a.begin(),a.end(),cmp);
    a.erase(unique(a.begin(),a.end()),a.end());
    stack<int> st;
    st.push(a[0]);
    vector<array<int,2> > e;
    root=a[0];
    for(int i=1;i<(int)a.size();i++) {
        int v=a[i];
        while(lca(st.top(),v)!=st.top()) st.pop();
        e.push_back({st.top(),v}),st.push(v);
    }
    return e;
}
