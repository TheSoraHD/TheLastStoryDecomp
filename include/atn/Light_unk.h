#ifndef ATN_LIGHT_UNK_H
#define ATN_LIGHT_UNK_H

namespace atn {
class MindowsFolder;
}

#include "std/vector.h"

#include "math/Vec.h"
#include "atn/Color4f_unk.h"

struct GXLightObj;

#include "atn/SceneTrack_unk.h"

// inferred: light of the scene file. Names invented.
struct LightData_unk {
    unsigned char m00[0x14];
    int mType; // 0x14
    unsigned char m18[0x28 - 0x18];
    SceneTrack_unk mPos[3];    // 0x28
    SceneTrack_unk mTarget[3]; // 0x4C
    SceneTrack_unk mColor[4];  // 0x70
    SceneTrack_unk mA0[4];
    SceneTrack_unk mAngle;     // 0xD0
    SceneTrack_unk mRefDist;   // 0xDC
    SceneTrack_unk mRefBright; // 0xE8
};

// inferred: RGBA color of a light (0.0-1.0): atn::Color4f_unk (game/GameConfig_unk.cpp passes one to
// fn_800790D0)
typedef atn::Color4f_unk LightColor_unk;

namespace atn {

// engine light (0x44 bytes, atn/Light_unk.cpp). Real name from the RSO
// (SetColor__Q23atn5LightFRCQ23atn5Color, 0x8047CE04); member names invented.
struct Light {
    Light();
    Light(LightData_unk* data); // inferred: light of a scene file (0x80079090)
    // inferred: written out (weak copy 0x80185628 of game/GameConfig_unk.cpp, emitted right after AddLight_unk as
    // a function the caller uses, not as the implicit one generated later)
    Light(const Light& o)
        : mData(o.mData), mType(o.mType), mPos(o.mPos), mDir(o.mDir), mAttnType(o.mAttnType), mRadius(o.mRadius),
          mRefDist(o.mRefDist), mRefBright(o.mRefBright), mAngle(o.mAngle), mColor(o.mColor) {}
    void fn_800790D0(const atn::Vector3& dir, const LightColor_unk& color); // inferred: directional
    void fn_800791B4(const atn::Vector3& pos, const LightColor_unk& color, float radius); // inferred: point
    void fn_80079210(const atn::Vector3& pos, const atn::Vector3& dir, const LightColor_unk& color, float radius,
                     float angle); // inferred: spot
    void fn_80079280(float frame);  // inferred: reads the scene tracks
    void fn_800795DC();             // inferred: debug drawing
    void fn_800798D8(float* a, float* b, float* c); // inferred: distance attenuation coefficients
    void fn_80079994(GXLightObj* obj, Mtx viewMtx) const; // inferred: GX light in view space
    void fn_80079BC8(atn::MindowsFolder* menu);   // inferred: debug menu
    // inferred: weak copies 0x8047CDE8-0x8047CE28 (Event/Manager.cpp); SetColor is the RSO name
    void SetDir_unk(const atn::Vector3& dir) { mDir = dir; }
    atn::Vector3* GetDir_unk() { return &mDir; }
    void SetColor(const atn::Color& color) { mColor = color; }
    atn::Color* GetColor_unk() { return &mColor; }

    LightData_unk* mData; // 0x00: inferred: scene file data
    int mType;            // 0x04: inferred: 0 off, 1 directional, 2 spot, 3 point, 4 ambient
    atn::Vector3 mPos;    // 0x08
    atn::Vector3 mDir;    // 0x14
    int mAttnType;        // 0x20: inferred: 0 none, 1-3 distance attenuation
    float mRadius;        // 0x24
    float mRefDist;       // 0x28
    float mRefBright;     // 0x2C
    float mAngle;         // 0x30
    LightColor_unk mColor; // 0x34
};
} // namespace atn

typedef atn::Light Light_unk; // inferred: older name in this project

// inferred: list of the scene lights (singleton lbl_8087EEF8, created by fn_8007A100)
// inferred: a std::vector of lights (Event::Manager pushes the lights of the events with the inlined
// push_back of std::vector, 0x80485028)
struct LightList_unk : public std::vector<Light_unk> {
    void fn_8007A154(int index); // inferred: removes a light
    void fn_8007A4CC();          // inferred: debug drawing of every light
};

// inferred: up to four lights sorted by distance (0x24 bytes)
struct LightSet_unk {
    LightSet_unk();
    void Clear_unk() {
        mCount = 0;
        for (int i = 0; i < 4; i++) {
            mLight[i] = 0;
            mDist[i] = 1e16f;
        }
    }
    void fn_80079EFC(Light_unk* light, float dist); // inferred: inserts a light
    static LightSet_unk fn_8007A36C(LightList_unk* list, const atn::Vector3& pos, float radius, int arg);
    static LightSet_unk fn_8007A41C(LightList_unk* list);

    int mCount;
    Light_unk* mLight[4];
    float mDist[4];
};

extern "C" LightList_unk* lbl_8087EEF8;

extern "C" void fn_8007A100(); // inferred: creates the light list

#endif
