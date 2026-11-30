// 逆元递推
// 优先级 S
// m 是质数，1<=n<m。
long long inv[N];

void init(int n,long long m) {
    inv[1]=1;
    for(int i=2;i<=n;i++) inv[i]=m-(__int128)(m/i)*inv[m%i]%m;
}
