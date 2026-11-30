// 后缀自动机 SAM
// 优先级 A*
// 适用 固定小写串，统计不同子串，或多次询问某子串出现次数。
// 用法 SAM 对象 build(s) 后 count() 得子串种数，query(t) 得 t 的出现次数。
// 小写拉丁字母。M 至少为 2*|s|+1，build 后可查询出现次数。
class SAM {
    struct Node { int ch[26],fa,len; int cnt; } t[M];
    int tot,las;

    void add(int c) {
        int u=++tot,p=las;
        t[u]={},t[u].len=t[p].len+1,t[u].cnt=1,las=u;
        for(;p&&!t[p].ch[c];p=t[p].fa) t[p].ch[c]=u;
        if(!p) { t[u].fa=1; return; }
        int v=t[p].ch[c];
        if(t[v].len==t[p].len+1) { t[u].fa=v; return; }
        int w=++tot;
        t[w]=t[v],t[w].len=t[p].len+1,t[w].cnt=0;
        t[u].fa=t[v].fa=w;
        for(;p&&t[p].ch[c]==v;p=t[p].fa) t[p].ch[c]=w;
    }

public:
    void build(const string &s) {
        tot=las=1,t[1]={};
        for(char c:s) add(c-'a');
        vector<int> cnt(s.size()+1),q(tot+1);
        for(int i=1;i<=tot;i++) ++cnt[t[i].len];
        for(int i=1;i<(int)cnt.size();i++) cnt[i]+=cnt[i-1];
        for(int i=1;i<=tot;i++) q[cnt[t[i].len]--]=i;
        for(int i=tot;i>1;i--) {
            int u=q[i];
            t[t[u].fa].cnt+=t[u].cnt;
        }
    }

    int query(const string &s) {
        if(s.empty()) return t[1].cnt+1;
        int u=1;
        for(char c:s) if(!(u=t[u].ch[c-'a'])) return 0;
        return t[u].cnt;
    }

    int count() {
        int ans=0;
        for(int u=2;u<=tot;u++) ans+=t[u].len-t[t[u].fa].len;
        return ans;
    }
};
