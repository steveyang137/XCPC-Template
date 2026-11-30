// 插头 DP
// 优先级 B*
// 适用 窄网格上统计经过所有可用格子的单个无向 Hamilton 回路，轮廓要维护连通关系。
// 用法 棋盘用 vector<string>，'#' 标障碍，solve(g) 计数。尽量令较短的一维作列。
// 无向网格 Hamilton 回路计数。'#' 为障碍，m<=30；答案须放入 有符号 64 位。
int solve(const vector<string> &g) {
    using U=uint64_t;
    if(g.empty()) return 0;
    int n=g.size(),m=g[0].size(),last=-1;
    for(int i=0;i<n;i++)
        for(int j=0;j<m;j++) if(g[i][j]!='#') last=i*m+j;
    unordered_map<U,int> dp,nd;
    dp[0]=1;
    int ans=0;
    for(int i=0;i<n;i++) {
        for(int j=0;j<m;j++) {
            nd.clear();
            int a=j*2,b=a+2;
            bool d=i+1<n&&g[i+1][j]!='#',r=j+1<m&&g[i][j+1]!='#';
            for(auto [s,c]:dp) {
                int x=s>>a&3,y=s>>b&3;
                U t=s&~(3ULL<<a|3ULL<<b);
                if(g[i][j]=='#') {
                    if(!x&&!y) nd[t]+=c;
                } else if(!x&&!y) {
                    if(d&&r) nd[t|(1ULL<<a)|(2ULL<<b)]+=c;
                } else if(!x||!y) {
                    U v=x?x:y;
                    if(d) nd[t|(v<<a)]+=c;
                    if(r) nd[t|(v<<b)]+=c;
                } else if(x==1&&y==2) {
                    if(i*m+j==last&&!t) ans+=c;
                } else if(x==2&&y==1) nd[t]+=c;
                else {
                    int k=x==1?b+2:a-2,op=x==1?2:-2,bal=1;
                    for(;0<=k&&k<=m*2;k+=op) {
                        int v=t>>k&3;
                        if(v==x) ++bal;
                        if(v&&v!=x&&!--bal) break;
                    }
                    nd[t^(3ULL<<k)]+=c;
                }
            }
            dp.swap(nd);
        }
        nd.clear();
        for(auto [s,c]:dp) nd[s<<2]+=c;
        dp.swap(nd);
    }
    return ans;
}
