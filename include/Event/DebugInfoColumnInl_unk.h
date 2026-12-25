#ifndef EVENT_DEBUGINFOCOLUMNINL_UNK_H
#define EVENT_DEBUGINFOCOLUMNINL_UNK_H

#include "Event/DebugInfoColumn_unk.h"

// inferred: copy constructor and destructor of the rows of the debug tables, in a file of their own: in
// Event/DebugInfo_unk.cpp their weak copies (0x802212C4, 0x8022144C) are behind the ones of fn_8022051C and not behind
// the first function that uses them (0x80220168), so they are defined there
namespace Event {

inline DebugInfoColumn_unk::DebugInfoColumn_unk(const DebugInfoColumn_unk& x) : m00(x.m00), mTexts(x.mTexts), m10(x.m10) {}
inline DebugInfoColumn_unk::~DebugInfoColumn_unk() {}

} // namespace Event

#endif
