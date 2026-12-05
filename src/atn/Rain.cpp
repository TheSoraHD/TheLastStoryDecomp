#include "atn/GXDecl.h"
#include "atn/ColliManager_unk.h"
#include "atn/GraphicsDevice.h"
#include "atn/Memory.h"
#include "math/Vec.h"
#include "atn/RenderManager.h"
#include "atn/IRender.h"
#include "atn/Lerp_unk.h"
#include "atn/Rain.h"

extern "C" int rand();

// inferred: GX functions not in atn/GXDecl.h (enums as int)
extern "C" {
void GXClearVtxDesc();
void GXSetVtxAttrFmt(int fmt, int attr, int cnt, int type, unsigned char frac);
void GXSetVtxDesc(int attr, int type);
void GXSetChanMatColor(int chan, GXColor color);
void GXSetChanAmbColor(int chan, GXColor color);
void GXSetCurrentMtx(unsigned int id);
void GXLoadPosMtxImm(const Mtx m, unsigned int id);
void GXLoadNrmMtxImm(const Mtx m, unsigned int id);
void GXSetTevKColor(int id, GXColor color);
void GXSetTevKColorSel(int stage, int sel);
void GXSetTevKAlphaSel(int stage, int sel);
void GXSetTevColorIn(int stage, int a, int b, int c, int d);
void GXSetTevAlphaIn(int stage, int a, int b, int c, int d);
void GXSetTevColorOp(int stage, int op, int bias, int scale, unsigned char clamp, int outReg);
void GXSetTevAlphaOp(int stage, int op, int bias, int scale, unsigned char clamp, int outReg);
void GXSetPointSize(unsigned char size, int texOffsets);
void GXSetLineWidth(unsigned char width, int texOffsets);
void GXEnableTexOffsets(int coord, unsigned char line, unsigned char point);
void GXBegin(int type, int fmt, unsigned short count);
void PSMTXInverse(const Mtx src, Mtx inv);
void PSMTXTranspose(const Mtx src, Mtx xpose);
}

// inferred: write gather pipe of the GX FIFO
union PPCWGPipe_unk {
    float f;
    unsigned int u;
};
#define GXWGFifo (*(volatile PPCWGPipe_unk*)0xCC008000)

// inferred: GXPosition3f32 of the SDK (inline)
inline void GXPosition3f32_unk(float x, float y, float z) {
    GXWGFifo.f = x;
    GXWGFifo.f = y;
    GXWGFifo.f = z;
}

// inferred: render state and debug menu functions (automatic names)
namespace atn {
struct GraphicsDevice_unk;
}
extern "C" atn::GraphicsDevice_unk* lbl_8087EEE0;
// inferred: ray test against the map (start, end, hit), returns nonzero on hit
struct ColliManager_unk;
extern "C" ColliManager_unk* lbl_8087EE98;
extern "C" void* fn_8008937C(void* parent, const char* name);
extern "C" void fn_800874C8(void* group, const char* name, int* value, int arg3, int max, int step, void* func,
                            void* arg);
extern "C" void fn_8008771C(void* group, const char* name, float* value, float min, float max, float step, void* func,
                            void* arg);
extern "C" void fn_80087E9C(void* group, const char* name, float* value, float min, float max, float step, void* func,
                            void* arg); // inferred: 3D vector
extern "C" void fn_80088AF4(void* group, const char* name, float* value, float min, float max, float step, void* func,
                            void* arg); // inferred: color

// inferred: draws the drops as lines (1) or points (0)
static int sRainLines = 1;

namespace atn {

// inferred: linear interpolation (the template is in math/Vec.h; float overload, name invented)
inline float Lerp_unk(float a, float b, float t) {
    return t * (b - a) + a;
}

// inferred: random value in [min, max] with a step of 1/1000 (inline, name invented)
inline float RandRange_unk(float min, float max) {
    return (max - min) * ((float)(rand() % 1001) / 1000.0f) + min;
}

inline GXColor ToGXColor_unk(const RainColor_unk& c) {
    GXColor gx;
    gx.r = (unsigned char)(255.0f * c.r);
    gx.g = (unsigned char)(255.0f * c.g);
    gx.b = (unsigned char)(255.0f * c.b);
    gx.a = (unsigned char)(255.0f * c.a);
    return gx;
}

Rain::Rain() {
    mDrops.mCapacity = 0;
    mDrops.mCount = 0;
    mDrops.mData = 0;
    mDirection.x = 0.25f;
    mDirection.y = -1.0f;
    mDirection.z = 0.0f;
    mColor.r = 0.2f;
    mColor.g = 0.3f;
    mColor.b = 0.4f;
    mColor.a = 0.5f;
    mCount = -1;
    mMinSpeed = 3.0f;
    mMaxSpeed = 5.0f;
    mSize = 2.5f;
    mLength = 2.5f;
    mLengthVar = 1.0f;
}

Rain::~Rain() {}

void Rain::fn_800B1C1C() {
    atn::RenderManager::instance_->AddRender(this, 8, -1.0f);
}


void Rain::vf10(RenderManager* camera) {
    if (camera->m2F8 == 8) {
        fn_800B1C44(camera);
        return;
    }
}

void Rain::fn_800B1C44(RenderManager* camera) {
    if (this->mCount <= 0) {
        return;
    }
    atn::GraphicsDevice_unk* rs = lbl_8087EEE0;
    rs->fn_80076760(8, 1);
    rs->fn_80076760(9, 2);
    rs->fn_80076760(10, 0);
    rs->fn_80076760(6, 0);
    rs->fn_800761A8();
    GXClearVtxDesc();
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxDesc(9, 1);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 1, 0, 2);
    GXSetChanMatColor(4, ToGXColor_unk(this->mColor));
    GXSetChanAmbColor(4, ToGXColor_unk(RainColor_unk(1.0f, 1.0f, 1.0f, 1.0f)));
    GXSetCurrentMtx(0);
    Matrix3x4 view(camera->mCamera.mView);
    GXLoadPosMtxImm(view.m, 0);
    Matrix3x4 normal(view);
    PSMTXInverse(normal.m, normal.m);
    PSMTXTranspose(normal.m, normal.m);
    GXLoadNrmMtxImm(normal.m, 0);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetNumIndStages(0);
    GXSetTevKColor(0, ToGXColor_unk(this->mColor));
    GXSetTevKColorSel(0, 0xC);
    GXSetTevKAlphaSel(0, 0x1C);
    GXSetTevColorIn(0, 0xF, 0xF, 0xF, 0xA);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevDirect(0);
    GXSetTevAlphaIn(0, 7, 7, 7, 5);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    float size = 6.0f * this->mSize;
    float max = (255.0f <= size) ? 255.0f : size;
    float clamped = (0.0f >= max) ? 0.0f : max;
    int width = (int)clamped;
    GXSetPointSize(width, 4);
    GXSetLineWidth(width, 4);
    GXEnableTexOffsets(0, 0, 1);
    GXSetBlendMode(1, 4, 5, 3);
    if (sRainLines == 0) {
        GXBegin(0xB8, 0, this->mCount);
        for (unsigned int i = 0; i < this->mCount; i++) {
            GXPosition3f32_unk(this->mDrops[i].mPos.x, this->mDrops[i].mPos.y,
                               this->mDrops[i].mPos.z);
        }
    } else {
        GXBegin(0xA8, 0, this->mCount * 2);
        for (unsigned int i = 0; i < this->mCount; i++) {
            RainDrop_unk* drop = &this->mDrops[i];
            Vector3 pos(drop->mPos);
            Vector3 end = pos + this->mDirection * this->mLength;
            GXPosition3f32_unk(pos.x, pos.y, pos.z);
            GXPosition3f32_unk(end.x, end.y, end.z);
        }
    }
}

void Rain::fn_800B2180() {
    mDrops.Resize_unk(mCount);
    for (int i = 0; i < mCount; i++) {
        fn_800B257C(&mDrops.mData[i], 1);
    }
}

void Rain::fn_800B23C8(void* menu) {
    void* group = fn_8008937C(menu, "RainDrops");
    fn_800874C8(group, "Count", &mCount, 0, mCount, 1, 0, 0);
    fn_80088AF4(group, "Color", &mColor.r, -255.0f, 255.0f, 0.1f, 0, 0);
    fn_80087E9C(group, "Direction", &mDirection.x, -1.0f, 1.0f, 0.1f, 0, 0);
    fn_8008771C(group, "Min Spd", &mMinSpeed, 0.0f, 1000.0f, 0.01f, 0, 0);
    fn_8008771C(group, "Max Spd", &mMaxSpeed, 0.0f, 1000.0f, 0.01f, 0, 0);
    fn_8008771C(group, "Size", &mSize, 1.0f, 42.0f, 1.0f / 6.0f, 0, 0);
    fn_8008771C(group, "Length", &mLength, 0.0f, 42.0f, 1.0f / 6.0f, 0, 0);
    fn_8008771C(group, "Length Var", &mLengthVar, 0.0f, 42.0f, 1.0f / 6.0f, 0, 0);
    fn_80087E9C(group, "Area Min", &mArea.mMin.x, -10000.0f, 10000.0f, 0.1f, 0, 0);
    fn_80087E9C(group, "Area Max", &mArea.mMax.x, -10000.0f, 10000.0f, 0.1f, 0, 0);
}

// NONMATCHING: 89.93% - stack slots and scheduling of the vector temporaries of the ray test
void Rain::fn_800B257C(RainDrop_unk* drop, int randomY) {
    float x = RandRange_unk(mArea.mMin.x, mArea.mMax.x);
    float y = mArea.mMax.y;
    float z = RandRange_unk(mArea.mMin.z, mArea.mMax.z);
    Vector3 down = mDirection * 1000.0f;
    Vector3 pos(x, y, z);
    Vector3 up = mDirection * 250.0f;
    Vector3 top(x, y, z);
    Vector3 hit;
    if (lbl_8087EE98->fn_8004ECC0(&hit, &(top - up), &(pos + down), 0x80000000, 0, 0) == 0) {

        drop->mFloor = mArea.mMin.y;
    } else {
        drop->mFloor = (hit.y >= mArea.mMin.y) ? hit.y : mArea.mMin.y;
    }
    drop->mPos = Vector3(x, y, z);
    drop->mSpeed = RandRange_unk(mMinSpeed, mMaxSpeed);
    float var = 0.5f * mLengthVar;
    float length = mLength + RandRange_unk(-0.5f * mLengthVar, var);
    length = (42.0f <= length) ? 42.0f : length;
    drop->mLength = (0.0f >= length) ? 0.0f : length;
    if (randomY) {
        float h = drop->mPos.y - drop->mFloor;
        drop->mPos.y = mDirection.y * (h * ((float)(rand() % 1001) / 1000.0f)) + drop->mPos.y;
    }
}

// NONMATCHING: 67.3% - values interpolated into locals and stored at the end (the original loads every
// field of a/b before storing the colour, the speeds and the direction); left: scheduling and spills of
// the float registers, the dead `cmpw` of the two counts and 0x20 bytes more of stack in the original
void Rain::fn_800B28F8(Rain* a, Rain* b, float t) {
    int count = (int)Lerp_unk((float)a->mCount, (float)b->mCount, t);
    mCount = count;
    mCount = (count < (int)mDrops.mCapacity) ? count : (int)mDrops.mCapacity;
    mArea.mMin = Lerp_unk<Vector3>(a->mArea.mMin, b->mArea.mMin, t);
    Vector3 max = Lerp_unk<Vector3>(a->mArea.mMax, b->mArea.mMax, t);
    RainColor_unk color = Lerp_unk(a->mColor, b->mColor, t);
    float minSpeed = Lerp_unk(a->mMinSpeed, b->mMinSpeed, t);
    float maxSpeed = Lerp_unk(a->mMaxSpeed, b->mMaxSpeed, t);
    float size = Lerp_unk(a->mSize, b->mSize, t);
    float length = Lerp_unk(a->mLength, b->mLength, t);
    float lengthVar = Lerp_unk(a->mLengthVar, b->mLengthVar, t);
    Vector3 dir = Lerp_unk<Vector3>(a->mDirection, b->mDirection, t);
    mArea.mMax = max;
    mColor = color;
    mMinSpeed = minSpeed;
    mMaxSpeed = maxSpeed;
    mSize = size;
    mLength = length;
    mLengthVar = lengthVar;
    mDirection = dir;
}

void Rain::fn_800B2D2C() {
    for (int i = 0; i < mCount; i++) {
        RainDrop_unk* drop = &mDrops.mData[i];
        Vector3 step = mDirection * drop->mSpeed;
        drop->mPos += step;
        float y = drop->mPos.y - drop->mFloor;
        if (y < drop->mLength) {
            drop->mLength = y;
            if (y < 0.1f) {
                fn_800B257C(drop, 0);
            }
        }
    }
}

} // namespace atn
