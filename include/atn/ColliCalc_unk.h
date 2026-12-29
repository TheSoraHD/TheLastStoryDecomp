#ifndef ATN_COLLICALC_UNK_H
#define ATN_COLLICALC_UNK_H

#include "atn/ColliBase.h"
#include "atn/ColliData_unk.h"

// inferred: queries of a sphere, a capsule and a swept sphere against the loaded collision data
// (atn/ColliCalc_unk.cpp): fill up to max results and return the number of hits
extern "C" int fn_80059B5C(atn::ColliResult_unk* results, int max, const atn::ColliSphereShape_unk* s,
                           ColliObjData_unk* object, const atn::Matrix3x4* mtx, unsigned int mask, int attr);
extern "C" int fn_8005A084(atn::ColliResult_unk* results, int max, const atn::ColliCapsuleShape_unk* c,
                           ColliObjData_unk* object, const atn::Matrix3x4* mtx, unsigned int mask, int attr);
extern "C" int fn_8005A5AC(atn::ColliResult_unk* results, int max, const atn::ColliCapsuleShape_unk* b,
                           ColliObjData_unk* object, const atn::Matrix3x4* mtx, unsigned int mask, int attr);
extern "C" int fn_8005AAD4(atn::ColliResult_unk* results, int max, const atn::ColliSphereShape_unk* s,
                           ColliTreeHeader_unk* tree, unsigned int mask, int attr);
extern "C" int fn_8005AD74(atn::ColliResult_unk* results, int max, const atn::ColliCapsuleShape_unk* c,
                           ColliTreeHeader_unk* tree, unsigned int mask, int attr);
extern "C" int fn_8005B05C(atn::ColliResult_unk* results, int max, const atn::ColliCapsuleShape_unk* b,
                           ColliTreeHeader_unk* tree, unsigned int mask, int attr);

#endif
