#ifndef ATN_D2A_LAYOUTVALUE_UNK_H
#define ATN_D2A_LAYOUTVALUE_UNK_H

// inferred: values of the panes of a layout by name (file name invented)
#include "atn/D2A_Task.h"
#include "atn/Util_unk.h"

// inferred: weak copies 0x803D6EF0-0x803D70B4 of game/GameUI.cpp
inline void* atn::D2A_Task::GetTrack_unk(const char* name) {
    return mData.m10.fn_801FEB9C(name);
}
inline void atn::D2A_Task::SetLayoutValue_unk(const char* name, float value) {
    mData.m10.fn_801FECE0(fn_800DC6B4(name), value);
}
inline void atn::D2A_Task::SetLayoutValue_unk(const char* name, int index, float value) {
    mData.m10.fn_801FED24(fn_800DC6B4(name), index, value);
}
inline void atn::D2A_Task::SetLayoutText_unk(const char* name, const wchar_t* text) {
    mData.m10.fn_801FEE08(fn_800DC6B4(name), text);
}

// inferred: sets the layout value called `name`, with the layout taken first
static inline void SetLayoutValue_unk(atn::D2A_Layout_unk* layout, const char* name, float value) {
    layout->fn_801FECE0(fn_800DC6B4(name), value);
}

#endif
