// 离散化
// 优先级 S
int b[N],cnt;

void init(int n,const int a[]) {
    copy(a+1,a+n+1,b+1);
    sort(b+1,b+n+1);
    cnt=unique(b+1,b+n+1)-b-1;
}

int get(int x) {
    return lower_bound(b+1,b+cnt+1,x)-b;
}
