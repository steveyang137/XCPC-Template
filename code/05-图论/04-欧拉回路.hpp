// 欧拉回路
// 优先级 S*
// 适用 在有向图中找闭合欧拉路线，入度和出度必须相等。
// 用法 每条弧只在起点的 g 中放入一次，solve(n,m) 返回首尾同点的点序，空结果表示不存在。
// 有向欧拉回路。g[p] 储存每条出边的终点，允许重边、自环。
vector<int> g[N];
int pos[N],deg[N];

vector<int> solve(int n,int m) {
    fill(deg+1,deg+n+1,0),fill(pos+1,pos+n+1,0);
    int s=1;
    for(int p=1;p<=n;p++) if(!g[p].empty()) {
        s=p,deg[p]-=(int)g[p].size();
        for(int to:g[p]) ++deg[to];
    }
    for(int p=1;p<=n;p++) if(deg[p]) return {};
    stack<int> st;
    vector<int> ans;
    st.push(s);
    while(!st.empty()) {
        int p=st.top(),&i=pos[p];
        if(i==(int)g[p].size()) ans.push_back(p),st.pop();
        else st.push(g[p][i++]);
    }
    if((int)ans.size()!=m+1) return {};
    reverse(ans.begin(),ans.end());
    return ans;
}
