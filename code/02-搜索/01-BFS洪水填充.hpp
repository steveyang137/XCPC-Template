// BFS洪水填充
// 优先级 A
// g、vis 为 1-based 网格，N、M 为容量。统计起点所在连通块。
char g[N][M];
bool vis[N][M];
const int dx[]={0,1,0,-1},dy[]={1,0,-1,0};

int bfs(int n,int m,int x,int y) {
    if(x<1||x>n||y<1||y>m||g[x][y]=='#'||vis[x][y]) return 0;
    queue<array<int,2> > q;
    q.push({x,y}),vis[x][y]=1;
    int ans=0;
    while(!q.empty()) {
        auto [u,v]=q.front();
        q.pop(),++ans;
        for(int i=0;i<4;i++) {
            int a=u+dx[i],b=v+dy[i];
            if(a<1||a>n||b<1||b>m||g[a][b]=='#'||vis[a][b]) continue;
            vis[a][b]=1,q.push({a,b});
        }
    }
    return ans;
}
