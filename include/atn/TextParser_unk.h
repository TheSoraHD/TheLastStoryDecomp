#ifndef ATN_TEXTPARSER_UNK_H
#define ATN_TEXTPARSER_UNK_H

#include "std/string.h"

// inferred: reader of the tagged text files ("<Name args...>", "</Name>", "<!-- -->"); token type 1
// opens a block, 2 closes it, 3 is the text after a block, 4 a comment (atn/WordWrap_unk.cpp, functions
// 0x800E0CF0-0x800E1A48; used by atn/EffectSequencer_unk.cpp; names invented)
struct TextParser_unk {
    TextParser_unk(void* data, void* size); // inferred: size passed as a pointer-sized word

    const char* mData;
    unsigned int mSize;
    unsigned int mPos;
    std::string mName;  // 0x0C
    std::string mLast;  // 0x18
    char mBuf[0x100];   // 0x24
    int mType;          // 0x124
    int mClosed;        // 0x128: inferred: the last block was "<Name/>"

    int GetType_unk() { return mType; } // inferred: weak copy 0x80243EF0
    int fn_800E0D54();                   // inferred: true while there is text left
    void fn_800E0D70();                  // inferred: next token
    std::string* fn_800E0F84();          // inferred: name of the current block
    std::string* fn_800E114C(int);       // inferred: argument of the current block
    void fn_800E1374();                  // inferred: skips the spaces and the declarations
};

#endif
