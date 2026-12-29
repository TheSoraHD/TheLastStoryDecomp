// atn/LightUtil_unk.cpp: lista de luces de la escena y seleccion de las luces de un modelo
// (nombre de fichero inventado).
#include "atn/Light_unk.h"
#include "atn/Memory.h"


LightSet_unk::LightSet_unk() {
    Clear_unk();
}

void LightSet_unk::fn_80079EFC(Light_unk* light, float dist) {
    int pos = -1;
    for (int i = 0; i < mCount; i++) {
        if (dist < mDist[i]) {
            pos = i;
            break;
        }
    }
    if (pos != -1) {
        for (int i = 3; i > pos; i--) {
            mLight[i] = mLight[i - 1];
            mDist[i] = mDist[i - 1];
        }
        mLight[pos] = light;
        mDist[pos] = dist;
        if (mCount < 4) {
            mCount++;
        }
    } else if (mCount < 4) {
        mLight[mCount] = light;
        mDist[mCount] = dist;
        mCount++;
    }
}

LightList_unk* lbl_8087EEF8;

// inferred: creates the light list
extern "C" void fn_8007A100() {
    lbl_8087EEF8 = new ((MemoryTag)6, "", "", 0) LightList_unk;
}

// codegen: erase of one element of the vector (an inline erase with the count of the elements moved
// in a local: the size accessor in the check gives the reload of mSize of the original)
static inline void EraseAt_unk(LightList_unk* v, int index) {
    Light_unk* dst = v->begin() + index;
    Light_unk* end = v->end();
    int n = end - dst - 1;
    if (n != 0) {
        for (Light_unk* src = dst + 1; src < end; src++, dst++) {
            *dst = *src;
        }
    }
    v->mSize--;
}

void LightList_unk::fn_8007A154(int index) {
    if (index < 0 || (int)size() <= index) {
        return;
    }
    EraseAt_unk(this, index);
}

// The unsigned index makes MWCC increment i before the offset, as in the original
LightSet_unk LightSet_unk::fn_8007A36C(LightList_unk* list, const atn::Vector3& pos, float radius, int arg) {
    LightSet_unk set;
    int n = 4;
    if (list->mSize <= 4) {
        n = list->mSize;
    }
    for (int i = 0; i < n; i++) {
        Light_unk* light = &list->mData[(unsigned int)i];
        if (light->mType != 0) {
            set.fn_80079EFC(light, 0.0f);
        }
    }
    return set;
}

// unsigned index as in fn_8007A36C
LightSet_unk LightSet_unk::fn_8007A41C(LightList_unk* list) {
    LightSet_unk set;
    int n = 4;
    if (list->mSize <= 4) {
        n = list->mSize;
    }
    for (int i = 0; i < n; i++) {
        Light_unk* light = &list->mData[(unsigned int)i];
        if (light->mType != 0) {
            set.fn_80079EFC(light, 0.0f);
        }
    }
    return set;
}

void LightList_unk::fn_8007A4CC() {
    for (unsigned int i = 0; i < mSize; i++) {
        mData[i].fn_800795DC();
    }
}
