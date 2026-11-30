// 一维前缀和
// 优先级 A
long long pre[N];

void build(int n,const int a[]) {
    pre[0]=0;
    for(int i=1;i<=n;i++) pre[i]=pre[i-1]+a[i];
}

long long query(int l,int r) {
    return pre[r]-pre[l-1];
}
