// 线性筛
// 优先级 S
// lp[i] 为最小质因子，同时维护 phi、mu。
vector<int> pri;
int lp[N],phi[N],mu[N];

void pre(int n) {
    pri.clear();
    fill(lp+1,lp+n+1,0);
    phi[1]=mu[1]=1;
    for(int i=2;i<=n;i++) {
        if(!lp[i]) pri.push_back(i),lp[i]=i,phi[i]=i-1,mu[i]=-1;
        for(int p:pri) {
            if(p>n/i) break;
            int t=i*p;
            lp[t]=p;
            if(i%p==0) {
                phi[t]=phi[i]*p,mu[t]=0;
                break;
            }
            phi[t]=phi[i]*(p-1),mu[t]=-mu[i];
        }
    }
}
