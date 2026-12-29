#ifndef GAME_MENUHELPERS_UNK_H
#define GAME_MENUHELPERS_UNK_H

#include "atn/D2A_Common.h"
#include "atn/D3Anime.h"
#include "atn/Util_unk.h"

// Small steps on the d2anime layouts that the menus repeat (names invented). Static, so that the units that do not use
// one of them emit nothing.

// inferred: layout of a task, and task of an anime shown on a model
static inline atn::D2A_Layout_unk* LayoutOf_unk(atn::D2A_Task* task) {
    return &task->mData.m10;
}
static inline atn::D2A_Task* GetD2A_unk(atn::D3Anime* anime) {
    return (atn::D2A_Task*)anime->GetTask();
}

// inferred: sets a value, a value by index or the text of the pane `name`
static inline void SetPaneFloat_unk(atn::D2A_Layout_unk* layout, const char* name, float value) {
    layout->fn_801FECE0(fn_800DC6B4(name), value);
}
static inline void SetPaneValue_unk(atn::D2A_Layout_unk* layout, const char* name, int index, float value) {
    layout->fn_801FED24(fn_800DC6B4(name), index, value);
}
static inline void SetPaneText_unk(atn::D2A_Layout_unk* layout, const char* name, const wchar_t* text) {
    layout->fn_801FEE08(fn_800DC6B4(name), text);
}
// codegen: the text by reference, read after the hash of the name (registers of the calls)
static inline void SetPaneTextRef_unk(atn::D2A_Layout_unk* layout, const char* name, const wchar_t* const& text) {
    layout->fn_801FEE08(fn_800DC6B4(name), text);
}
// codegen: the same on a task, with the layout taken first (register order of some calls)
static inline void SetTaskText_unk(atn::D2A_Task* task, const char* name, const wchar_t* text) {
    atn::D2A_Layout_unk* layout = &task->mData.m10;
    layout->fn_801FEE08(fn_800DC6B4(name), text);
}

// inferred: rectangle of the pane `name`
static inline atn::D2A_DrawRect GetPaneRect_unk(atn::D2A_Task* task, const char* name) {
    return task->fn_801F4E8C(fn_800DC6B4(name));
}

// inferred: the anime got to its last frame
static inline bool IsAnimeEnd_unk(atn::D2A_Task* anime) {
    float last = anime->mData.mEndFrame;
    return anime->mFrame >= last;
}

// inferred: another value by index of the pane `name`
static inline void SetPaneValue2_unk(atn::D2A_Layout_unk* layout, const char* name, int index, float value) {
    layout->fn_801FEDBC(fn_800DC6B4(name), index, value);
}

#endif
