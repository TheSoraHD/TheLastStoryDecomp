#ifndef ATN_COLLITEST_UNK_H
#define ATN_COLLITEST_UNK_H

#include "atn/ColliBase.h"
#include "atn/ColliLine_unk.h"
#include "atn/Segment_unk.h"
#include "atn/Sphere.h"
#include "math/Vec.h"

// Shape tests of the collision engine (atn/ColliTest_unk.cpp; file name invented).

// inferred: squared distance from a point to a line / to a segment; out: the closest point of it
extern "C" float fn_80050900(const atn::Vector3* p, const ColliLine_unk* line, atn::Vector3* out);
extern "C" float fn_80050A1C(const atn::Vector3* p, const Segment_unk* seg, atn::Vector3* out);

// Tests without a result; nonzero when the shapes touch.
extern "C" int fn_80051A88(const atn::Sphere* a, const atn::Sphere* b);
extern "C" int fn_80051B14(const atn::Sphere* s, const atn::ColliCapsuleShape_unk* c);
extern "C" int fn_80051B70(const Segment_unk* seg, const atn::Sphere* s);
extern "C" int fn_80051BC4(const Segment_unk* seg, const atn::ColliCapsuleShape_unk* c);
extern "C" int fn_80051C10(const atn::ColliCapsuleShape_unk* sweep, const atn::Sphere* s);
extern "C" int fn_80051CD8(const atn::Sphere* s, const atn::ColliBoxShape_unk* box);
extern "C" int fn_80051E90(const Segment_unk* seg, const atn::ColliBoxShape_unk* box);
extern "C" int fn_800520F0(const atn::ColliCapsuleShape_unk* sweep, const atn::ColliBoxShape_unk* box);

// Tests that fill `r`; nonzero on a hit. The first shape is the query: a sphere, a segment or a swept sphere.
extern "C" int fn_800523A0(atn::ColliResult_unk* r, const atn::Sphere* s, const atn::Sphere* sphere);
extern "C" int fn_8005256C(atn::ColliResult_unk* r, const atn::Sphere* s, const atn::ColliCapsuleShape_unk* c);
extern "C" int fn_8005361C(atn::ColliResult_unk* r, const Segment_unk* seg, const atn::Sphere* sphere);
extern "C" int fn_80053BD0(atn::ColliResult_unk* r, const Segment_unk* seg, const atn::ColliCapsuleShape_unk* cap);
extern "C" int fn_8005454C(atn::ColliResult_unk* r, const Segment_unk* seg, const atn::ColliBoxShape_unk* box);
extern "C" int fn_800551BC(atn::ColliResult_unk* r, const atn::ColliCapsuleShape_unk* sweep,
                           const atn::Sphere* sphere);
extern "C" int fn_80055810(atn::ColliResult_unk* r, const atn::ColliCapsuleShape_unk* sweep,
                           const atn::ColliCapsuleShape_unk* cap);

#endif
