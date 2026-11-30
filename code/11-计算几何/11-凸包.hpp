// 凸包
// 优先级 S
// 共用 P、cross。返回逆时针凸包，不保留边上的中间共线点。
vector<P> hull(vector<P> a) {
    sort(a.begin(),a.end()),a.erase(unique(a.begin(),a.end()),a.end());
    if(a.size()<2) return a;
    vector<P> st;
    for(P p:a) {
        while(st.size()>1&&cross(st[st.size()-2],st.back(),p)<=0) st.pop_back();
        st.push_back(p);
    }
    int k=st.size();
    for(int i=(int)a.size()-2;i>=0;i--) {
        while((int)st.size()>k&&cross(st[st.size()-2],st.back(),a[i])<=0) st.pop_back();
        st.push_back(a[i]);
    }
    st.pop_back();
    return st;
}
