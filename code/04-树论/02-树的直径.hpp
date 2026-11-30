// 树的直径
// 优先级 A
// 非负边权树。返回直径长度及两个端点。
vector<array<int,2> > g[N];
pair<long long,int> res;

void dfs(int p,int fat,long long d) {
    res=max(res,make_pair(d,p));
    for(auto [to,w]:g[p]) if(to!=fat) dfs(to,p,d+w);
}

tuple<long long,int,int> solve() {
    res={0,1},dfs(1,0,0);
    int p=res.second;
    res={0,p},dfs(p,0,0);
    return {res.first,p,res.second};
}
