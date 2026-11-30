// SOS DP（高维前缀和）
// 优先级 S*
// 适用 状态用位掩码表示，要对每个掩码聚合它的所有子集。
// 用法 把初值填到 a[0..2^n-1]，sos(n,a) 原地求子集和；超集和需改更新方向。
// a[mask] 原地变为所有子集的和。逆变换将 += 换成 -=。
void sos(int n,int a[]) {
    int m=1LL<<n;
    for(int i=0;i<n;i++)
        for(int s=0;s<m;s++) if(s>>i&1) a[s]+=a[s^(1LL<<i)];
}
