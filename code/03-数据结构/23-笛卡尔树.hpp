// 笛卡尔树
// 优先级 B*
// 小根笛卡尔树，中序顺序为 1..n。相等时位置较小者为祖先。
int ls[N],rs[N],st[N];

int build(int n,const int a[]) {
    int top=0;
    for(int i=1;i<=n;i++) {
        ls[i]=rs[i]=0;
        while(top&&a[st[top]]>a[i]) ls[i]=st[top--];
        if(top) rs[st[top]]=i;
        st[++top]=i;
    }
    return top?st[1]:0;
}
