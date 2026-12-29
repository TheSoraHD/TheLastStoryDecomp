#ifndef ATN_XSFFILE_UNK_H
#define ATN_XSFFILE_UNK_H

// inferred: XSF files: a list of chunks {size, type, flags}, "XSF@" magic, byte swapped when the magic is
// "@FSX" (atn/XsfParser_unk.cpp reads them, atn/Xsca_unk.cpp walks them). Names invented.

// inferred: chunk header
struct XsfChunk_unk {
    unsigned int mSize;
    unsigned short mType;  // 0x04
    unsigned short mFlags; // 0x06: bit 0: an extended header follows
    unsigned int mExtSize; // 0x08: inferred: size of the extended header
};

// inferred: header check of an XSF file
class XsfFile_unk {
public:
    XsfFile_unk(void* data);
    ~XsfFile_unk();
    void fn_805BEB54();

    unsigned int* mData; // 0x00
    void* m04;
    int mValid;           // 0x08
    int mSwapped;         // 0x0C
    XsfChunk_unk* mFirst; // 0x10
};

// inferred: position in the chunk list
class XsfIter_unk {
public:
    static bool IsValid(XsfChunk_unk* p) { return p != 0 && p->mSize != 0; }
    static unsigned short GetType(XsfChunk_unk* p) { return p != 0 ? p->mType : 0; }
    static unsigned int GetSize(XsfChunk_unk* p) { return p != 0 ? p->mSize : 0; }

    void fn_805BEC68(XsfChunk_unk* p);
    int fn_805BEC70(); // inferred: the chunk has an extended header
    XsfChunk_unk* fn_805BECA0(); // inferred: next chunk of the same level
    XsfChunk_unk* fn_805BED50(); // inferred: first child chunk
    int fn_805BEE04(); // inferred: number of child chunks

    XsfChunk_unk* mChunk;
};

// inferred: byte reverse of a word (name invented)
static inline unsigned int __Swap32_unk(unsigned int x) {
    unsigned int r = x << 24;
    r = __rlwimi(r, x, 8, 24, 31);
    r = __rlwimi(r, x, 24, 16, 23);
    r = __rlwimi(r, x, 8, 8, 15);
    return r;
}

#endif
