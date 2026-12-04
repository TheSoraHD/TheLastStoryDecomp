struct Q { float x, y, z, w; Q() {} Q(const Q& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
struct V { float x, y, z; };
extern "C" void use(Q*);
extern "C" void use2(Q*, Q*);
extern "C" void mk(Q*, const V*, float);
extern "C" int c(int);
inline Q Make(float f) { Q q; V v = {1, 0, 0}; mk(&q, &v, f); return q; }
void tmpfirst(int n) { for (int i = 0; i < n; i++) { if (c(i)) { Q a = Make(1.0f); use(&a); } else if (c(i + 1)) { Q b = Make(2.0f); use(&b); } } }
void outer(int n) { Q b; for (int i = 0; i < n; i++) { if (c(i)) { Q a = Make(1.0f); use(&a); } else if (c(i + 1)) { b = Make(2.0f); use(&b); } } }
void nested(int n) { for (int i = 0; i < n; i++) { if (c(i)) { { Q a = Make(1.0f); use(&a); } } else if (c(i + 1)) { Q b = Make(2.0f); use(&b); } } }
void sizes(int n) { for (int i = 0; i < n; i++) { if (c(i)) { V a; use((Q*)&a); } else if (c(i + 1)) { Q b; use(&b); } } }
void sizes2(int n) { for (int i = 0; i < n; i++) { if (c(i)) { Q a; use(&a); } else if (c(i + 1)) { V b; use((Q*)&b); } } }
void plain(int n) { for (int i = 0; i < n; i++) { if (c(i)) { Q a; use(&a); } else if (c(i + 1)) { Q b; use(&b); } } }
