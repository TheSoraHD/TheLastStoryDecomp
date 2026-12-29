#ifndef ATN_COLLITEST_UNK_H
#define ATN_COLLITEST_UNK_H

#include "atn/ColliBase.h"
#include "atn/ColliLine_unk.h"
#include "atn/Segment_unk.h"
#include "atn/Sphere.h"

// inferred: shape tests of the collision engine (atn/ColliTest_unk.cpp); names invented by the
// address. The query shape goes first: a sphere, a segment, or a capsule when its radius counts
// (a sphere swept along the segment).

// inferred: squared distance from a point to a line and to a segment, and between two lines; out:
// the closest points (may be null)
extern "C" float fn_80050900(const atn::Vector3* p, const ColliLine_unk* line, atn::Vector3* out);
extern "C" float fn_80050A1C(const atn::Vector3* p, const Segment_unk* seg, atn::Vector3* out);
extern "C" float fn_80050C38(const ColliLine_unk* a, const ColliLine_unk* b, atn::Vector3* out);

// inferred: nonzero when the two shapes touch
extern "C" int fn_80051A88(const atn::Sphere* a, const atn::Sphere* b);
extern "C" int fn_80051B14(const atn::Sphere* s, const atn::ColliCapsuleShape_unk* c);
extern "C" int fn_80051B70(const Segment_unk* seg, const atn::Sphere* s);
extern "C" int fn_80051BC4(const Segment_unk* seg, const atn::ColliCapsuleShape_unk* c);
extern "C" int fn_80051C10(const atn::ColliCapsuleShape_unk* b, const atn::Sphere* s);
extern "C" int fn_80051CD8(const atn::Sphere* s, const atn::ColliBoxShape_unk* box);
extern "C" int fn_80051E90(const Segment_unk* seg, const atn::ColliBoxShape_unk* box);
extern "C" int fn_800520F0(const atn::ColliCapsuleShape_unk* b, const atn::ColliBoxShape_unk* box);

// inferred: nonzero on a hit, filling the result (may be null)
extern "C" int fn_800523A0(atn::ColliResult_unk* r, const atn::Sphere* s, const atn::Sphere* sphere);
extern "C" int fn_8005256C(atn::ColliResult_unk* r, const atn::Sphere* s, const atn::ColliCapsuleShape_unk* c);
extern "C" int fn_80053254(atn::ColliResult_unk* r, const atn::Sphere* s, atn::ColliTriangle_unk* tri);
extern "C" int fn_8005361C(atn::ColliResult_unk* r, const Segment_unk* seg, const atn::Sphere* sphere);
extern "C" int fn_80053BD0(atn::ColliResult_unk* r, const Segment_unk* seg, const atn::ColliCapsuleShape_unk* cap);
extern "C" int fn_80054038(atn::ColliResult_unk* r, const Segment_unk* seg, atn::ColliTriangle_unk* tri);
extern "C" int fn_8005454C(atn::ColliResult_unk* r, const Segment_unk* seg, const atn::ColliBoxShape_unk* box);
extern "C" int fn_800551BC(atn::ColliResult_unk* r, const atn::ColliCapsuleShape_unk* b, const atn::Sphere* sphere);
extern "C" int fn_80055810(atn::ColliResult_unk* r, const atn::ColliCapsuleShape_unk* b,
                           const atn::ColliCapsuleShape_unk* cap);
extern "C" int fn_8005691C(atn::ColliResult_unk* r, const atn::ColliCapsuleShape_unk* b,
                           atn::ColliTriangle_unk* tri);
// inferred: against a triangle placed by mtx, with its bounding radius scaled by scale
extern "C" int fn_8005339C(atn::ColliResult_unk* r, const atn::Sphere* s, const atn::ColliTriangle_unk* tri,
                           const atn::Matrix3x4* mtx, float scale);
extern "C" int fn_80056AE8(atn::ColliResult_unk* r, const atn::ColliCapsuleShape_unk* b,
                           const atn::ColliTriangle_unk* tri, const atn::Matrix3x4* mtx, float scale);

#endif
