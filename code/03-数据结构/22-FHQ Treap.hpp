// FHQ Treap
// 优先级 S*
// 适用 带重复的有序集合，需要插入、删一个、排名和第 k 小。
// 用法 init 后用 add、erase、rank、kth。rank(x) 为严格小于 x 的个数加一，kth 从 1 开始。
// 可重复集合。节点池按插入次数开空间，k 从 1 开始。
class Treap {
    struct Node { int ls,rs,x,siz; uint32_t rnd; } t[N];
    int root,tot;
    mt19937 rng{712367};

    void pushup(int p) { t[p].siz=t[t[p].ls].siz+t[t[p].rs].siz+1; }

    void split(int p,int x,int &u,int &v,bool eq=1) {
        if(!p) { u=v=0; return; }
        if(t[p].x<x||(eq&&t[p].x==x)) {
            u=p,split(t[p].rs,x,t[p].rs,v,eq);
        } else v=p,split(t[p].ls,x,u,t[p].ls,eq);
        pushup(p);
    }

    int merge(int u,int v) {
        if(!u||!v) return u?u:v;
        if(t[u].rnd<t[v].rnd) {
            t[u].rs=merge(t[u].rs,v),pushup(u);
            return u;
        }
        t[v].ls=merge(u,t[v].ls),pushup(v);
        return v;
    }

public:
    void init() { root=tot=0,t[0]={}; }

    void add(int x) {
        int u,v;
        split(root,x,u,v);
        t[++tot]={0,0,x,1,(uint32_t)rng()};
        root=merge(merge(u,tot),v);
    }

    bool erase(int x) {
        int u,v,w;
        split(root,x,u,w),split(u,x,u,v,0);
        bool ok=v;
        if(v) v=merge(t[v].ls,t[v].rs);
        root=merge(merge(u,v),w);
        return ok;
    }

    int rank(int x) {
        int u,v;
        split(root,x,u,v,0);
        int ans=t[u].siz+1;
        root=merge(u,v);
        return ans;
    }

    int kth(int k) {
        int u=root;
        while(u) {
            int s=t[t[u].ls].siz;
            if(k==s+1) return t[u].x;
            if(k<=s) u=t[u].ls;
            else k-=s+1,u=t[u].rs;
        }
        throw out_of_range("kth");
    }
};
