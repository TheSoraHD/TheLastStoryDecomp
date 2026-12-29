#ifndef ATN_D2A_LAYOUTVALUE_UNK_H
#define ATN_D2A_LAYOUTVALUE_UNK_H

// inferred: value of a pane of a layout by name (file name invented)
#include "atn/D2A_Data.h"
#include "atn/Util_unk.h"

// inferred: sets the layout value called `name` (as atn::D2A_Task::SetLayoutValue_unk of game/GameUI.cpp,
// with the layout taken first)
static inline void SetLayoutValue_unk(atn::D2A_Layout_unk* layout, const char* name, float value) {
    layout->fn_801FECE0(fn_800DC6B4(name), value);
}

#endif
