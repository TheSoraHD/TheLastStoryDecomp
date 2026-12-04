struct Q { float x, y, z, w; Q() {} Q(const Q& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
struct V { float x, y, z; };
extern "C" void use(Q*);
extern "C" void mk(Q*, const V*, float);
extern "C" int c(int);
inline Q Make(float f) { Q q; V v = {1, 0, 0}; mk(&q, &v, f); return q; }
inline void Branch1(float f) { Q a = Make(f); use(&a); }
void inl1(int n) { for (int i = 0; i < n; i++) { if (c(i)) { Branch1(1.0f); } else if (c(i + 1)) { Q b = Make(2.0f); use(&b); } } }
void inl2(int n) { for (int i = 0; i < n; i++) { if (c(i)) { Q a = Make(1.0f); use(&a); } else if (c(i + 1)) { Branch1(2.0f); } } }
