// 三维几何
// 优先级 B
struct P3 {
    long double x,y,z;
    P3 operator+(P3 b)const { return {x+b.x,y+b.y,z+b.z}; }
    P3 operator-(P3 b)const { return {x-b.x,y-b.y,z-b.z}; }
    P3 operator*(long double k)const { return {x*k,y*k,z*k}; }
};

long double dot(P3 a,P3 b) { return a.x*b.x+a.y*b.y+a.z*b.z; }

P3 cross(P3 a,P3 b) {
    return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};
}

long double norm(P3 a) { return sqrtl(dot(a,a)); }

long double volume(P3 a,P3 b,P3 c,P3 d) {
    return fabsl(dot(cross(b-a,c-a),d-a))/6;
}

// 平面过 a，法向量 n 非零。
long double dis(P3 p,P3 a,P3 n) {
    return fabsl(dot(p-a,n))/norm(n);
}
