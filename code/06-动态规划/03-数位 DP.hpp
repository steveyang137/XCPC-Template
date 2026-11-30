// 数位 DP
// 优先级 S
// 统计 [0,x] 中不含数字 4 且不含连续 62 的数。
class DigitDP {
    int dp[20][2];
    vector<int> a;

    int dfs(int p,bool pre,bool lim) {
        if(p<0) return 1;
        int &v=dp[p][pre];
        if(!lim&&v!=-1) return v;
        int up=lim?a[p]:9;
        int ans=0;
        for(int d=0;d<=up;d++)
            if(d!=4&&!(pre&&d==2)) ans+=dfs(p-1,d==6,lim&&d==up);
        if(!lim) v=ans;
        return ans;
    }

public:
    int solve(int x) {
        if(x<0) return 0;
        a.clear();
        while(x) a.push_back(x%10),x/=10;
        for(auto &v:dp) v[0]=v[1]=-1;
        return dfs((int)a.size()-1,0,1);
    }
};
// [l,r] 的数量为 solve(r)-solve(l-1)。
