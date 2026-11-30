// 基环树
// 优先级 A
// 连通无向基环树；find 返回环上点。重边、自环按度数计两端。
vector<int> g[N];
int deg[N],bel[N];

vector<int> find(int n) {
    queue<int> q;
    fill(bel+1,bel+n+1,0);
    for(int p=1;p<=n;p++)
        if((deg[p]=g[p].size())==1) q.push(p);
    while(!q.empty()) {
        int p=q.front();
        q.pop(),deg[p]=0;
        for(int to:g[p]) if(deg[to]&&!--deg[to]) q.push(to);
    }
    vector<int> a;
    for(int p=1;p<=n;p++) if(deg[p]>1) a.push_back(p),bel[p]=p,q.push(p);
    while(!q.empty()) {
        int p=q.front();
        q.pop();
        for(int to:g[p]) if(!bel[to]) bel[to]=bel[p],q.push(to);
    }
    return a; // bel[p] 为对应环根；返回值按点编号排列
}
