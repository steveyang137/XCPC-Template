// 树状数组上二分
// 优先级 S
// 元素非负。外部维护 n、树状数组 t；返回首个前缀和 >= k 的下标。
int kth(int n,const long long t[],long long k) {
    int x=0,d=1;
    while(d<=n/2) d*=2;
    for(;d;d>>=1)
        if(x+d<=n&&t[x+d]<k) x+=d,k-=t[x];
    return x+1; // 不存在则为 n+1
}
