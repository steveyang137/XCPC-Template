// 圆方树
// 优先级 S
// 外部提供点双列表 bcc，圆点为 1..n，方点从 n+1 开始。
vector<int> tr[N+M];
int tot;

void build(int n,const vector<vector<int> > &bcc) {
    int m=n+bcc.size();
    for(int i=1;i<=m;i++) tr[i].clear();
    tot=n;
    for(const auto &a:bcc) {
        if(a.size()<2) continue;
        ++tot;
        for(int u:a) tr[u].push_back(tot),tr[tot].push_back(u);
    }
}
