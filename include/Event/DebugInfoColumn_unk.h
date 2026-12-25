#ifndef EVENT_DEBUGINFOCOLUMN_UNK_H
#define EVENT_DEBUGINFOCOLUMN_UNK_H

// Element of the tables of Event/DebugInfo_unk.h. A header of its own: Event/DebugInfo_unk.cpp specializes
// the clear() of its vector before the inline functions of the table use it.
#include "std/vector_string.h"

namespace Event {

// inferred: column of the debug display: texts of the rows (0x14 bytes; destructor inlined in the
// destructor of Event::Manager). Names invented.
struct DebugInfoColumn_unk {
    DebugInfoColumn_unk() : m00(0), m10(-1) {} // inferred: weak copy 0x80223DDC (Event/DebugInfo_unk.cpp)
    inline DebugInfoColumn_unk(const DebugInfoColumn_unk& x); // inferred: defined in Event/DebugInfoColumnInl_unk.h
    inline ~DebugInfoColumn_unk();
    const void* m00; // inferred: key of the row (an action, 0 for none; compared unsigned)
    std::vector<std::string> mTexts; // 0x04
    int m10;
};

} // namespace Event

#endif
