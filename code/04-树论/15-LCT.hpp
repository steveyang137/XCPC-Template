// LCT
// 优先级 B*
// 适用 图始终为森林，在线连边、删边以及查询路径异或。
// 用法 init(n) 后 modify 设点权，用 link、cut 改边。query(x,y) 前确保 find(x)==find(y)。
// 动态森林，支持连边、删边、单点赋值、路径异或。
class LCT {
    struct Node { int ch[2],fa,v,sum; bool rev; } t[N];
    int st[N];

    bool root(int x) {
        int p=t[x].fa;
        return t[p].ch[0]!=x&&t[p].ch[1]!=x;
    }

    void reverse(int x) { if(x) swap(t[x].ch[0],t[x].ch[1]),t[x].rev^=1; }

    void pushdown(int x) {
        if(t[x].rev) reverse(t[x].ch[0]),reverse(t[x].ch[1]),t[x].rev=0;
    }

    void pushup(int x) { t[x].sum=t[x].v^t[t[x].ch[0]].sum^t[t[x].ch[1]].sum; }

    void rotate(int x) {
        int y=t[x].fa,z=t[y].fa,k=t[y].ch[1]==x,w=t[x].ch[k^1];
        if(!root(y)) t[z].ch[t[z].ch[1]==y]=x;
        t[x].fa=z,t[x].ch[k^1]=y,t[y].fa=x,t[y].ch[k]=w;
        if(w) t[w].fa=y;
        pushup(y),pushup(x);
    }

    void splay(int x) {
        int top=0,u=x;
        st[++top]=u;
        while(!root(u)) u=t[u].fa,st[++top]=u;
        while(top) pushdown(st[top--]);
        for(int y;!root(x);rotate(x)) {
            y=t[x].fa;
            if(!root(y)) rotate((t[y].ch[1]==x)==(t[t[y].fa].ch[1]==y)?y:x);
        }
    }

    void access(int x) {
        for(int v=0,u=x;u;v=u,u=t[u].fa) {
            splay(u),t[u].ch[1]=v,pushup(u);
        }
        splay(x);
    }

    void makeroot(int x) { access(x),reverse(x); }

public:
    void init(int n) { fill(t,t+n+1,Node{}); }

    void modify(int x,int v) { access(x),t[x].v=v,pushup(x); }

    int find(int x) {
        access(x),pushdown(x);
        while(t[x].ch[0]) x=t[x].ch[0],pushdown(x);
        splay(x);
        return x;
    }

    bool link(int x,int y) {
        makeroot(x);
        if(find(y)==x) return 0;
        t[x].fa=y;
        return 1;
    }

    bool cut(int x,int y) {
        makeroot(x),access(y);
        if(t[y].ch[0]!=x||t[x].ch[1]) return 0;
        t[y].ch[0]=t[x].fa=0,pushup(y);
        return 1;
    }

    int query(int x,int y) { // 调用前保证连通
        makeroot(x),access(y);
        return t[y].sum;
    }
};
