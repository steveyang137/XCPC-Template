// 归并排序求逆序对
// 优先级 A
int tmp[N];

// 计数后 a[l..r] 变为升序。
long long solve(int a[],int l,int r) {
    if(l>=r) return 0;
    int mid=l+(r-l)/2,i=l,j=mid+1,k=l;
    long long ans=solve(a,l,mid)+solve(a,mid+1,r);
    while(i<=mid&&j<=r) {
        if(a[i]<=a[j]) tmp[k++]=a[i++];
        else tmp[k++]=a[j++],ans+=mid-i+1;
    }
    while(i<=mid) tmp[k++]=a[i++];
    while(j<=r) tmp[k++]=a[j++];
    copy(tmp+l,tmp+r+1,a+l);
    return ans;
}
