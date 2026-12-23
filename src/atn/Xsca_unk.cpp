// inferred: camera/animation curves read from an XSF file (atn::LoadXsca builds one Xsca_unk from
// the loaded data). The file is a list of named chunks; every chunk holds the name of a curve set
// and its keys, read on demand by fn_805BDCBC. Names invented.

#include "std/string.h"
#include "atn/XsfCurveSet_unk.h"
#include "atn/Memory.h"
#include "std/string_members.h"
#include "std/vector.h"
#include "atn/Xsca_unk.h"

// inferred: three floats
struct XsfVec_unk {
    float x, y, z;
};


// inferred: read the keys of a chunk into a channel (defined in atn/XsfParser_unk.cpp, where the
// split of the original file is not known; they receive the Xsca_unk unchanged)
extern "C" void fn_805BE8FC(void* self, unsigned int* chunk, XsfCurveSet_unk* curves, int channel);
extern "C" void fn_805BEA34(void* self, unsigned int* chunk, XsfCurveSet_unk* curves, int channel);

// inferred: size of the header of the chunk at `it`
static inline unsigned int __HeaderSize_unk(XsfIter_unk& it) {
    unsigned int size = 8;
    if (it.fn_805BEC70()) {
        size = ((it.mChunk->mExtSize + 3) & ~3) + 12;
    }
    return size;
}

// inferred: data of the chunk at `it`
static inline unsigned int* __Data_unk(XsfIter_unk& it) {
    return (unsigned int*)((char*)it.mChunk + __HeaderSize_unk(it));
}

static inline unsigned int __Swap32_unk(unsigned int x) {
    unsigned int r = x << 24;
    r = __rlwimi(r, x, 8, 24, 31);
    r = __rlwimi(r, x, 24, 16, 23);
    r = __rlwimi(r, x, 8, 8, 15);
    return r;
}

// inferred: byte swap as a C expression (MWCC stores it with stwbrx)
static inline unsigned int __SwapE_unk(unsigned int v) {
    return (v << 24) | (v >> 24) | ((v >> 8) & 0xFF00) | ((v << 8) & 0xFF0000);
}

// inferred: byte swap of three floats
static inline XsfVec_unk __SwapVec_unk(float x, float y, float z) {
    XsfVec_unk r;
    *(unsigned int*)&r.x = __SwapE_unk(*(unsigned int*)&x);
    *(unsigned int*)&r.y = __SwapE_unk(*(unsigned int*)&y);
    *(unsigned int*)&r.z = __SwapE_unk(*(unsigned int*)&z);
    return r;
}





// inferred: name of the curve set of `chunk` (length and characters after the chunk header), in
// a file with the other byte order
static inline void __ReadNameSwapped_unk(std::string& name, XsfChunk_unk* chunk) {
    XsfIter_unk it;
    it.fn_805BEC68(chunk);
    unsigned int len = __Swap32_unk(*__Data_unk(it));
    const char* src = (const char*)__Data_unk(it) + 4;
    char* buf = new ((MemoryTag)6, "", "", 0) char[len + 1];
    buf[len] = 0;
    for (int j = 0; j < len; j++) {
        buf[j] = *src++;
    }
    name = buf;
    delete[] buf;
}

// inferred: name of the curve set of `chunk`
static inline void __ReadName_unk(std::string& name, XsfChunk_unk* chunk) {
    XsfIter_unk it;
    it.fn_805BEC68(chunk);
    unsigned int len = *__Data_unk(it);
    const char* src = (const char*)__Data_unk(it) + 4;
    char* buf = new ((MemoryTag)6, "", "", 0) char[len + 1];
    buf[len] = 0;
    for (unsigned int j = 0; j < len; j++) {
        buf[j] = *src++;
    }
    name = buf;
    delete[] buf;
}

// NONMATCHING: 99.09% (logica comparada con audit/emupath.py 2026-12-23) - the inlined push_back loads the capacity before the size (the original
// the other way round, same open case as the push_back of std/vector.h), the two temporaries of
// the inlined growth helper are swapped on the stack, and the loop strides take other registers.
// inferred: reads the chunk list: one entry and one name per curve set
int Xsca_unk::fn_805BD4B8() {
    XsfFile_unk file(mData);
    if (!file.mValid) {
        return 0;
    }
    if (file.mSwapped) {
        mSwapped = 1;
    }
    XsfIter_unk root;
    root.mChunk = file.mFirst;
    mCount = root.fn_805BEE04() - 1;
    mEntries.__reserve_checked_unk(mCount);
    XsfIter_unk first;
    first.mChunk = root.fn_805BED50();
    XsfIter_unk it;
    it.mChunk = first.fn_805BECA0();
    for (unsigned int i = 0; i < mCount; i++) {
        mEntries.push_back(XscaEntry_unk(it.mChunk, 0));
        it.mChunk = it.fn_805BECA0();
    }
    mNames.reset(new ((MemoryTag)6, "", "", 0) std::string[mCount]);
    for (unsigned int i = 0; i < mCount; i++) {
        if (mSwapped) {
            __ReadNameSwapped_unk(mNames[i], mEntries[i].mChunk);
        } else {
            __ReadName_unk(mNames[i], mEntries[i].mChunk);
        }
    }
    return 1;
}

// inferred: curve set `index`, read the first time
XsfCurveSet_unk* Xsca_unk::fn_805BDCBC(unsigned int index) {
    if (index >= mCount) {
        return 0;
    }
    XscaEntry_unk* entry = &mEntries[index];
    if (entry->mCurves != 0) {
        return entry->mCurves;
    }
    std::string& name = mNames[index];
    if (mSwapped) {
        return fn_805BE37C(entry, name);
    }
    return fn_805BDE48(entry, name);
}

Xsca_unk::Xsca_unk(void* data) : mData(data), mCount(0), mLoaded(0), mSwapped(0) {
    mLoaded = fn_805BD4B8();
}

Xsca_unk::~Xsca_unk() {
    for (XscaEntry_unk* p = mEntries.begin(); p != mEntries.end(); p++) {
        if (p->mCurves != 0) {
            delete p->mCurves;
        }
    }
}

// inferred: reads the curve set of `entry`
XsfCurveSet_unk* Xsca_unk::fn_805BDE48(XscaEntry_unk* entry, const std::string& name) {
    XsfIter_unk it;
    it.fn_805BEC68(entry->mChunk);
    unsigned int len = *__Data_unk(it);
    char* str = (char*)__Data_unk(it) + 4;
    str += (len + 3) & ~3;
    float* header = (float*)str;
    XsfCurveSet_unk* curves = new ((MemoryTag)6, "", "", 0) XsfCurveSet_unk(name.data());
    entry->mCurves = curves;
    float z;
    float y;
    float x;
    x = header[1];
    y = header[2];
    z = header[3];
    curves->m04 = x;
    curves->m08 = y;
    curves->m0C = z;

    it.mChunk = it.fn_805BED50();
    fn_805BEA34(this, __Data_unk(it), curves, 0);

    it.mChunk = it.fn_805BECA0();
    XsfIter_unk a;
    a.mChunk = it.fn_805BED50();
    fn_805BEA34(this, __Data_unk(a), curves, 1);
    a.mChunk = a.fn_805BECA0();
    fn_805BEA34(this, __Data_unk(a), curves, 2);
    a.mChunk = a.fn_805BECA0();
    fn_805BEA34(this, __Data_unk(a), curves, 3);

    it.mChunk = it.fn_805BECA0();
    XsfIter_unk b;
    b.mChunk = it.fn_805BED50();
    fn_805BEA34(this, __Data_unk(b), curves, 4);
    b.mChunk = b.fn_805BECA0();
    fn_805BEA34(this, __Data_unk(b), curves, 5);
    b.mChunk = b.fn_805BECA0();
    fn_805BEA34(this, __Data_unk(b), curves, 6);

    it.mChunk = it.fn_805BECA0();
    XsfIter_unk c;
    c.mChunk = it.fn_805BED50();
    fn_805BEA34(this, __Data_unk(c), curves, 7);
    c.mChunk = c.fn_805BECA0();
    fn_805BEA34(this, __Data_unk(c), curves, 8);
    c.mChunk = c.fn_805BECA0();
    fn_805BEA34(this, __Data_unk(c), curves, 9);

    it.mChunk = it.fn_805BECA0();
    XsfIter_unk d;
    d.mChunk = it.fn_805BED50();
    fn_805BEA34(this, __Data_unk(d), curves, 10);
    d.mChunk = d.fn_805BECA0();
    fn_805BEA34(this, __Data_unk(d), curves, 11);
    d.mChunk = d.fn_805BECA0();
    fn_805BEA34(this, __Data_unk(d), curves, 12);

    curves->fn_805BF660();
    return curves;
}

// NONMATCHING: 99.86% - registers of the result addresses of the three byte swaps (r6/r7/r5 in
// the original); the swaps are the C expression stored with stwbrx (97.02% with __stwbrx)
// inferred: same as fn_805BDE48 for a file with the other byte order
XsfCurveSet_unk* Xsca_unk::fn_805BE37C(XscaEntry_unk* entry, const std::string& name) {
    XsfIter_unk it;
    it.fn_805BEC68(entry->mChunk);
    unsigned int len = __Swap32_unk(*__Data_unk(it));
    char* str = (char*)__Data_unk(it) + 4;
    str += (len + 3) & ~3;
    float* header = (float*)str;
    XsfCurveSet_unk* curves = new ((MemoryTag)6, "", "", 0) XsfCurveSet_unk(name.data());
    entry->mCurves = curves;
    float z;
    float y;
    float x;
    float rz;
    float ry;
    float rx;
    x = header[1];
    y = header[2];
    z = header[3];
    *(unsigned int*)&rx = __SwapE_unk(*(unsigned int*)&x);
    *(unsigned int*)&ry = __SwapE_unk(*(unsigned int*)&y);
    *(unsigned int*)&rz = __SwapE_unk(*(unsigned int*)&z);
    curves->m04 = rx;
    curves->m08 = ry;
    curves->m0C = rz;

    it.mChunk = it.fn_805BED50();
    fn_805BE8FC(this, __Data_unk(it), curves, 0);

    it.mChunk = it.fn_805BECA0();
    XsfIter_unk a;
    a.mChunk = it.fn_805BED50();
    fn_805BE8FC(this, __Data_unk(a), curves, 1);
    a.mChunk = a.fn_805BECA0();
    fn_805BE8FC(this, __Data_unk(a), curves, 2);
    a.mChunk = a.fn_805BECA0();
    fn_805BE8FC(this, __Data_unk(a), curves, 3);

    it.mChunk = it.fn_805BECA0();
    XsfIter_unk b;
    b.mChunk = it.fn_805BED50();
    fn_805BE8FC(this, __Data_unk(b), curves, 4);
    b.mChunk = b.fn_805BECA0();
    fn_805BE8FC(this, __Data_unk(b), curves, 5);
    b.mChunk = b.fn_805BECA0();
    fn_805BE8FC(this, __Data_unk(b), curves, 6);

    it.mChunk = it.fn_805BECA0();
    XsfIter_unk c;
    c.mChunk = it.fn_805BED50();
    fn_805BE8FC(this, __Data_unk(c), curves, 7);
    c.mChunk = c.fn_805BECA0();
    fn_805BE8FC(this, __Data_unk(c), curves, 8);
    c.mChunk = c.fn_805BECA0();
    fn_805BE8FC(this, __Data_unk(c), curves, 9);

    it.mChunk = it.fn_805BECA0();
    XsfIter_unk d;
    d.mChunk = it.fn_805BED50();
    fn_805BE8FC(this, __Data_unk(d), curves, 10);
    d.mChunk = d.fn_805BECA0();
    fn_805BE8FC(this, __Data_unk(d), curves, 11);
    d.mChunk = d.fn_805BECA0();
    fn_805BE8FC(this, __Data_unk(d), curves, 12);

    curves->fn_805BF660();
    return curves;
}

// inferred: basic_string::reserve was instantiated by the original file (its message is in the
// string pool between "" and the messages of do_replace); the weak copy is dropped by the linker
template void std::string::reserve(unsigned long);
