// 欧拉路径
// 优先级 S*
// 无向图，给每条边唯一编号。返回点序列，空表示无欧拉路径。
vector<array<int,2> > g[N];
bool vis[M];
int pos[N];

vector<int> solve(int n,int m) {
    fill(vis,vis+m+1,0),fill(pos,pos+n+1,0);
    int s=1,cnt=0;
    for(int p=1;p<=n;p++) {
        if(!g[p].empty()&&!cnt) s=p;
        if(g[p].size()&1) s=p,++cnt;
    }
    if(cnt!=0&&cnt!=2) return {};
    stack<int> st;
    vector<int> ans;
    st.push(s);
    while(!st.empty()) {
        int p=st.top(),&i=pos[p];
        while(i<(int)g[p].size()&&vis[g[p][i][1]]) ++i;
        if(i==(int)g[p].size()) ans.push_back(p),st.pop();
        else {
            auto [to,id]=g[p][i++];
            vis[id]=1,st.push(to);
        }
    }
    if((int)ans.size()!=m+1) return {};
    reverse(ans.begin(),ans.end());
    return ans;
}
