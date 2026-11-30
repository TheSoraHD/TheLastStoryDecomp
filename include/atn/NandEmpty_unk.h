#ifndef ATN_NANDEMPTY_UNK_H
#define ATN_NANDEMPTY_UNK_H

namespace atn {
// inferred: fixed-size path (0x100 bytes) with an empty destructor (weak copy 0x800A2D20, kept in
// atn/NandManager.cpp; local object of gmk Em001Necromancer 0x80244BC4); name invented
struct NandEmpty_unk {
    NandEmpty_unk(const char* str);
    ~NandEmpty_unk();
    NandEmpty_unk& operator=(const char* str);
    const char* c_str() const;
    char mStr[0x100];
};
} // namespace atn

#endif
