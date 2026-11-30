// SOS DP（高维前缀和）
// 优先级 S*
// a[mask] 原地变为所有子集的和。逆变换将 += 换成 -=。
void sos(int n,long long a[]) {
    int m=1LL<<n;
    for(int i=0;i<n;i++)
        for(int s=0;s<m;s++) if(s>>i&1) a[s]+=a[s^(1LL<<i)];
}
