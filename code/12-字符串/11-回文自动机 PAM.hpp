// 回文自动机 PAM
// 优先级 A*
// 适用 在线追加小写字符，记录不同回文串和最终出现次数。
// 用法 PAM 对象 init 后逐字 add，返回最长回文后缀节点。加完只 solve 一次，再 query(u) 或 size()。
// 小写拉丁字母。不同回文串对应节点 3..tot；M>|s|+2。
class PAM {
    struct Node { int ch[26],fa,len; int cnt; } t[M];
    int a[N],n,tot,las;

    int find(int u) {
        while(a[n-t[u].len-1]!=a[n]) u=t[u].fa;
        return u;
    }

public:
    void init() {
        n=0,a[0]=-1,tot=2,las=1,t[1]=t[2]={};
        t[1].fa=2,t[2].len=-1;
    }

    int add(char c) {
        int x=c-'a';
        a[++n]=x;
        int u=find(las);
        if(!t[u].ch[x]) {
            int v=++tot;
            t[v]={},t[v].len=t[u].len+2;
            t[v].fa=t[v].len==1?1:t[find(t[u].fa)].ch[x];
            t[u].ch[x]=v;
        }
        las=t[u].ch[x],++t[las].cnt;
        return las;
    }

    void solve() {
        for(int i=tot;i>=3;i--) t[t[i].fa].cnt+=t[i].cnt;
    }

    int size() { return tot-2; }
    int query(int u) { return t[u].cnt; } // 全部 add 后调用一次 solve
};
