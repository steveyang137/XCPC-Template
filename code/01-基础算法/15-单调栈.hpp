// 单调栈
// 优先级 A
// pre[i] 是左侧最近的严格更小位置，0 表示不存在。
int pre[N];

void solve(int n,const int a[]) {
    stack<int> st;
    for(int i=1;i<=n;i++) {
        while(!st.empty()&&a[st.top()]>=a[i]) st.pop();
        pre[i]=st.empty()?0:st.top();
        st.push(i);
    }
}
