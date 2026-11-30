// 一维前缀和
// 优先级 A
int pre[N];

void build(int n,const int a[]) {
    pre[0]=0;
    for(int i=1;i<=n;i++) pre[i]=pre[i-1]+a[i];
}

int query(int l,int r) {
    return pre[r]-pre[l-1];
}
