#ifndef ATN_RAIN_H
#define ATN_RAIN_H

namespace atn {
class MindowsFolder;
}

#include "math/Vec.h"
#include "atn/Camera_unk.h"
#include "atn/Memory.h"
#include "atn/IRender.h"

struct Frustum_unk;

namespace atn {

// inferred: RGBA color with by-value operators (name invented)
struct RainColor_unk {
    RainColor_unk() {}
    RainColor_unk(float r_, float g_, float b_, float a_) : r(r_), g(g_), b(b_), a(a_) {}
    RainColor_unk operator-(const RainColor_unk& o) const { return RainColor_unk(r - o.r, g - o.g, b - o.b, a - o.a); }
    RainColor_unk operator+(const RainColor_unk& o) const { return RainColor_unk(r + o.r, g + o.g, b + o.b, a + o.a); }
    RainColor_unk operator*(float f) const { return RainColor_unk(r * f, g * f, b * f, a * f); }
    float r, g, b, a;
};

// inferred: one drop (0x18 bytes)
struct RainDrop_unk {
    RainDrop_unk() {}
    Vector3 mPos;  // 0x00
    float mSpeed;  // 0x0C
    float mFloor;  // 0x10: inferred: height where it hits the ground
    float mLength; // 0x14
};

// inferred: two corners of the rain volume (MapPartsRain copies the BOX of the CSV as a whole)
struct RainBox_unk {
    RainBox_unk() {}
    RainBox_unk(const Vector3& a, const Vector3& b) : mMin(a), mMax(b) {}
    Vector3 mMin;
    Vector3 mMax;
};

// inferred: array of drops {capacity, count, data}
struct RainDrops_unk {
    // inferred: name invented
    void Resize_unk(unsigned int count) {
        RainDrop_unk* drops;
        if (count != 0) {
            drops = new ((MemoryTag)6, "", "", 0) RainDrop_unk[count];
        } else {
            drops = 0;
        }
        if (mData != 0) {
            unsigned int n = (count > mCapacity) ? mCapacity : count;
            for (unsigned int i = 0; i < n; i++) {
                drops[i] = mData[i];
            }
            delete[] mData;
        }
        mData = drops;
        mCapacity = count;
        mCount = count;
    }
    RainDrop_unk& operator[](int i) { return mData[i]; }
    ~RainDrops_unk() {
        if (mData != 0) {
            delete[] mData;
        }
    }
    unsigned int mCapacity;
    unsigned int mCount;
    RainDrop_unk* mData;
};

// inferred from __vt__Q23atn4Rain (0x80778EF8): rain renderer, member of MapPartsRain at 0x54 (0x60 bytes)
class Rain : public IRender {
public:
    void fn_800B1C44(RenderManager*);
    Rain();
    virtual ~Rain();
    virtual void vf10(RenderManager* camera);
    // inferred: declared in this order (the weak copies come out in reverse order of declaration: vf14, vf18)
    virtual void vf18(RenderManager* view) {}
    virtual int vf14(const Matrix3x4* view, const Vector3* eye, const Frustum_unk* frustum, AABB_unk* box) {
        return frustum->fn_800502A8(&mArea.mMin);
    }

    void fn_800B1C1C(); // inferred: queues the render
    void fn_800B2180(); // inferred: allocates the drops
    void fn_800B23C8(atn::MindowsFolder* menu); // inferred: debug menu
    void fn_800B257C(RainDrop_unk* drop, int randomY); // inferred: respawns a drop
    void fn_800B28F8(const Rain* a, const Rain* b, float t); // inferred: interpolates two settings
    void fn_800B2D2C(); // inferred: moves the drops

    int m04;
    RainDrops_unk mDrops; // 0x08
    Vector3 mDirection;   // 0x14
    RainColor_unk mColor; // 0x20
    RainBox_unk mArea;    // 0x30
    int mCount;           // 0x48
    float mMinSpeed;      // 0x4C
    float mMaxSpeed;      // 0x50
    float mSize;          // 0x54
    float mLength;        // 0x58
    float mLengthVar;     // 0x5C
};

} // namespace atn

#endif
