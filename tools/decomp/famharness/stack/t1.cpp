struct Q { float x, y, z, w; };
extern "C" void use(Q*);
extern "C" void use2(Q*, Q*);
extern "C" int c(int);
void seq() { Q a; use(&a); Q b; use(&b); }
void branches(int k) { if (c(k)) { Q a; use(&a); } else if (c(k + 1)) { Q b; use(&b); } }
void loop2(int n) { for (int i = 0; i < n; i++) { if (c(i)) { Q a; use(&a); } else if (c(i + 1)) { Q b; use(&b); } } }
void loop3(int n) { for (int i = 0; i < n; i++) { if (c(i)) { Q r; Q a; use2(&a, &r); } else if (c(i + 1)) { Q r; Q b; use2(&b, &r); } } }
