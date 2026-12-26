// atn::Loader: path resolution (language suffix, override directory, data/<kind>/ prefix from the
// extension), creation of the loader, update of the pending loads, cache purge, loading screen and
// the archives opened at boot. Other methods: atn/LoadManager_unk.cpp and atn/FileSystem_unk.cpp.
#include "atn/D2A_Task.h"
#include "atn/GraphicsDevice.h"
#include "atn/D2A_Data.h"
#include "atn/NandManager.h"
#include "atn/LoadManager.h"
#include "atn/MemoryManager.h"
#include "atn/LH_Binary.h"
#include "atn/PfsArchive_unk.h"
#include "atn/FileList.h"
#include "std/string_members.h"
#include <string.h>

extern "C" char* strstr(const char* s, const char* sub);
extern "C" atn::D2A_Task* fn_801F3FF8(atn::Task* parent, const char* path, int loop); // inferred: d2anime task
extern "C" char* strncpy(char* dst, const char* src, unsigned long n);
extern "C" char* strcpy(char* dst, const char* src);
extern "C" int strcmp(const char* a, const char* b);
extern "C" int sprintf(char* s, const char* format, ...);
extern "C" char* strrchr(const char* s, int c); // inferred: strrchr
extern "C" int DVDConvertPathToEntrynum(const char* path);      // inferred: DVDConvertPathToEntrynum
extern "C" void fn_8006A9A4(std::string& path);    // inferred: path normalisation
extern "C" std::string fn_8006AC08(const std::string& path); // inferred: extension of a path
extern "C" std::string fn_8006B174(const std::string& path); // inferred: file name of a path

// inferred: engine memory manager (see atn/DwcAllocator_unk.cpp)

extern "C" void fn_8046C1C8();
struct _FILE_unk;
extern "C" _FILE_unk* fopen(const char* path, const char* mode);
extern "C" int fprintf(_FILE_unk* file, const char* format, ...);
extern "C" int fclose(_FILE_unk* file);

#include "atn/D2APoint_unk.h"
extern "C" std::basic_string<wchar_t> fn_800A4450(void* text, int index, int table);
namespace atn {
class Font_unk;
}
extern "C" atn::Font_unk* lbl_8087EEC8; // inferred: font
extern "C" float fn_8006EF48(void* font, float size, const wchar_t* text, int a, int b, float f2);
struct Pad_unk;
extern "C" Pad_unk* lbl_8087EF70; // inferred: pad
extern "C" int fn_800A55D4(void* pad, int player, int button);
extern "C" int fn_800A5B38(void* pad); // inferred: battery level
namespace atn {
class NandManager;
}
extern "C" atn::NandManager* lbl_8087EF68;
extern "C" atn::GraphicsDevice_unk* lbl_8087EEE0;

extern "C" atn::Loader* lbl_8087F518 = 0;

// inferred: accessor of the loader (weak copy fn_8020A3E4, see db/CharaParam_unk.cpp)
inline atn::Loader* ResMgr_unk() {
    return lbl_8087F518;
}

namespace atn {

// inferred: sets the value of the pane `name` (see game/MenuCommonTask.cpp)
static inline void SetPaneValue_unk(atn::D2A_Layout_unk* layout, const char* name, float value) {
    layout->fn_801FECE0(fn_800DC6B4(name), value);
}
static inline void SetPaneValue_unk(atn::D2A_Layout_unk* layout, const char* name, int index, float value) {
    layout->fn_801FED24(fn_800DC6B4(name), index, value);
}
inline D2APoint_unk GetPanePos_unk(D2A_Task* layout, const char* name) {
    return layout->fn_801F4E8C(fn_800DC6B4(name));
}

// inferred: first functions of the file (0x8046CBB0, 0x8046CBBC); the constructor and the destructor call
// them with bl, so they are noinline here (MWCC would inline them with -ipa file)
__declspec(noinline) void Loader::fn_8046CBB0() {
    m4044 = 0;
}

__declspec(noinline) void Loader::fn_8046CBBC() {}

// inferred: the file exists on disc
static int fn_8046CBC0(const char* path) {
    std::string s(path);
    fn_8006A9A4(s);
    return DVDConvertPathToEntrynum(s.c_str()) != -1;
}

// inferred: full path of a resource (std::string version of fn_8046D1EC). Called by
// atn/FileList.cpp (0x8006AB54).
std::string fn_8046CC90(const std::string& in) {
    std::string path = in[0] == '/' ? std::string(in.c_str() + 1) : in;
    if (ResMgr_unk() != 0 && ResMgr_unk()->fn_8046D184() == 0) {
        return path;
    }
    std::string ext = fn_8006AC08(path);
    if (ResMgr_unk() != 0 && ResMgr_unk()->fn_8046D18C() != 0) {
        std::string name = fn_8006B174(path);
        FileList list;
        list.fn_8006C3F0(ResMgr_unk()->fn_8046D194(), ext.c_str(), 0x10001);
        int index = list.fn_8006C300(name.c_str(), 0);
        if (index >= 0) {
            return std::string(list.GetStrings(index));
        }
    }
    if (ResMgr_unk() != 0 && !ResMgr_unk()->fn_8046D1C4().empty()) {
        char buf[0x100];
        ResMgr_unk()->fn_8046DBF8(buf, path.c_str());
        std::string full = ResMgr_unk()->fn_8046D1C4() + "/" + buf;
        if (fn_8046CBC0(full.c_str())) {
            return full;
        }
    }
    const char* dir = 0;
    if (ext == "model") {
        dir = "data/model/";
    } else if (ext == "texture") {
        dir = "data/texture/";
    } else if (ext == "shader") {
        dir = "data/shader/";
    } else if (ext == "efp") {
        dir = "data/efp/";
    } else if (ext == "eff") {
        dir = "data/eff/";
    } else if (ext == "effconfig") {
        dir = "data/effectconfig/";
    } else if (ext == "hocb" || ext == "hcb") {
        dir = "data/collision/";
    } else if (ext == "building") {
        dir = "data/building/";
    } else if (ext == "locator") {
        dir = "data/locator/";
    } else if (ext == "gmk") {
        dir = "data/gimmick/";
    } else if (ext == "motion") {
        dir = "data/motion/";
    } else if (ext == "area") {
        dir = "data/area/";
    } else if (ext == "map" || ext == "twn") {
        dir = "data/map/";
    } else if (ext == "chr") {
        dir = "data/character/";
    } else if (ext == "d2b") {
        dir = "data/d2anime/";
    } else if (ext == "material") {
        dir = "data/material/";
    }
    if (dir != 0) {
        return dir + fn_8006B174(path);
    }
    return path;
}

} // namespace atn

using namespace atn;

// inferred: full path of a resource: override directory, language suffix and data/<kind>/ prefix
// from the extension
extern "C" void fn_8046D1EC(char* out, const char* in) {
    const char* path = *in == '/' ? in + 1 : in;
    Loader* loader = lbl_8087F518;
    if (loader != 0 && loader->m400C == 0) {
        strcpy(out, path);
        return;
    }
    const char* ext = strrchr(path, '.');
    if (ext == 0) {
        strcpy(out, path);
        return;
    }
    if (loader != 0 && lbl_8087F518->m4008 != 0) {
        std::string name = fn_8006B174(std::string(path));
        FileList list;
        list.fn_8006C3F0(lbl_8087F518->m3F08, ext + 1, 0x10001);
        int index = list.fn_8006C300(name.c_str(), 0);
        if (index >= 0) {
            strcpy(out, list.GetStrings(index));
            return;
        }
    }
    if (lbl_8087F518 != 0 && !lbl_8087F518->m4010.empty()) {
        char buf[0x100];
        lbl_8087F518->fn_8046DBF8(buf, path);
        std::string full = lbl_8087F518->m4010 + "/" + buf;
        if (fn_8046CBC0(full.c_str())) {
            strcpy(out, full.c_str());
            return;
        }
    }
    const char* dir = 0;
    if (strcmp(ext + 1, "model") == 0) {
        dir = "data/model/";
    } else if (strcmp(ext + 1, "texture") == 0) {
        dir = "data/texture/";
    } else if (strcmp(ext + 1, "shader") == 0) {
        dir = "data/shader/";
    } else if (strcmp(ext + 1, "efp") == 0) {
        dir = "data/efp/";
    } else if (strcmp(ext + 1, "eff") == 0) {
        dir = "data/eff/";
    } else if (strcmp(ext + 1, "effconfig") == 0) {
        dir = "data/effectconfig/";
    } else if (strcmp(ext + 1, "hocb") == 0 || strcmp(ext + 1, "hcb") == 0) {
        dir = "data/collision/";
    } else if (strcmp(ext + 1, "building") == 0) {
        dir = "data/building/";
    } else if (strcmp(ext + 1, "locator") == 0) {
        dir = "data/locator/";
    } else if (strcmp(ext + 1, "gmk") == 0) {
        dir = "data/gimmick/";
    } else if (strcmp(ext + 1, "motion") == 0) {
        dir = "data/motion/";
    } else if (strcmp(ext + 1, "area") == 0) {
        dir = "data/area/";
    } else if (strcmp(ext + 1, "map") == 0 || strcmp(ext + 1, "twn") == 0) {
        dir = "data/map/";
    } else if (strcmp(ext + 1, "chr") == 0) {
        dir = "data/character/";
    } else if (strcmp(ext + 1, "d2b") == 0) {
        dir = "data/d2anime/";
    } else if (strcmp(ext + 1, "material") == 0) {
        dir = "data/material/";
    }
    if (dir != 0) {
        const char* name = strrchr(path, '/');
        const char* name2 = strrchr(path, '\\');
        if (name < name2) {
            name = name2;
        }
        sprintf(out, "%s%s", dir, name != 0 ? name + 1 : path);
    } else {
        strcpy(out, path);
    }
}

namespace atn {

extern "C" Loader* fn_8046D7D8(Task* parent) {
    if (lbl_8087F518 == 0 && parent != 0) {
        lbl_8087F518 = new ((MemoryTag)1, "", "", 0) Loader(parent);
    }
    return lbl_8087F518;
}

// NONMATCHING: 99.72% - the original computes the "/test" pointer into r31 (the string pool base),
// here into r30 (tried the path copy as constructor body and as operator=).
Loader::Loader(Task* parent)
    : Task(parent), m3ED8(0), m3EDC(0), m3EE0(0), m3EE4(0), m3EE8(60), m3EEC(0), m3EF0(0), m3EF4(1),
      m3EF8(1), m3EFC("/"), m3F08("/test"), m4008(0), m400C(1) {
    fn_8046CBB0();
}

// The four inlined list destructors clear through const begin()/end() (see std/list.h)
Loader::~Loader() {
    fn_8046CBBC();
    lbl_8087F518 = 0;
}

void Loader::fn_8046DBF8(char* out, const char* path) {
    strcpy(out, path);
    char* p = strstr(out, "_xx.");
    if (p != 0) {
        strncpy(p, "_jp.", 4);
    }
}

void* Loader::fn_8046DC5C(const char* path, unsigned long* size, int align) {
    LH_Binary bin;
    bin.fn_80473FCC(path);
    *size = bin.fn_8047059C();
    void* data = (atn::MemoryManager::Instance())->fn_800838AC(*size, (MemoryTag)2, "", "", 0);
    memcpy(data, bin.fn_80470580(), bin.fn_8047059C());
    bin.fn_80473F88();
    return data;
}

void Loader::fn_8046DD20(void* data) {
    if (data != 0) {
        atn::MemoryManager::Instance()->Free(data);
    }
}

int Loader::vf0C() {
    return fn_800D3FA4();
}

// inferred: the archive data is loaded (as in atn/LoadManager_unk.cpp)
static inline int IsLoaded_unk(PfsArchive_unk* archive) {
    int loaded = 0;
    if (archive->mData.fn_80473EFC() == 3 && archive->mData.fn_80470580() != 0) {
        loaded = 1;
    }
    return loaded;
}

// inferred: `core` waits for an archive index
inline int IsPending_unk(const Loader* loader, LoadCore* core) {
    for (std::list<PendingLoad_unk>::const_iterator p = loader->mPending.begin(); p != loader->mPending.end(); ++p) {
        if ((*p).mCore == core) {
            return 1;
        }
    }
    return 0;
}
// inferred: comparison of two iterators taken by value (0x8046E3F0)
template <class A, class B>
static inline bool IterNe_unk(A a, B b) {
    return a.mNode != b.mNode;
}

// inferred: hash of a path as an enum: the original keeps the hash of the visited element in a variable of its own
// (r4, 0x8046DFB0) and gives the end of the search the first register (r0, 0x8046DF94); an unsigned int is folded away
enum PathHash_unk { kPathHashNone_unk = 0, kPathHashMax_unk = 0x7fffffff };
static inline bool IsHash_unk(std::list<LoadCore*>::const_iterator it, unsigned int hash) {
    PathHash_unk other = (PathHash_unk)(*it)->m48;
    return hash == (unsigned int)other;
}
// inferred: search of a path hash (0x8046DF90)
static inline std::list<LoadCore*>::const_iterator FindHash_unk(const std::list<LoadCore*>& list, unsigned int hash) {
    std::list<LoadCore*>::const_iterator it = list.begin();
    while (it != list.end() && !IsHash_unk(it, hash)) {
        ++it;
    }
    return it;
}
// inferred: std::list::erase with the next node in a struct of one field: the original keeps it in r26, after the
// locals of the second loop (0x8046DE44, 0x8046DEAC); with a plain local it goes in r30
static inline std::list<LoadCore*>::iterator EraseCore_unk(std::list<LoadCore*>& list, std::list<LoadCore*>::iterator pos) {
    struct {
        std::__list_node_base_unk* mNode;
    } next;
    std::__list_node_base_unk* node = pos.mNode;
    next.mNode = node->mNext;
    node->mPrev->mNext = next.mNode;
    node->mNext->mPrev = node->mPrev;
    ::operator delete(node);
    list.mSize--;
    return std::list<LoadCore*>::iterator(next.mNode);
}

void Loader::vf10() {
    std::list<LoadCore*>::iterator end;
    std::list<LoadCore*>::iterator it;
    LoadCore* core;
    fn_8046C1C8();
    end = mList.end();
    for (it = mList.begin(); it != end;) {
        core = *it;
        if (core->GetState_unk() == 2) {
            core->vf0C();
        }
        int pending = IsPending_unk(this, core);
        if (pending == 0 && (core->GetState_unk() == 3 || core->GetState_unk() == 4)) {
            if (core->mRefCount == 0) {
                delete core;
            } else {
                fn_8046F5CC(core);
            }
            it = EraseCore_unk(mList, it);
        } else if (pending == 0 && core->GetState_unk() == 5) {
            delete core;
            it = EraseCore_unk(mList, it);
        } else {
            ++it;
        }
    }
    int count = 0;
    std::list<PendingLoad_unk>::const_iterator e(((const std::list<PendingLoad_unk>&)mPending).end());
    for (std::list<PendingLoad_unk>::const_iterator p(((const std::list<PendingLoad_unk>&)mPending).begin()); p != e;) {
        if (IsLoaded_unk((*p).mArchive)) {
            fn_8046C2D4((*p).mArchive, (*p).mCore, (*p).mPath.m, (*p).mIndex);
            p = mPending.erase(p);
            if (++count > 0x30) {
                break;
            }
        } else if ((*p).mCore->mRefCount <= 0) {
            mList.erase(FindHash_unk(mList, (*p).mCore->m48));
            delete (*p).mCore;
            p = mPending.erase(p);
        } else {
            ++p;
        }
    }
}

void Loader::vf14() {
    if (m3EE0 != 0 && m3EE0->IsFlag_unk(2)) {
        if (m3EF4 == 0) {
            m3EE4 = 0;
            m3EE0->mFlags |= 4;
            m3EE0->mFrame = 0.0f;
            m3EEC = 0;
            m3EF0 = 0;
        }
        if (m3EE4 > 0) {
            m3EE0->mSpeed = 1.0f;
            if (--m3EE8 < 0 && lbl_8087EF70 != 0 && fn_800A55D4(lbl_8087EF70, 0, 4) != 0) {
                m3EE0->mSpeed = 3.0f;
            }
            m3EE4--;
            if (m3EE0->IsFlag_unk(4) && (lbl_8087EF68 == 0 || lbl_8087EF68->fn_800A4460() == 0)) {
                m3EE0->mFlags &= ~4;
                m3EE0->mBlend = 0x13;
                if (lbl_8087EEE0 != 0) {
                    if (lbl_8087EEE0->mWide != 0) {
                        SetPaneValue_unk(&m3EE0->mData.m10, "ofsX", 0.0f);
                        SetPaneValue_unk(&m3EE0->mData.m10, "ofsY", 0.0f);
                    } else {
                        SetPaneValue_unk(&m3EE0->mData.m10, "ofsX", 5.0f);
                        SetPaneValue_unk(&m3EE0->mData.m10, "ofsY", -10.0f);
                    }
                }
            }
        } else if (!m3EE0->IsFlag_unk(4)) {
            float t = m3EE0->mFrame;
            if (t < 3.0f || 80.0f <= t) {
                m3EE0->mFlags |= 4;
                m3EE0->mFrame = 0.0f;
                m3EE8 = 60;
                m3EEC = 0;
                m3EF0 = 0;
            }
            SetPaneValue_unk(&m3EE0->mData.m10, "batteryMsg", 0.0f);
        }
    }
    while (m3EDC != 0) {
        m3EDC = 0;
        fn_8046E410();
    }
    std::list<PfsArchive_unk*>::iterator it = mArchives.begin();
    std::list<PfsArchive_unk*>::iterator cur;
    std::list<PfsArchive_unk*>::const_iterator end(((const std::list<PfsArchive_unk*>&)mArchives).end());
    while (cur = it, IterNe_unk(it, end)) {
        PfsArchive_unk* archive = *it;
        if (archive->mRefCount <= 0) {
            std::list<PendingLoad_unk>::const_iterator e(((const std::list<PendingLoad_unk>&)mPending).end());
            std::list<PendingLoad_unk>::const_iterator p(((const std::list<PendingLoad_unk>&)mPending).begin());
            int pending = 0;
            for (; p != e; ++p) {
                if ((*p).mArchive == archive) {
                    pending = 1;
                    break;
                }
            }
            if (pending == 0) {
                if (archive->m74 != 0) {
                    it = mArchives.erase(cur);
                    delete archive;
                } else {
                    if (IsLoaded_unk(archive)) {
                        archive->mData.fn_80473F88();
                    }
                    ++it;
                }
            } else {
                archive->fn_804702BC();
                ++it;
            }
        } else {
            archive->fn_804702BC();
            ++it;
        }
    }
}
} // namespace atn

// inferred: comparison of the cached resources (path hash)
struct LoadCoreLess_unk {
    bool operator()(atn::LoadCore* a, atn::LoadCore* b) const { return a->m48 < b->m48; }
};

#include "std/SortUtil_unk.h"

// inferred: median of three of the quicksort below (MSL __sort; see game/CharaTask.cpp)
template <class T, class Compare>
void Median3_unk(T* a, T* b, T* c, Compare& comp) {
    bool ca = !comp(*c, *a);
    bool bc = !comp(*b, *c);
    if (ca && bc) {
        return;
    }
    if (!ca && !bc) {
        Swap_unk(*a, *b);
    } else {
        if (comp(*b, *a)) {
            Swap_unk(*a, *b);
        }
        if (ca) {
            Swap_unk(*b, *c);
        } else {
            Swap_unk(*a, *c);
        }
    }
}

template <class T, class Compare>
static inline T* MinElement_unk(T* first, T* last, Compare& comp) {
    T* it;
    T* result = first;
    if (first != last) {
        for (it = first + 1; it != last; it++) {
            if (comp(*it, *result)) {
                result = it;
            }
        }
    }
    return result;
}

// inferred: quicksort of the cache (MSL __sort, as MslSort_unk of game/MslSort_unk.h: the back element
// through j = last; --j): 0x8046E55C (comparison by value) and 0x8046E890 (by reference, recursive part)
template <class T, class Compare>
void Sort_unk(T* first, T* last, Compare comp) {
    typedef typename Ref_unk<Compare>::type CompareRef;
    static int sOffset = -4; // inferred: lbl_8087E050 and lbl_8087E054 (one per instantiation)
    while (true) {
        int n = last - first;
        if (n <= 1) {
            return;
        }
        if (n <= 20) {
            if (first != last) {
                for (; first != last - 1; first++) {
                    T* min = MinElement_unk(first, last, comp);
                    if (min != first) {
                        Swap_unk(*min, *first);
                    }
                }
            }
            return;
        }
        T* a = first + (n / 4 + sOffset % 5);
        if (++sOffset >= 5) {
            sOffset = -4;
        }
        int n3 = n * 3 / 4;
        T* b = first + (n3 + sOffset % 5);
        if (++sOffset >= 5) {
            sOffset = -4;
        }
        T* i;
        T* j;
        T* pivot = last - 1;
        Median3_unk(a, b, pivot, comp);
        i = first;
        j = pivot;
        while (comp(*i, *pivot)) {
            i++;
        }
        while (i != --j && !comp(*j, *pivot)) {
        }
        if (i < j) {
            Swap_unk(*i, *j);
            i++;
            while (true) {
                while (comp(*i, *pivot)) {
                    i++;
                }
                while (!comp(*--j, *pivot)) {
                }
                if (i >= j) {
                    break;
                }
                Swap_unk(*i, *j);
                i++;
            }
        }
        if (i == first) {
            Swap_unk(*i, *pivot);
            i++;
            j = last;
            if (!comp(*first, *--j)) {
                while (i != last && !comp(*first, *i)) {
                    i++;
                }
                if (i < j) {
                    Swap_unk(*i, *j);
                }
            }
            if (i < j) {
                while (true) {
                    while (!comp(*first, *i)) {
                        i++;
                    }
                    while (comp(*first, *--j)) {
                    }
                    if (i >= j) {
                        break;
                    }
                    Swap_unk(*i, *j);
                    i++;
                }
            }
            first = i;
        } else if (i - first < last - i) {
            Sort_unk<T, CompareRef>(first, i, comp);
            first = i;
        } else {
            Sort_unk<T, CompareRef>(i, last, comp);
            last = i;
        }
    }
}

namespace atn {

// inferred: removes n elements from i (moves the following ones by one only; name invented)
static inline void EraseN_unk(LoadCache_unk& c, int i, int n) {
    for (; i < c.mCount - 1; i++) {
        if (i + n > c.mCount) {
            break;
        }
        c.mItems[i] = c.mItems[i + 1];
    }
    c.mCount -= n;
}

void Loader::fn_8046E410() {
    if (m48.mCount == 0) {
        return;
    }
    LoadCore** back = &m48.mItems[m48.mCount - 1];
    unsigned int last = m48.mCount - 1;
    unsigned int i = 0;
    while (i < last) {
        LoadCore* core = m48.mItems[i];
        if (core->mRefCount == 0) {
            Swap_unk(*back, m48.begin()[i]);
            delete core;
            back--;
            last--;
        } else {
            i++;
        }
    }
    if (last < m48.size() - 1) {
        LoadCore** first = m48.begin() + (last + 1);
        int n = m48.end() - m48.begin() - (first - m48.begin());
        EraseN_unk(m48, first - m48.begin(), n);
    }
    Sort_unk(m48.begin(), m48.end(), LoadCoreLess_unk());
}

void Loader::fn_8046EC7C() {
    if (m3EE0 == 0) {
        m3EE0 = fn_801F3FF8(this, "data/d2anime/ui_loading.d2a", 0);
    }
}

int Loader::fn_8046ECC8() {
    return !m3EE0->IsFlag_unk(2);
}

// inferred: the layout of a task, held by an object
struct LayoutRef_unk {
    atn::D2A_Layout_unk* p;
    LayoutRef_unk(D2A_Task* t) : p(&t->mData.m10) {}
    void SetValue(const char* name, int index, float value) { p->fn_801FED24(fn_800DC6B4(name), index, value); }
};
// inferred: places the dots after the loading message (name invented)
static inline void SetDotPos_unk(Loader* loader) {
    void* text = loader->m3EE0->mData.m10.fn_801FEC74("string0011");
    if (text != 0) {
        D2APoint_unk pos = GetPanePos_unk(loader->m3EE0, "message_0011");
        float w = fn_8006EF48(lbl_8087EEC8, pos.w, fn_800A4450(text, 0, 0).data(), 1, 4, 0.0f);
        LayoutRef_unk(loader->m3EE0).SetValue("dotpos", 0, 35.0f + w);
    }
}

void Loader::fn_8046ECDC(int show) {
    SetPaneValue_unk(&this->m3EE0->mData.m10, "batteryMsg", 0.0f);
    SetDotPos_unk(this);
    if (show) {
        if (this->m3EEC == 0) {
            this->m3EF0 = 0;
            if (lbl_8087EF70 != 0 && fn_800A5B38(lbl_8087EF70) <= 1) {
                SetPaneValue_unk(&this->m3EE0->mData.m10, "batteryMsg", 1.0f);
                this->m3EF0 = 1;
            }
            this->m3EEC = 1;
            this->m3EE8 = 60;
        } else {
            SetPaneValue_unk(&this->m3EE0->mData.m10, "batteryMsg", this->m3EF0 != 0 ? 1.0f : 0.0f);
        }
    }
    if (this->m3EF4 != 0) {
        this->m3EE4 = 10;
    }
}

void Loader::fn_8046EED8() {
    this->m3EE4 = 0;
    this->m3EE0->mFlags |= 4;
    this->m3EE0->mFrame = 0.0f;
    this->m3EEC = 0;
    this->m3EF0 = 0;
}

// The original calls it with bl from fn_8046F2C4; MWCC would inline some of those calls.
// push_back: the list end gets a lower register than the new node (see std/list.h)
extern "C" __declspec(noinline) PfsArchive_unk* fn_8046EF08(Loader* loader, const char* name, const char* index, int preload) {
    PfsArchive_unk* archive;
    int flags = 1;
    if (preload == 0) {
        flags |= 2;
    }
    archive = new ((MemoryTag)2, "", "", 0) PfsArchive_unk(name, index, flags);
    loader->mArchives.push_back(archive);
    return archive;
}

// The index name of each archive comes first in the string pool. insert(end(), x) instead of
// push_back: here the list end gets a higher register than the new node (see std/list.h)
void Loader::fn_8046F014() {
    const char* index = "pack/filesystem.pkh";
    const char* name = "pack/filesystem.pk";
    this->mMounted.insert(this->mMounted.end(), new ((MemoryTag)2, "", "", 0) PfsArchive_unk(name, index, 0));
    const char* name2;
    const char* index2 = "pack/eventpacks.pkh";
    name2 = "pack/eventpacks.pk";
    this->mMounted.insert(this->mMounted.end(), new ((MemoryTag)2, "", "", 0) PfsArchive_unk(name2, index2, 0));
    const char* name3;
    const char* index3 = "pack/levels.pkh";
    name3 = "pack/levels.pk";
    this->mMounted.insert(this->mMounted.end(), new ((MemoryTag)2, "", "", 0) PfsArchive_unk(name3, index3, 0));
}

void Loader::fn_8046F2C4() {
    fn_8046EF08(this, "preload/boot.pk", "preload/boot.pkh", 1);
    fn_8046EF08(this, "preload/camp.pk", "preload/camp.pkh", 1);
    fn_8046EF08(this, "preload/change_dg.pk", "preload/change_dg.pkh", 1);
    fn_8046EF08(this, "preload/change_dg_cache.pk", "preload/change_dg_cache.pkh", 1);
    fn_8046EF08(this, "preload/game_start_dg.pk", "preload/game_start_dg.pkh", 1);
    fn_8046EF08(this, "preload/na000_00.pk", "preload/na000_00.pkh", 1);
    fn_8046EF08(this, "preload/na000_00_town.pk", "preload/na000_00_town.pkh", 1);
    fn_8046EF08(this, "preload/saveload.pk", "preload/saveload.pkh", 1);
    fn_8046EF08(this, "preload/shop.pk", "preload/shop.pkh", 1);
    fn_8046EF08(this, "preload/title00.pk", "preload/title00.pkh", 1);
    fn_8046EF08(this, "preload/title01.pk", "preload/title01.pkh", 1);
    fn_8046EF08(this, "preload/title02.pk", "preload/title02.pkh", 1);
    fn_8046EF08(this, "preload/title03.pk", "preload/title03.pkh", 1);
    fn_8046EF08(this, "preload/title04.pk", "preload/title04.pkh", 1);
    fn_8046EF08(this, "preload/title05.pk", "preload/title05.pkh", 1);
    fn_8046EF08(this, "preload/title06.pk", "preload/title06.pkh", 1);
    fn_8046EF08(this, "preload/title07.pk", "preload/title07.pkh", 1);
    fn_8046EF08(this, "preload/title08.pk", "preload/title08.pkh", 1);
}

// inferred: writes the list of loaded resources to a text file. Function without calls, dropped by the linker: the
// string pool of the original keeps "wt" and the format after "preload/title08.pk" (0x80755AF7), and no function of
// the .dol uses them (approved 2026-12-22 for the strings of dropped functions)
void DumpCores_unk(Loader* loader, const char* path) {
    _FILE_unk* file = fopen(path, "wt");
    if (file != 0) {
        for (std::list<LoadCore*>::iterator it = loader->mList.begin(); it != loader->mList.end(); ++it) {
            LoadCore* core = *it;
            char type[0x40];
            core->vf10(type);
            fprintf(file, "%08x %s ref=%d %s pack=%d\n", core->m48, core->mPath, core->mRefCount, type, core->m58);
        }
        fclose(file);
    }
}

} // namespace atn
