// MIT licence. intdiv.cpp args.txt file.cpp: integer divisions and modulos by a variable (0 gives garbage on the Wii and SIGFPE on x86).
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <string>
#include <vector>
#include <set>
#include <fstream>
extern "C" {
typedef void* CXIndex; typedef void* CXTU; typedef void* CXFile;
struct CXString { const void* data; unsigned f; };
struct CXCursor { int kind; int xdata; const void* data[3]; };
struct CXType { int kind; void* data[2]; };
struct CXLoc { const void* p[2]; unsigned i; };
typedef int (*Visitor)(CXCursor, CXCursor, void*);
typedef int (*FVisitor)(CXCursor, void*);
CXIndex clang_createIndex(int, int);
int clang_parseTranslationUnit2(CXIndex, const char*, const char* const*, int, void*, unsigned, unsigned, CXTU*);
CXCursor clang_getTranslationUnitCursor(CXTU);
unsigned clang_visitChildren(CXCursor, Visitor, void*);
unsigned clang_Type_visitFields(CXType, FVisitor, void*);
const char* clang_getCString(CXString); void clang_disposeString(CXString);
CXString clang_getCursorSpelling(CXCursor); CXString clang_Cursor_getMangling(CXCursor);
CXString clang_getTypeSpelling(CXType);
CXType clang_getCursorType(CXCursor); CXType clang_getCanonicalType(CXType); CXType clang_getPointeeType(CXType);
CXType clang_getCursorResultType(CXCursor); CXType clang_getArrayElementType(CXType);
long long clang_Type_getSizeOf(CXType); long long clang_Cursor_getOffsetOfField(CXCursor);
int clang_Cursor_getNumArguments(CXCursor); CXCursor clang_Cursor_getArgument(CXCursor, unsigned);
CXCursor clang_getCursorReferenced(CXCursor); CXCursor clang_getCanonicalCursor(CXCursor);
CXCursor clang_getCursorSemanticParent(CXCursor); int clang_Cursor_isNull(CXCursor);
CXCursor clang_getTypeDeclaration(CXType); CXCursor clang_getCursorDefinition(CXCursor);
unsigned clang_isCursorDefinition(CXCursor);
CXLoc clang_getCursorLocation(CXCursor);
void clang_getExpansionLocation(CXLoc, CXFile*, unsigned*, unsigned*, unsigned*);
CXString clang_getFileName(CXFile);
int clang_getCursorUnaryOperatorKind(CXCursor);
unsigned clang_CXXMethod_isVirtual(CXCursor); unsigned clang_CXXMethod_isStatic(CXCursor);
unsigned clang_isExpression(int); unsigned clang_CXXMethod_isConst(CXCursor); int clang_getCursorBinaryOperatorKind(CXCursor);
int clang_getCursorLinkage(CXCursor);
int clang_getCursorLanguage(CXCursor);
void clang_getOverriddenCursors(CXCursor, CXCursor**, unsigned*);
}
static std::string S(CXString s) { const char* c = clang_getCString(s); std::string r = c ? c : ""; clang_disposeString(s); for (char& ch : r) if (ch == '\t' || ch == '\n') ch = ' '; return r; }
static std::string gRoot = getenv("ASTROOT") ? getenv("ASTROOT") : "/src/";
static std::string loc(CXCursor c) {
    CXFile f = 0; unsigned l = 0; clang_getExpansionLocation(clang_getCursorLocation(c), &f, &l, 0, 0);
    std::string n = f ? S(clang_getFileName(f)) : "";
    size_t p = n.find(gRoot); if (p != std::string::npos) n = n.substr(p + gRoot.size());
    return n + ":" + std::to_string(l);
}
static bool isPtr(CXType t) { return t.kind == 101 || t.kind == 103 || t.kind == 104; }
static std::string qual(CXCursor c) {
    std::string r = S(clang_getCursorSpelling(c));
    CXCursor p = clang_getCursorSemanticParent(c);
    while (!clang_Cursor_isNull(p) && (p.kind == 2 || p.kind == 4 || p.kind == 3 || p.kind == 22 || p.kind == 31 || p.kind == 32)) {
        r = S(clang_getCursorSpelling(p)) + "::" + r; p = clang_getCursorSemanticParent(p);
    }
    return r;
}
static std::string tdesc(CXType t) {  // canonical spelling | size | pointee size
    CXType c = clang_getCanonicalType(t);
    long long ps = -1;
    if (isPtr(c)) ps = clang_Type_getSizeOf(clang_getCanonicalType(clang_getPointeeType(c)));
    return S(clang_getTypeSpelling(c)) + "|" + std::to_string(clang_Type_getSizeOf(c)) + "|" + std::to_string(ps);
}
static CXCursor child1(CXCursor c, bool last) {
    struct D { CXCursor r; bool got, last; } d; d.got = false; d.last = last;
    memset(&d.r, 0, sizeof d.r);
    clang_visitChildren(c, [](CXCursor k, CXCursor, void* p) { D* d = (D*)p; if (!clang_isExpression(k.kind)) return 1; if (!d->got || d->last) d->r = k; d->got = true; return d->last ? 1 : 0; }, &d);
    if (!d.got) d.r.kind = 0;
    return d.r;
}
static bool isCast(int k) { return k == 100 || k == 111 || k == 117 || (k >= 124 && k <= 128); }
// base object below parentheses, casts, & : description
static std::string argdesc(CXCursor a) {
    CXCursor c = a; bool addr = false, cast = false;
    std::string inner;
    for (int i = 0; i < 20; i++) {
        if (isCast(c.kind)) {
            if (c.kind != 100 && c.kind != 111) cast = true;
            CXCursor n = child1(c, true); if (n.kind == 0) break; c = n; continue;
        }
        if (c.kind == 112 && clang_getCursorUnaryOperatorKind(c) == 5 && !addr) { addr = true; CXCursor n = child1(c, true); if (n.kind == 0) break; c = n; continue; }
        break;
    }
    CXType t = clang_getCanonicalType(clang_getCursorType(c));
    std::string k = "expr";
    CXCursor r = clang_getCursorReferenced(c);
    if (c.kind == 101) { k = r.kind == 9 ? (clang_getCursorLinkage(r) <= 1 ? "local" : "global") : r.kind == 10 ? "param" : "ref"; }
    else if (c.kind == 102) k = "member";
    else if (c.kind == 103) k = "call";
    else if (c.kind == 113) k = "elem";
    else if (c.kind == 106) k = "int";
    std::string n = S(clang_getCursorSpelling(c));
    return std::string(addr ? "&" : "") + (cast ? "(c)" : "") + "|" + k + "|" + n + "|" + tdesc(t);
}

static std::string gFn;
struct Eff { std::set<std::string> calls; bool mut; };
static int effv(CXCursor c, CXCursor, void* p) {
    Eff* e = (Eff*)p;
    if (c.kind == 103) { CXCursor r = clang_getCursorReferenced(c); if (!clang_Cursor_isNull(r) && r.kind) { int cst = 0; if (r.kind == 21) { cst = clang_CXXMethod_isConst(r); } if (r.kind != 24 && !cst) e->calls.insert(qual(r)); } }
    if (c.kind == 112) { int o = clang_getCursorUnaryOperatorKind(c); if (o >= 1 && o <= 4) e->mut = true; }
    if (c.kind == 115 ) e->mut = true;
    clang_visitChildren(c, effv, p); return 1;
}
static std::string effs(CXCursor c) { Eff e; e.mut = false; CXCursor d = c; effv(c, c, &e); std::string s = e.mut ? "MUT," : ""; for (auto& x : e.calls) s += x + ","; return s; }

static int walk(CXCursor c, CXCursor parent, void* ctx) {
    int k = c.kind;
    if (parent.kind == 350) { CXFile f = 0; clang_getExpansionLocation(clang_getCursorLocation(c), &f, 0, 0, 0); std::string n = f ? S(clang_getFileName(f)) : "";
        if (n.find(gRoot) == std::string::npos || n.find("/libs/") != std::string::npos) return 1; }
    std::string save = gFn;
    if (k == 8 || k == 21 || k == 24 || k == 25 || k == 26) { if (!clang_isCursorDefinition(c)) return 1; gFn = qual(c); }
    if (k == 114 || k == 115) {
        int o = clang_getCursorBinaryOperatorKind(c); CXType t = clang_getCanonicalType(clang_getCursorType(c));
        if ((o == 4 || o == 5 || o == 24 || o == 25) && t.kind < 21) {
            CXCursor e = child1(c, true); while (e.kind && isCast(e.kind)) { CXCursor n = child1(e, true); if (!n.kind) break; e = n; }
            if (e.kind != 106 && e.kind != 136) printf("Z\t%s\t%s\t%d\n", gFn.c_str(), loc(c).c_str(), e.kind);
        }
    }
    clang_visitChildren(c, walk, ctx); gFn = save; return 1;
}
int main(int argc, char** argv) {  // dump args.txt file.cpp
    std::vector<std::string> a; std::ifstream f(argv[1]); std::string l;
    while (std::getline(f, l)) if (!l.empty()) a.push_back(l);
    std::vector<const char*> v; for (auto& s : a) v.push_back(s.c_str());
    CXIndex ix = clang_createIndex(0, 0); CXTU tu = 0;
    int r = clang_parseTranslationUnit2(ix, argv[2], v.data(), v.size(), 0, 0, 0, &tu);
    if (r || !tu) { fprintf(stderr, "%s: parse error %d\n", argv[2], r); return 1; }
    clang_visitChildren(clang_getTranslationUnitCursor(tu), walk, 0);
}
