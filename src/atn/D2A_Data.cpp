#include "atn/D2A_Data.h"
#include "atn/D2A_Common.h"
#include "atn/D2A_Texture.h"
#include "atn/D2A_Frame.h"
#include "atn/D2A_Line.h"
#include "atn/D2A_Reference.h"
#include "atn/D2A_Window.h"
#include "atn/D2A_Message.h"
#include "std/new.h"
#include "std/string_members.h"

// inferred: functions of other d2anime classes (automatic names)

namespace atn {


D2A_Data::D2A_Data() : mEndFrame(1.0f), m60(0.0f), m64(-1.0f), m9C(0), mA0(0), mA4(0) {}

D2A_Name_unk::~D2A_Name_unk() {}

// inferred: evaluates a track at frame 0 (inline helper, name invented)
inline void UpdateTrack_unk(D2A_Track_unk* track) {
    track->mValues[0] = track->mTables[0].fn_801F0544(0);
}

// inferred: releases the animation tracks (inline helper, name invented)
inline void ReleaseTracks_unk(D2A_Layout_unk* layout, D2A_Buffer_unk<D2A_Track_unk>* tracks) {
    for (unsigned int i = 0; i < tracks->mCount; i++) {
        layout->fn_801FE89C(&tracks->mData[i]);
    }
}

D2A_Data::~D2A_Data() {
    vf14();
    ReleaseTracks_unk(&m10, &mTracks);
    mTracks.Clear();
}

void D2A_Data::fn_801EF15C(unsigned int textures, unsigned int messages, unsigned int frames, unsigned int lines,
                           unsigned int references, unsigned int windows) {
    unsigned int count = textures + messages + frames + lines + references + windows;
    mElements.Reserve(count, 8);
    unsigned int size = textures * sizeof(D2A_Texture) + messages * sizeof(D2A_Message) +
                        frames * sizeof(D2A_Frame) + lines * sizeof(D2A_Line) +
                        references * sizeof(D2A_Reference) + windows * sizeof(D2A_Window);
    mPool.Init(size);
}

// inferred: function of this file removed by the linker (nothing calls it; name invented). Trace in the original: the
// two "" of D2A_Buffer_unk<D2A_Track_unk>::Alloc are at 0x8087DAD0, just before the literals of fn_801EF15C and much
// before the loader that calls Alloc (atn/D2Anime_unk); only a function that is not inline makes a unit emit them.
void D2A_Data::AllocTracks_unk(unsigned int count) {
    mTracks.Alloc(count);
}

D2A_Common* D2A_Data::fn_801EF36C(int type, unsigned short id) {
    D2A_Common* element = 0;
    switch (type) {
    case 0:
        element = new (mPool.mData + mPool.mUsed) D2A_Texture(this, id);
        mPool.mUsed += sizeof(D2A_Texture);
        break;
    case 1:
        element = new (mPool.mData + mPool.mUsed) D2A_Message(this, id);
        mPool.mUsed += sizeof(D2A_Message);
        break;
    case 2:
        element = new (mPool.mData + mPool.mUsed) D2A_Frame(this, id);
        mPool.mUsed += sizeof(D2A_Frame);
        break;
    case 3:
        element = new (mPool.mData + mPool.mUsed) D2A_Window(this, id);
        mPool.mUsed += sizeof(D2A_Window);
        break;
    case 4:
        element = new (mPool.mData + mPool.mUsed) D2A_Line(this, id);
        mPool.mUsed += sizeof(D2A_Line);
        break;
    case 5:
        element = new (mPool.mData + mPool.mUsed) D2A_Reference(this, id);
        mPool.mUsed += sizeof(D2A_Reference);
        break;
    }
    if (element != 0) {
        element->vf0C();
        mElements.PushBack(element);
    }
    return element;
}

void D2A_Data::vf14() {
    for (int i = 0; i < mElements.Size(); i++) {
        mElements[i]->~D2A_Common();
    }
    mElements.mSize = 0;
    mElements.mCapacity = 0;
    if (mElements.mData != 0) {
        delete[] mElements.mData;
        mElements.mData = 0;
    }
    if (mPool.mData != 0) {
        delete[] mPool.mData;
    }
    mPool.mData = 0;
    mPool.mSize = 0;
    mPool.mUsed = 0;
}

void D2A_Data::vf0C() {
    for (unsigned int i = 0; i < mTracks.mCount; i++) {
        UpdateTrack_unk(&mTracks.mData[i]);
    }

    for (int i = 0; i < mElements.Size(); i++) {
        mElements[i]->vf14();
    }
}

void D2A_Data::vf10() {
    for (int i = 0; i < mElements.Size(); i++) {
        mElements[i]->vf18();
    }
}

int D2A_Data::fn_801EF9B4() {
    for (int i = 0; i < mElements.Size(); i++) {
        if (mElements[i]->vf1C()) {
            return 1;
        }
    }
    return 0;
}

D2A_Common* D2A_Data::fn_801EFA38(unsigned int id) {
    for (int i = 0; i < mElements.Size(); i++) {
        D2A_Common* element = mElements[i];
        if (id == element->mId) {
            return element;
        }
    }
    return 0;
}

D2A_Common* D2A_Data::fn_801EFA78(unsigned int id) {
    for (int i = 0; i < mElements.Size(); i++) {
        D2A_Common* element = mElements[i];
        if (id == element->m04) {
            return element;
        }
    }
    return 0;
}

D2A_Track_unk::D2A_Track_unk() {}

void D2A_Data::fn_801EFB00() {
    float end = 1.0f;
    for (int i = 0; i < mElements.Size(); i++) {
        D2A_Common* element = mElements[i];
        if (element->mType != 5) {
            float t = element->m18;
            if (end < t) {
                end = t;
            }
        }
    }
    mEndFrame = end;
}

} // namespace atn
