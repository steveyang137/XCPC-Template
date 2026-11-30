// 可合并堆
// 优先级 A*
// 适用 反复合并若干独立小根堆，并取出堆的最小值。
// 用法 init 后用 add(x) 得单点堆。merge 和 pop 都要保存返回的新根，非空根可用 top 查询。
// 小根左偏树。merge 后旧根归属同一堆，调用者只保留新根。
class Heap {
    struct Node { int ls,rs,d,x; } t[N];
    int tot;

public:
    void init() { tot=0,t[0]={0,0,-1,0}; }

    int add(int x) {
        t[++tot]={0,0,0,x};
        return tot;
    }

    int merge(int u,int v) {
        if(!u||!v) return u?u:v;
        if(t[u].x>t[v].x) swap(u,v);
        auto &[l,r,d,x]=t[u];
        r=merge(r,v);
        if(t[l].d<t[r].d) swap(l,r);
        d=t[r].d+1;
        return u;
    }

    int top(int u) { return t[u].x; }

    int pop(int u) { return merge(t[u].ls,t[u].rs); }
};
