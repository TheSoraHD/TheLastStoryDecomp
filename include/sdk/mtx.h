#ifndef SDK_MTX_H
#define SDK_MTX_H

// Matrix, vector and quaternion functions of the RVL SDK used by the game and not declared in math/Vec.h
// (prototypes as in libs/RVL_SDK/include/revolution/mtx, with the vector types of the engine)
#include "math/Vec.h"

extern "C" {
void PSMTXIdentity(Mtx m);
void PSMTXConcatArray(const Mtx a, const Mtx* srcBase, Mtx* dstBase, unsigned int count);
void PSMTXTranspose(const Mtx src, Mtx xPose);
unsigned int PSMTXInverse(const Mtx src, Mtx inv);
unsigned int PSMTXInvXpose(const Mtx src, Mtx invX);
void PSMTXRotAxisRad(Mtx m, const atn::Vector3* axis, float rad);
void PSMTXTrans(Mtx m, float x, float y, float z);
void PSMTXScale(Mtx m, float x, float y, float z);
void PSMTXMultVecArray(const Mtx m, const atn::Vector3* src, atn::Vector3* dst, unsigned int count);

void PSMTX44Concat(const float a[4][4], const float b[4][4], float ab[4][4]);
void PSMTX44MultVecArray(const float m[4][4], const atn::Vector3* src, atn::Vector3* dst, unsigned long count);

void C_MTXLookAt(Mtx m, const atn::Vector3* camPos, const atn::Vector3* camUp, const atn::Vector3* target);
void C_MTXPerspective(float m[4][4], float fovy, float aspect, float n, float f);
void C_MTXOrtho(float m[4][4], float t, float b, float l, float r, float n, float f);

float PSVECDotProduct(const atn::Vector3* a, const atn::Vector3* b);

void C_QUATMtx(atn::Quaternion_unk* q, const Mtx m);
void C_QUATRotAxisRad(atn::Quaternion_unk* q, const atn::Vector3* axis, float rad);
void C_QUATSlerp(const atn::Quaternion_unk* p, const atn::Quaternion_unk* q, atn::Quaternion_unk* r, float t);
}

#endif
