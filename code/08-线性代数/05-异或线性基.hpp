// 异或线性基
// 优先级 S
// 用无符号数比较，包含最高位。插入和最大值查询各 O(64)。
class Basis {
    using U=unsigned long long;
    U a[64];

public:
    void init() { fill(a,a+64,0); }

    bool add(U x) {
        for(int i=63;i>=0;i--) if(x>>i&1) {
            if(!a[i]) { a[i]=x; return 1; }
            x^=a[i];
        }
        return 0;
    }

    U query(U x=0) {
        for(int i=63;i>=0;i--) x=max(x,x^a[i]);
        return x;
    }

    bool has(U x) {
        for(int i=63;i>=0;i--) if(x>>i&1) x^=a[i];
        return !x;
    }
};
