// Splay
// 优先级 B*
// 适用 支持插入、删除和第 k 小的多重集合，操作后把访问点旋至根。
// 用法 init 后调用 add(x)、erase(x)、kth(k)。erase 只删一个，kth 的 k 从 1 开始。
// 可重复集合。节点池按不同值的累计插入次数预留空间。
class Splay {
    struct Node { int ch[2],fa,x,tot,siz; } t[N];
    int root,tot;

    void pushup(int u) { t[u].siz=t[t[u].ch[0]].siz+t[t[u].ch[1]].siz+t[u].tot; }

    void rotate(int x) {
        int y=t[x].fa,z=t[y].fa,k=t[y].ch[1]==x,w=t[x].ch[k^1];
        if(z) t[z].ch[t[z].ch[1]==y]=x;
        t[x].fa=z,t[x].ch[k^1]=y,t[y].fa=x,t[y].ch[k]=w;
        if(w) t[w].fa=y;
        pushup(y),pushup(x);
    }

    void splay(int x) {
        for(int y;(y=t[x].fa);rotate(x)) {
            int z=t[y].fa;
            if(z) rotate((t[y].ch[1]==x)==(t[z].ch[1]==y)?y:x);
        }
        root=x;
    }

    int find(int x) {
        int u=root,p=0;
        while(u&&t[u].x!=x) p=u,u=t[u].ch[x>t[u].x];
        if(u||p) splay(u?u:p);
        return u;
    }

public:
    void init() { root=tot=0,t[0]={}; }

    void add(int x) {
        if(find(x)) { ++t[root].tot,pushup(root); return; }
        int u=++tot;
        t[u]={{0,0},0,x,1,1};
        if(root) {
            int k=x>t[root].x,w=t[root].ch[k];
            t[u].ch[k]=w,t[u].ch[k^1]=root,t[root].ch[k]=0;
            if(w) t[w].fa=u;
            t[root].fa=u,pushup(root);
        }
        root=u,pushup(root);
    }

    bool erase(int x) {
        if(!find(x)) return 0;
        if(t[root].tot>1) { --t[root].tot,pushup(root); return 1; }
        int u=t[root].ch[0],v=t[root].ch[1];
        if(v) t[v].fa=0;
        if(!u) { root=v; return 1; }
        t[u].fa=0;
        while(t[u].ch[1]) u=t[u].ch[1];
        splay(u),t[u].ch[1]=v;
        if(v) t[v].fa=u;
        pushup(u);
        return 1;
    }

    int kth(int k) {
        int u=root;
        while(u) {
            int s=t[t[u].ch[0]].siz;
            if(k<=s) u=t[u].ch[0];
            else if(k>s+t[u].tot) k-=s+t[u].tot,u=t[u].ch[1];
            else { splay(u); return t[u].x; }
        }
        throw out_of_range("kth");
    }
};
