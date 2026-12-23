// MIT licence. facts.cpp args.txt file.cpp: declarations (F), calls with their argument types (C), classes (R), globals (V) and pointer casts (K) of a unit, one per line (libclang C API, prototypes by hand).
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
unsigned clang_isExpression(int);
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
static int walk(CXCursor c, CXCursor parent, void* ctx);
static std::set<std::string> gSeen;
static void fdecl(CXCursor c) {
    bool def = clang_isCursorDefinition(c);
    std::string l = loc(c);
    printf("F\t%s\t%s\t%d\t%s\t%s", S(clang_Cursor_getMangling(c)).c_str(), qual(c).c_str(), def, l.c_str(), tdesc(clang_getCursorResultType(c)).c_str());
    int n = clang_Cursor_getNumArguments(c);
    printf("\t%d", c.kind == 21 || c.kind == 24 || c.kind == 25 ? !clang_CXXMethod_isStatic(c) : 0);
    for (int i = 0; i < n; i++) printf("\t%s", tdesc(clang_getCursorType(clang_Cursor_getArgument(c, i))).c_str());
    printf("\n");
}
static void record(CXCursor c) {
    if (!clang_isCursorDefinition(c)) return;
    CXType t = clang_getCursorType(c);
    struct D { std::string f, v, b; } d;
    clang_visitChildren(c, [](CXCursor k, CXCursor, void* p) {
        D* d = (D*)p;
        if (k.kind == 6) d->f += S(clang_getCursorSpelling(k)) + ":" + std::to_string(clang_Cursor_getOffsetOfField(k)) + ":" + S(clang_getTypeSpelling(clang_getCanonicalType(clang_getCursorType(k)))) + ";";
        else if ((k.kind == 21 || k.kind == 25) && clang_CXXMethod_isVirtual(k)) {
            CXCursor* ov = 0; unsigned no = 0; clang_getOverriddenCursors(k, &ov, &no);
            d->v += S(clang_getCursorSpelling(k)) + (no ? "^" : "") + "@" + S(clang_getTypeSpelling(clang_getCanonicalType(clang_getCursorType(k)))) + ";";
        } else if (k.kind == 44) d->b += S(clang_getTypeSpelling(clang_getCanonicalType(clang_getCursorType(k)))) + ";";
        return 1; }, &d);
    printf("R\t%s\t%s\t%lld\t%s\t%s\t%s\n", qual(c).c_str(), loc(c).c_str(), clang_Type_getSizeOf(t), d.b.c_str(), d.v.c_str(), d.f.c_str());
}
static int walk(CXCursor c, CXCursor parent, void* ctx) {
    int k = c.kind;
    if (parent.kind == 350) {
        CXFile f = 0; clang_getExpansionLocation(clang_getCursorLocation(c), &f, 0, 0, 0);
        std::string n = f ? S(clang_getFileName(f)) : "";
        if (n.find(gRoot) == std::string::npos || n.find("/libs/") != std::string::npos) return 1;
    }
    std::string save = gFn;
    if (k == 8 || k == 21 || k == 24 || k == 25 || k == 26) { fdecl(c); if (!clang_isCursorDefinition(c)) return 1; gFn = S(clang_Cursor_getMangling(c)) + " " + qual(c); }
    else if (k == 2 || k == 3 || k == 4 || k == 31 || k == 32) record(c);
    else if (k == 9 && gFn.empty()) printf("V\t%s\t%d\t%s\t%s\n", qual(c).c_str(), clang_isCursorDefinition(c), loc(c).c_str(), tdesc(clang_getCursorType(c)).c_str());
    else if (k == 103) {
        CXCursor r = clang_getCursorReferenced(c);
        int n = clang_Cursor_getNumArguments(c);
        if (!clang_Cursor_isNull(r) && r.kind) {
            printf("C\t%s\t%s\t%s\t%s\t%s", gFn.c_str(), S(clang_Cursor_getMangling(r)).c_str(), qual(r).c_str(), loc(c).c_str(), tdesc(clang_getCursorResultType(r)).c_str());
            printf("\t%d", (r.kind == 21 || r.kind == 24 || r.kind == 25) ? !clang_CXXMethod_isStatic(r) : 0);
            // implicit object
            for (int i = 0; i < n; i++) printf("\t%s", argdesc(clang_Cursor_getArgument(c, i)).c_str());
            printf("\n");
        }
    } else if (k == 117 || k == 126) {
        CXType to = clang_getCanonicalType(clang_getCursorType(c));
        CXCursor e = child1(c, true);
        if (e.kind && isPtr(to)) {
            while (isCast(e.kind)) { CXCursor n = child1(e, true); if (!n.kind) break; e = n; }
            printf("K\t%s\t%s\t%s\t%s\n", gFn.c_str(), loc(c).c_str(), tdesc(to).c_str(), argdesc(e).c_str());
        }
    }
    clang_visitChildren(c, walk, ctx);
    gFn = save;
    return 1;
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
