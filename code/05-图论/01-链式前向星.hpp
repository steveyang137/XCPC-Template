// 链式前向星
// 优先级 S
// M 为有向边容量，无向边调用两次 add。
int head[N],to[M],nxt[M],w[M],cnt;

void init(int n) { cnt=0,fill(head+1,head+n+1,0); }

void add(int u,int v,int x) {
    to[++cnt]=v,w[cnt]=x,nxt[cnt]=head[u],head[u]=cnt;
}

// for(int i=head[u];i;i=nxt[i]) 访问 to[i]、w[i]。
