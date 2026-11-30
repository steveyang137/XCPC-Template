// 狄利克雷卷积
// 优先级 A*
// 适用 两个算术函数合并时，每一项按乘积下标累积因子贡献。
// 用法 填好 f、g 在 1..n 的值，solve(n,f,g,h) 写 h[1..n]，h 与输入数组分开。
// h=f*g，h[n]=sum_{d|n} f[d]*g[n/d]。值及中间和须可表示。
void solve(int n,const int f[],const int g[],int h[]) {
    fill(h+1,h+n+1,0);
    for(int i=1;i<=n;i++) for(int j=1;j<=n/i;j++) h[i*j]+=f[i]*g[j];
}
