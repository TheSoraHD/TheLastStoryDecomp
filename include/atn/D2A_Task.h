#ifndef ATN_D2A_TASK_H
#define ATN_D2A_TASK_H

#include "atn/Task.h"
#include "atn/D2A_Data.h"
#include "atn/LH_Binary.h"

namespace atn {
struct Color;
struct Vector4_unk; // inferred: uv rectangle passed by value to SetParam2_unk (atn/Vector4_unk.h)

// inferred: task that loads and plays a d2anime file (names of the members invented)
class D2A_Task : public Task {
public:
    void fn_801F4728(const char*, atn::D2A_DrawRect*);
    atn::D2A_DrawRect fn_801F4E8C(unsigned int);
    void fn_801F4484();
    void fn_801F465C(int);
    D2A_Task(Task* parent, const char* path, int loop);               // 0x801F407C
    virtual ~D2A_Task();
    virtual int vf0C();  // inferred: loading
    virtual void vf10(); // inferred: update
    virtual void vf14(); // inferred: draw

    void ApplyFrame();                             // 0x801F45F4
    void SetParam1_unk(const char* name, float* v);     // 0x801F4818
    void SetParam2_unk(const char* name, Vector4_unk v);     // 0x801F48C8
    void SetColor_unk(const char* name, unsigned int color);  // 0x801F4998
    void SetColor_unk(const char* name, float r, float g, float b); // 0x801F4AA0
    // inferred: [0,1] channels; the callers copy the whole atn::Color (GameUI fn_803DD90C)
    void SetColor255_unk(const char* name, Color rgb); // 0x801F4B4C
    void SetText_unk(const char* name, const char* text);     // 0x801F4C14: SJIS text
    void SetNumber_unk(const char* name, int value, int digits); // 0x801F4CB4
    void fn_801F4D80(const char* name, const char* path);
    void fn_801F4DDC(const char* name, float arg);
    void fn_801F4E30(const char* name, const char* path);
    D2A_DrawColor GetColor_unk(unsigned int id); // 0x801F4F08
    void GetDrawParams_unk(unsigned int id, D2A_DrawRect* rect, D2A_DrawColor* color, D2A_DrawExtra* extra,
                           void* work); // 0x801F4F84
    void SetFloat_unk(const char* name, float value);
    // inferred: weak copies in game/GameUI (0x803D2A54-style setters); names invented
    void SetFrame_unk(float f) { mFrame = f; }
    void SetSpeed_unk(float s) { mSpeed = s; }
    bool IsEnd_unk() const { // inferred: the frame reached the end frame
        float end = mData.mEndFrame;
        return mFrame >= end;
    }
    float GetFrame_unk() const { return mFrame; }   // inferred: weak copy 0x803CFC64
    void SetEnd_unk() { mFrame = mData.mEndFrame; } // inferred: weak copy 0x803D213C
    void Rewind_unk() { mFrame = 0.0f; }            // inferred: weak copy 0x803D2A54
    // inferred: layout parameters by name (weak copies 0x803D6EF0, 0x803D6EF8, 0x803D6F78, 0x803D70B4 of
    // game/GameUI.cpp), in atn/D2A_LayoutValue_unk.h; game/GameTask.cpp and game/MiniMapTask.cpp have other bodies
    inline void* GetTrack_unk(const char* name);
    inline void SetLayoutValue_unk(const char* name, float value);
    inline void SetLayoutValue_unk(const char* name, int index, float value);
    inline void SetLayoutText_unk(const char* name, const wchar_t* text);

    D2A_Data mData;  // 0x48
    LH_Binary mFile; // 0xF0
    int mState;      // 0xF8
    int mLoop : 1;   // 0xFC
    int mVisible : 1;
    int mPlaying : 1;
    int mRepeat : 1;
    int mLoaded : 1;
    int mPath : 1;
    float mFrame;    // 0x100
    float mSpeed;    // 0x104
    int mBlend;      // 0x108
    int m10C;
};

} // namespace atn

#endif
