#ifndef ATN_DEBUGMESSAGES_UNK_H
#define ATN_DEBUGMESSAGES_UNK_H

#include "std/msl_common.h"
#include "std/new.h"
#include "gmk/MerchantString_unk.h"

// inferred: one line of the message list (0x88 bytes)
struct DebugMessage_unk {
    DebugMessage_unk();
    ~DebugMessage_unk();
    gmk::MerchantString_unk mText;
    int mTimer;          // 0x80: frames left
    unsigned int mColor; // 0x84
};

// inferred: on-screen debug messages (atn/FileUtil_unk.cpp; singleton lbl_8087EEB8); names invented
struct DebugMessages_unk {
    DebugMessages_unk() : mCount(0) {}
    void Add_unk(const char* text, unsigned int color) {
        if (mCount < 64) {
            DebugMessage_unk msg;
            msg.mTimer = 300;
            msg.mColor = color;
            msg.mText.Set_unk(text);
            new (&mMessages[mCount]) DebugMessage_unk(msg);
            mCount++;
        }
    }
    void fn_800697D8(const char* text); // inferred: red message
    void fn_800698DC(const char* path); // inferred: "LoadError: " + path (after "dvdroot")
    void fn_80069D48(const char* text); // inferred: yellow message
    void fn_80069E50(int draw);         // inferred: draws and ages the messages

    unsigned int mCount;
    DebugMessage_unk mMessages[64];
};

extern "C" DebugMessages_unk* lbl_8087EEB8;

extern "C" void fn_800696C8(); // inferred: creates the instance

#endif
