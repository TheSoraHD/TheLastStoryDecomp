#ifndef ATN_D2A_MSGPIECE_UNK_H
#define ATN_D2A_MSGPIECE_UNK_H

#include "std/string.h"

// inferred: piece of a line of text: a string or an icon (mIcon >= 0) (atn/D2A_Manager.cpp, atn/D2A_Message.cpp); name invented
// codegen: a class template: the copies of its constructor and destructor go with those of the members of std::wstring
// (0x801F18F4, between clear and size), and MWCC puts the copies of ordinary inline functions first
template <class T>
struct D2A_MsgPieceT_unk {
    D2A_MsgPieceT_unk() {}
    std::basic_string<T> mText;
    int mIcon; // 0x0C
};
typedef D2A_MsgPieceT_unk<wchar_t> D2A_MsgPiece_unk;

// inferred: splits a line in pieces of text and icons (atn/D2A_Manager.cpp)
extern "C" void fn_801F1658(std::vector<D2A_MsgPiece_unk>* pieces, std::basic_string<wchar_t>* line);

#endif
