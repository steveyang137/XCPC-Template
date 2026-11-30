// 一维差分
// 优先级 A
// d 至少开到 n+1；还原前可多次修改。
int d[N];

void init(int n,const int a[]) {
    d[n+1]=0;
    for(int i=1;i<=n;i++) d[i]=(int)a[i]-(i>1?a[i-1]:0);
}

void add(int l,int r,int x) {
    d[l]+=x;
    d[r+1]-=x;
}

void build(int n,int a[]) {
    a[0]=0;
    for(int i=1;i<=n;i++) a[i]=a[i-1]+d[i];
}
