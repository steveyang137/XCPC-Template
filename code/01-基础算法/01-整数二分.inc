// 整数二分
// 优先级 A
// a[1..n] 非降。找第一个 >= x 的位置。
int l=0,r=n+1;
while(r-l>1) {
    int mid=(((r-l)>>1)+l);
    if(a[mid]>=x) r=mid;
    else l=mid;
}
int first=r; // n+1 表示不存在

// 找最后一个 <= x 的位置。
l=0,r=n+1;
while(r-l>1) {
    int mid=(((r-l)>>1)+l);
    if(a[mid]<=x) l=mid;
    else r=mid;
}
int last=l; // 0 表示不存在
