#include "atn/D2A_Outline_unk.h"
#include "atn/Texture_unk.h"
#include "atn/D2A_Common.h"
#include "atn/D2A_Texture.h"
#include "atn/Color.h"
#include "atn/D2A_Data.h"
#include "atn/D2A_Message.h"
#include "math/Vec.h"
#include "std/string.h"
#include "atn/DrawHelper.h"
#include "std/string_substr.h"
#include <string.h>
#include "atn/FileList.h"
#include "atn/Util_unk.h"

extern "C" int sprintf(char* s, const char* format, ...);
extern "C" char* strrchr(const char* s, int c);
extern "C" float fn_800A6BD4(const unsigned char* code, float value);
extern "C" int fn_801F03AC(void* table, int key);
extern "C" std::basic_string<wchar_t> fn_801F0758(void* table, int key);
extern "C" void fn_801F0364(void* table, int key, int value, int arg);
extern "C" const float lbl_80882CB4;


inline float D2A_DegToRad_unk(float deg) {
    return lbl_80882CB4 * deg;
}

static inline unsigned int fn_ToU8(const float& f) {
    return (f >= 1.0f) ? 255 : (f <= 0.0f) ? 0 : (unsigned int)(f * 255.0f + 0.5f);
}

#define D2A_OUTLINE_SINGLE(FN)                                             \
    if (m0E == 1) {                                                                                \
        lbl_8087EEB0->FN(outlineColor, white.mTexture,                                 \
           rect.x + outline.x, rect.y + outline.y, 0.001f + rect.z, rect.w, rect.h,                    \
           uv[0], uv[1], uv[2], uv[3]);                                                  \
    } else if (m0E == 2) {                                                                         \
        lbl_8087EEB0->FN(outlineColor, white.mTexture,                                 \
           rect.x + outline.x, rect.y, 0.001f + rect.z, rect.w, rect.h,                              \
           uv[0], uv[1], uv[2], uv[3]);                                                  \
        lbl_8087EEB0->FN(outlineColor, white.mTexture,                                 \
           rect.x, rect.y + outline.y, 0.001f + rect.z, rect.w, rect.h,                              \
           uv[0], uv[1], uv[2], uv[3]);                                                  \
        lbl_8087EEB0->FN(outlineColor, white.mTexture,                                 \
           rect.x - outline.x, rect.y, 0.001f + rect.z, rect.w, rect.h,                              \
           uv[0], uv[1], uv[2], uv[3]);                                                  \
        lbl_8087EEB0->FN(outlineColor, white.mTexture,                                 \
           rect.x, rect.y - outline.y, 0.001f + rect.z, rect.w, rect.h,                              \
           uv[0], uv[1], uv[2], uv[3]);                                                  \
    } else if (m0E == 3) {                                                                         \
        lbl_8087EEB0->FN(outlineColor, white.mTexture,                                 \
           rect.x + outline.x, rect.y, 0.001f + rect.z, rect.w, rect.h,                              \
           uv[0], uv[1], uv[2], uv[3]);                                                  \
        lbl_8087EEB0->FN(outlineColor, white.mTexture,                                 \
           rect.x, rect.y + outline.y, 0.001f + rect.z, rect.w, rect.h,                              \
           uv[0], uv[1], uv[2], uv[3]);                                                  \
        lbl_8087EEB0->FN(outlineColor, white.mTexture,                                 \
           rect.x - outline.x, rect.y, 0.001f + rect.z, rect.w, rect.h,                              \
           uv[0], uv[1], uv[2], uv[3]);                                                  \
        lbl_8087EEB0->FN(outlineColor, white.mTexture,                                 \
           rect.x, rect.y - outline.y, 0.001f + rect.z, rect.w, rect.h,                              \
           uv[0], uv[1], uv[2], uv[3]);                                                  \
        lbl_8087EEB0->FN(outlineColor, white.mTexture,                                 \
           rect.x + outline.x, rect.y + outline.y, 0.001f + rect.z, rect.w, rect.h,                    \
           uv[0], uv[1], uv[2], uv[3]);                                                  \
        lbl_8087EEB0->FN(outlineColor, white.mTexture,                                 \
           rect.x + outline.x, rect.y - outline.y, 0.001f + rect.z, rect.w, rect.h,                    \
           uv[0], uv[1], uv[2], uv[3]);                                                  \
        lbl_8087EEB0->FN(outlineColor, white.mTexture,                                 \
           rect.x - outline.x, rect.y - outline.y, 0.001f + rect.z, rect.w, rect.h,                    \
           uv[0], uv[1], uv[2], uv[3]);                                                  \
        lbl_8087EEB0->FN(outlineColor, white.mTexture,                                 \
           rect.x - outline.x, rect.y + outline.y, 0.001f + rect.z, rect.w, rect.h,                    \
           uv[0], uv[1], uv[2], uv[3]);                                                  \
    }

#define D2A_DRAW_DUAL(FN, COLOR, TEX0, TEX1) \
    if (m0E == 1) { \
        lbl_8087EEB0->FN(outlineColor, white.mTexture, &mTexture1, rect.x + outline.x, rect.y + outline.y, \
                         0.001f + rect.z, rect.w, rect.h, uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], \
                         scale[3]); \
    } else if (m0E == 2) { \
        lbl_8087EEB0->FN(outlineColor, white.mTexture, &mTexture1, rect.x + outline.x, rect.y, 0.001f + rect.z, rect.w, \
                         rect.h, uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], scale[3]); \
        lbl_8087EEB0->FN(outlineColor, white.mTexture, &mTexture1, rect.x, rect.y + outline.y, 0.001f + rect.z, rect.w, \
                         rect.h, uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], scale[3]); \
        lbl_8087EEB0->FN(outlineColor, white.mTexture, &mTexture1, rect.x - outline.x, rect.y, 0.001f + rect.z, rect.w, \
                         rect.h, uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], scale[3]); \
        lbl_8087EEB0->FN(outlineColor, white.mTexture, &mTexture1, rect.x, rect.y - outline.y, 0.001f + rect.z, rect.w, \
                         rect.h, uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], scale[3]); \
    } else if (m0E == 3) { \
        lbl_8087EEB0->FN(outlineColor, white.mTexture, &mTexture1, rect.x + outline.x, rect.y, 0.001f + rect.z, rect.w, \
                         rect.h, uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], scale[3]); \
        lbl_8087EEB0->FN(outlineColor, white.mTexture, &mTexture1, rect.x, rect.y + outline.y, 0.001f + rect.z, rect.w, \
                         rect.h, uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], scale[3]); \
        lbl_8087EEB0->FN(outlineColor, white.mTexture, &mTexture1, rect.x - outline.x, rect.y, 0.001f + rect.z, rect.w, \
                         rect.h, uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], scale[3]); \
        lbl_8087EEB0->FN(outlineColor, white.mTexture, &mTexture1, rect.x, rect.y - outline.y, 0.001f + rect.z, rect.w, \
                         rect.h, uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], scale[3]); \
        lbl_8087EEB0->FN(outlineColor, white.mTexture, &mTexture1, rect.x + outline.x, rect.y + outline.y, \
                         0.001f + rect.z, rect.w, rect.h, uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], \
                         scale[3]); \
        lbl_8087EEB0->FN(outlineColor, white.mTexture, &mTexture1, rect.x + outline.x, rect.y - outline.y, \
                         0.001f + rect.z, rect.w, rect.h, uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], \
                         scale[3]); \
        lbl_8087EEB0->FN(outlineColor, white.mTexture, &mTexture1, rect.x - outline.x, rect.y - outline.y, \
                         0.001f + rect.z, rect.w, rect.h, uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], \
                         scale[3]); \
        lbl_8087EEB0->FN(outlineColor, white.mTexture, &mTexture1, rect.x - outline.x, rect.y + outline.y, \
                         0.001f + rect.z, rect.w, rect.h, uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], \
                         scale[3]); \
    }
#define D2A_DRAW_DUAL_MODE(FN, COLOR, TEX0, TEX1) \
    if (m0E == 1) { \
        lbl_8087EEB0->FN(outlineColor, white.mTexture, &mTexture1, rect.x + outline.x, rect.y + outline.y, \
                         0.001f + rect.z, rect.w, rect.h, uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], \
                         scale[3], extra.m04); \
    } else if (m0E == 2) { \
        lbl_8087EEB0->FN(outlineColor, white.mTexture, &mTexture1, rect.x + outline.x, rect.y, 0.001f + rect.z, rect.w, \
                         rect.h, uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], scale[3], extra.m04); \
        lbl_8087EEB0->FN(outlineColor, white.mTexture, &mTexture1, rect.x, rect.y + outline.y, 0.001f + rect.z, rect.w, \
                         rect.h, uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], scale[3], extra.m04); \
        lbl_8087EEB0->FN(outlineColor, white.mTexture, &mTexture1, rect.x - outline.x, rect.y, 0.001f + rect.z, rect.w, \
                         rect.h, uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], scale[3], extra.m04); \
        lbl_8087EEB0->FN(outlineColor, white.mTexture, &mTexture1, rect.x, rect.y - outline.y, 0.001f + rect.z, rect.w, \
                         rect.h, uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], scale[3], extra.m04); \
    } else if (m0E == 3) { \
        lbl_8087EEB0->FN(outlineColor, white.mTexture, &mTexture1, rect.x + outline.x, rect.y, 0.001f + rect.z, rect.w, \
                         rect.h, uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], scale[3], extra.m04); \
        lbl_8087EEB0->FN(outlineColor, white.mTexture, &mTexture1, rect.x, rect.y + outline.y, 0.001f + rect.z, rect.w, \
                         rect.h, uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], scale[3], extra.m04); \
        lbl_8087EEB0->FN(outlineColor, white.mTexture, &mTexture1, rect.x - outline.x, rect.y, 0.001f + rect.z, rect.w, \
                         rect.h, uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], scale[3], extra.m04); \
        lbl_8087EEB0->FN(outlineColor, white.mTexture, &mTexture1, rect.x, rect.y - outline.y, 0.001f + rect.z, rect.w, \
                         rect.h, uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], scale[3], extra.m04); \
        lbl_8087EEB0->FN(outlineColor, white.mTexture, &mTexture1, rect.x + outline.x, rect.y + outline.y, \
                         0.001f + rect.z, rect.w, rect.h, uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], \
                         scale[3], extra.m04); \
        lbl_8087EEB0->FN(outlineColor, white.mTexture, &mTexture1, rect.x + outline.x, rect.y - outline.y, \
                         0.001f + rect.z, rect.w, rect.h, uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], \
                         scale[3], extra.m04); \
        lbl_8087EEB0->FN(outlineColor, white.mTexture, &mTexture1, rect.x - outline.x, rect.y - outline.y, \
                         0.001f + rect.z, rect.w, rect.h, uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], \
                         scale[3], extra.m04); \
        lbl_8087EEB0->FN(outlineColor, white.mTexture, &mTexture1, rect.x - outline.x, rect.y + outline.y, \
                         0.001f + rect.z, rect.w, rect.h, uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], \
                         scale[3], extra.m04); \
    }
#define D2A_XFORM_SINGLE_AT(FN, X, Y) \
    lbl_8087EEB0->FN(outlineColor, white.mTexture, (X), (Y), 0.001f + rect.z, rect.w, rect.h, mB0, mB4, \
                     D2A_DegToRad_unk(extra.m00), uv[0], uv[1], uv[2], uv[3]);
#define D2A_XFORM_SINGLE_OUTLINES(FN) \
    if (m0E == 1) { D2A_XFORM_SINGLE_AT(FN, rect.x + outline.x, rect.y + outline.y); } \
    else if (m0E == 2) { \
        D2A_XFORM_SINGLE_AT(FN, rect.x + outline.x, rect.y); D2A_XFORM_SINGLE_AT(FN, rect.x, rect.y + outline.y); \
        D2A_XFORM_SINGLE_AT(FN, rect.x - outline.x, rect.y); D2A_XFORM_SINGLE_AT(FN, rect.x, rect.y - outline.y); \
    } else if (m0E == 3) { \
        D2A_XFORM_SINGLE_AT(FN, rect.x + outline.x, rect.y); D2A_XFORM_SINGLE_AT(FN, rect.x, rect.y + outline.y); \
        D2A_XFORM_SINGLE_AT(FN, rect.x - outline.x, rect.y); D2A_XFORM_SINGLE_AT(FN, rect.x, rect.y - outline.y); \
        D2A_XFORM_SINGLE_AT(FN, rect.x + outline.x, rect.y + outline.y); D2A_XFORM_SINGLE_AT(FN, rect.x + outline.x, rect.y - outline.y); \
        D2A_XFORM_SINGLE_AT(FN, rect.x - outline.x, rect.y - outline.y); D2A_XFORM_SINGLE_AT(FN, rect.x - outline.x, rect.y + outline.y); \
    }
#define D2A_XFORM_SINGLE_MODE_AT(FN, X, Y) \
    lbl_8087EEB0->FN(outlineColor, white.mTexture, (X), (Y), 0.001f + rect.z, rect.w, rect.h, mB0, mB4, \
                     D2A_DegToRad_unk(extra.m00), uv[0], uv[1], uv[2], uv[3], extra.m04, 1);
#define D2A_XFORM_SINGLE_MODE_OUTLINES(FN) \
    if (m0E == 1) { D2A_XFORM_SINGLE_MODE_AT(FN, rect.x + outline.x, rect.y + outline.y); } \
    else if (m0E == 2) { \
        D2A_XFORM_SINGLE_MODE_AT(FN, rect.x + outline.x, rect.y); D2A_XFORM_SINGLE_MODE_AT(FN, rect.x, rect.y + outline.y); \
        D2A_XFORM_SINGLE_MODE_AT(FN, rect.x - outline.x, rect.y); D2A_XFORM_SINGLE_MODE_AT(FN, rect.x, rect.y - outline.y); \
    } else if (m0E == 3) { \
        D2A_XFORM_SINGLE_MODE_AT(FN, rect.x + outline.x, rect.y); D2A_XFORM_SINGLE_MODE_AT(FN, rect.x, rect.y + outline.y); \
        D2A_XFORM_SINGLE_MODE_AT(FN, rect.x - outline.x, rect.y); D2A_XFORM_SINGLE_MODE_AT(FN, rect.x, rect.y - outline.y); \
        D2A_XFORM_SINGLE_MODE_AT(FN, rect.x + outline.x, rect.y + outline.y); D2A_XFORM_SINGLE_MODE_AT(FN, \
            rect.x + outline.x, rect.y - outline.y); \
        D2A_XFORM_SINGLE_MODE_AT(FN, rect.x - outline.x, rect.y - outline.y); D2A_XFORM_SINGLE_MODE_AT(FN, \
            rect.x - outline.x, rect.y + outline.y); \
    }
#define D2A_XFORM_DUAL_AT(FN, X, Y) \
    lbl_8087EEB0->FN(outlineColor, white.mTexture, &mTexture1, (X), (Y), 0.001f + rect.z, rect.w, rect.h, mB0, mB4, \
                     D2A_DegToRad_unk(extra.m00), uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], scale[3]);
#define D2A_XFORM_DUAL_OUTLINES(FN) \
    if (m0E == 1) { D2A_XFORM_DUAL_AT(FN, rect.x + outline.x, rect.y + outline.y); } \
    else if (m0E == 2) { \
        D2A_XFORM_DUAL_AT(FN, rect.x + outline.x, rect.y); D2A_XFORM_DUAL_AT(FN, rect.x, rect.y + outline.y); \
        D2A_XFORM_DUAL_AT(FN, rect.x - outline.x, rect.y); D2A_XFORM_DUAL_AT(FN, rect.x, rect.y - outline.y); \
    } else if (m0E == 3) { \
        D2A_XFORM_DUAL_AT(FN, rect.x + outline.x, rect.y); D2A_XFORM_DUAL_AT(FN, rect.x, rect.y + outline.y); \
        D2A_XFORM_DUAL_AT(FN, rect.x - outline.x, rect.y); D2A_XFORM_DUAL_AT(FN, rect.x, rect.y - outline.y); \
        D2A_XFORM_DUAL_AT(FN, rect.x + outline.x, rect.y + outline.y); D2A_XFORM_DUAL_AT(FN, rect.x + outline.x, rect.y - outline.y); \
        D2A_XFORM_DUAL_AT(FN, rect.x - outline.x, rect.y - outline.y); D2A_XFORM_DUAL_AT(FN, rect.x - outline.x, rect.y + outline.y); \
    }
#define D2A_XFORM_DUAL_MODE_AT(FN, X, Y) \
    lbl_8087EEB0->FN(outlineColor, white.mTexture, &mTexture1, (X), (Y), 0.001f + rect.z, rect.w, rect.h, mB0, mB4, \
                     D2A_DegToRad_unk(extra.m00), uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], scale[3], \
                     extra.m04);
#define D2A_XFORM_DUAL_MODE_OUTLINES(FN) \
    if (m0E == 1) { D2A_XFORM_DUAL_MODE_AT(FN, rect.x + outline.x, rect.y + outline.y); } \
    else if (m0E == 2) { \
        D2A_XFORM_DUAL_MODE_AT(FN, rect.x + outline.x, rect.y); D2A_XFORM_DUAL_MODE_AT(FN, rect.x, rect.y + outline.y); \
        D2A_XFORM_DUAL_MODE_AT(FN, rect.x - outline.x, rect.y); D2A_XFORM_DUAL_MODE_AT(FN, rect.x, rect.y - outline.y); \
    } else if (m0E == 3) { \
        D2A_XFORM_DUAL_MODE_AT(FN, rect.x + outline.x, rect.y); D2A_XFORM_DUAL_MODE_AT(FN, rect.x, rect.y + outline.y); \
        D2A_XFORM_DUAL_MODE_AT(FN, rect.x - outline.x, rect.y); D2A_XFORM_DUAL_MODE_AT(FN, rect.x, rect.y - outline.y); \
        D2A_XFORM_DUAL_MODE_AT(FN, rect.x + outline.x, rect.y + outline.y); D2A_XFORM_DUAL_MODE_AT(FN, \
            rect.x + outline.x, rect.y - outline.y); \
        D2A_XFORM_DUAL_MODE_AT(FN, rect.x - outline.x, rect.y - outline.y); D2A_XFORM_DUAL_MODE_AT(FN, \
            rect.x - outline.x, rect.y + outline.y); \
    }

namespace atn {

// inferred: current values of an animation at frame `frame` (as UpdateAnim_unk of atn/D2A_Common.cpp)
template <int N>
static inline void TexUpdateAnim_unk(D2A_Anim_unk<N>& anim, int frame) {
    for (int i = 0; i < N; i++) {
        anim.mValues[i] = anim.mTables[i].fn_801F0544(frame);
    }
}

// codegen: `id` is an int in the constructors of the elements: with `unsigned short` MWCC copies it to its
// saved register before `this` (0x801F9508: mr r30, r3; mr r31, r5).
D2A_Texture::D2A_Texture(D2A_Data* owner, int id) : D2A_Common(owner, id) {
    mType = 0;

    char name[0x20];
    sprintf(name, "uv%04d\0", id);
    mTexRect.mName = fn_800DC6B4(name);
    mTexRect.mTables[0].fn_801F04FC(0, 1, 0.0f);
    mTexRect.mTables[1].fn_801F04FC(0, 1, 0.0f);
    mTexRect.mTables[2].fn_801F04FC(0, 1, 1.0f);
    mTexRect.mTables[3].fn_801F04FC(0, 1, 1.0f);
    TexUpdateAnim_unk(mTexRect, 0);

    sprintf(name, "mask_uv%04d\0", id);
    mTexScale.mName = fn_800DC6B4(name);
    mTexScale.mTables[0].fn_801F04FC(0, 1, 0.0f);
    mTexScale.mTables[1].fn_801F04FC(0, 1, 0.0f);
    mTexScale.mTables[2].fn_801F04FC(0, 1, 1.0f);
    mTexScale.mTables[3].fn_801F04FC(0, 1, 1.0f);
    TexUpdateAnim_unk(mTexScale, 0);
}

D2A_Texture::~D2A_Texture() {
    mTexture0.fn_800D58A4();
    mTexture1.fn_800D58A4();
    if (mFC != 0) {
        (&((D2A_Data*)mFC)->m10)->fn_801FE99C(&mTexRect);
        (&((D2A_Data*)mFC)->m10)->fn_801FE99C(&mTexScale);
    }
}

// codegen: registers an animated UV value in the layout (one inline level more, as D2A_Message::vf0C)
inline void AddTextureAnim_unk(D2A_Layout_unk* layout, D2A_TexAnim_unk& anim) {
    layout->mTextureAnims.PushBackRef_unk(anim);
}

void D2A_Texture::vf0C() {
    fn_801EC784();
    if (mFC != 0) {
        AddTextureAnim_unk(&((D2A_Data*)mFC)->m10, mTexRect);
        AddTextureAnim_unk(&((D2A_Data*)mFC)->m10, mTexScale);
    }
}

void D2A_Texture::vf14() {}


// inferred: copies the animated UV rectangle and scale, applying the element expressions.
void atn::D2A_Texture::fn_801F9E70(float* rect, float* scale) {
    rect[0] = this->mTexRect.mValues[0];
    rect[1] = this->mTexRect.mValues[1];
    rect[2] = this->mTexRect.mValues[2];
    rect[3] = this->mTexRect.mValues[3];
    scale[0] = this->mTexScale.mValues[0];
    scale[1] = this->mTexScale.mValues[1];
    scale[2] = this->mTexScale.mValues[2];
    scale[3] = this->mTexScale.mValues[3];
    if (this->mRectCode[0].mCode != 0)
        rect[0] = fn_800A6BD4(this->mRectCode[0].mCode, rect[0]);
    if (this->mRectCode[1].mCode != 0)
        rect[1] = fn_800A6BD4(this->mRectCode[1].mCode, rect[1]);
    if (this->mRectCode[2].mCode != 0)
        rect[2] = fn_800A6BD4(this->mRectCode[2].mCode, rect[2]);
    if (this->mRectCode[3].mCode != 0)
        rect[3] = fn_800A6BD4(this->mRectCode[3].mCode, rect[3]);
    if (this->mScaleCode[0].mCode != 0)
        scale[0] = fn_800A6BD4(this->mScaleCode[0].mCode, scale[0]);
    if (this->mScaleCode[1].mCode != 0)
        scale[1] = fn_800A6BD4(this->mScaleCode[1].mCode, scale[1]);
    if (this->mScaleCode[2].mCode != 0)
        scale[2] = fn_800A6BD4(this->mScaleCode[2].mCode, scale[2]);
    if (this->mScaleCode[3].mCode != 0)
        scale[3] = fn_800A6BD4(this->mScaleCode[3].mCode, scale[3]);
}

// codegen: texture of the outline, kept in an object (registers of 0x801F9FB0). Name invented.
struct D2A_TextureRef_unk {
    void* mTexture;
};

void D2A_Texture::vf18() {
    if (!fn_801EDC78()) {
        return;
    }
    if (mTexture0.fn_800D59B8() != 0) {
        return;
    }
    if ((m10 & 8) == 8) {
        if (mTexture1.fn_800D59B8() != 0) {
            return;
        }
    }
    D2A_DrawRect rect;
    D2A_DrawColor color;
    D2A_DrawExtra extra;
    D2A_Outline_unk outline;
    fn_801ED928(&rect, &color, &extra, &outline);
    float uv[4];
    float scale[4];
    fn_801F9E70(uv, scale);
    Color4f_unk callbackColor(outline.mColor);
    D2A_Data* owner = (D2A_Data*)mFC;
    if (owner->mA4 != 0) {
        typedef void (*DrawCallback_unk)(D2A_Texture*, D2A_DrawColor*, Color4f_unk*);
        if (m0E == 0) {
            ((DrawCallback_unk)owner->mA4)(this, &color, 0);
        } else {
            ((DrawCallback_unk)owner->mA4)(this, &color, &callbackColor);
        }
    }

    float alpha = color.a;
    if (alpha <= 0.0f)
        return;

    // The engine packs color in A-R-G-B byte order and rounds intermediate values.
    callbackColor.a *= alpha;
    unsigned int r = fn_ToU8(color.r);
    unsigned int g = fn_ToU8(color.g);
    unsigned int b = fn_ToU8(color.b);
    unsigned int a = fn_ToU8(color.a);
    unsigned int packedColor = (a << 24) | (r << 16) | (g << 8) | b;
    unsigned int outlineColor = callbackColor.ToU32();
    D2A_TextureRef_unk white;
    white.mTexture = &lbl_8087EEB0->m10;
    // Dispatch between the eight combinations of UV mapping, texture layers,
    // and the renderer's standard or custom blend modes.
    if ((m10 & 1) != 1) {
        if ((m10 & 8) != 8) {
            if (extra.m04 >= 0) {
                lbl_8087EEB0->fn_8005E3E4(packedColor, &mTexture0, rect.x, rect.y, rect.z, rect.w, rect.h, uv[0], uv[1],
                                          uv[2], uv[3], extra.m04, 1);
                if (m0E == 1) {
                    lbl_8087EEB0->fn_8005E3E4(outlineColor, white.mTexture, rect.x + outline.x, rect.y + outline.y,
                                              0.001f + rect.z, rect.w, rect.h, uv[0], uv[1], uv[2], uv[3], extra.m04,
                                              1);
                } else if (m0E == 2) {
                    lbl_8087EEB0->fn_8005E3E4(outlineColor, white.mTexture, rect.x + outline.x, rect.y, 0.001f + rect.z,
                                              rect.w, rect.h, uv[0], uv[1], uv[2], uv[3], extra.m04, 1);
                    lbl_8087EEB0->fn_8005E3E4(outlineColor, white.mTexture, rect.x, rect.y + outline.y, 0.001f + rect.z,
                                              rect.w, rect.h, uv[0], uv[1], uv[2], uv[3], extra.m04, 1);
                    lbl_8087EEB0->fn_8005E3E4(outlineColor, white.mTexture, rect.x - outline.x, rect.y, 0.001f + rect.z,
                                              rect.w, rect.h, uv[0], uv[1], uv[2], uv[3], extra.m04, 1);
                    lbl_8087EEB0->fn_8005E3E4(outlineColor, white.mTexture, rect.x, rect.y - outline.y, 0.001f + rect.z,
                                              rect.w, rect.h, uv[0], uv[1], uv[2], uv[3], extra.m04, 1);
                } else if (m0E == 3) {
                    lbl_8087EEB0->fn_8005E3E4(outlineColor, white.mTexture, rect.x + outline.x, rect.y, 0.001f + rect.z,
                                              rect.w, rect.h, uv[0], uv[1], uv[2], uv[3], extra.m04, 1);
                    lbl_8087EEB0->fn_8005E3E4(outlineColor, white.mTexture, rect.x, rect.y + outline.y, 0.001f + rect.z,
                                              rect.w, rect.h, uv[0], uv[1], uv[2], uv[3], extra.m04, 1);
                    lbl_8087EEB0->fn_8005E3E4(outlineColor, white.mTexture, rect.x - outline.x, rect.y, 0.001f + rect.z,
                                              rect.w, rect.h, uv[0], uv[1], uv[2], uv[3], extra.m04, 1);
                    lbl_8087EEB0->fn_8005E3E4(outlineColor, white.mTexture, rect.x, rect.y - outline.y, 0.001f + rect.z,
                                              rect.w, rect.h, uv[0], uv[1], uv[2], uv[3], extra.m04, 1);
                    lbl_8087EEB0->fn_8005E3E4(outlineColor, white.mTexture, rect.x + outline.x, rect.y + outline.y,
                                              0.001f + rect.z, rect.w, rect.h, uv[0], uv[1], uv[2], uv[3], extra.m04,
                                              1);
                    lbl_8087EEB0->fn_8005E3E4(outlineColor, white.mTexture, rect.x + outline.x, rect.y - outline.y,
                                              0.001f + rect.z, rect.w, rect.h, uv[0], uv[1], uv[2], uv[3], extra.m04,
                                              1);
                    lbl_8087EEB0->fn_8005E3E4(outlineColor, white.mTexture, rect.x - outline.x, rect.y - outline.y,
                                              0.001f + rect.z, rect.w, rect.h, uv[0], uv[1], uv[2], uv[3], extra.m04,
                                              1);
                    lbl_8087EEB0->fn_8005E3E4(outlineColor, white.mTexture, rect.x - outline.x, rect.y + outline.y,
                                              0.001f + rect.z, rect.w, rect.h, uv[0], uv[1], uv[2], uv[3], extra.m04,
                                              1);
                }
            } else {
                lbl_8087EEB0->fn_8005F90C(packedColor, &mTexture0, rect.x, rect.y, rect.z, rect.w, rect.h, uv[0], uv[1], uv[2], uv[3]);
                D2A_OUTLINE_SINGLE(fn_8005F90C);
            }
        } else if (extra.m04 >= 0) {
            lbl_8087EEB0->fn_8005E838(packedColor, &mTexture0, &mTexture1, rect.x, rect.y, rect.z, rect.w, rect.h,
                                      uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], scale[3], extra.m04);
            D2A_DRAW_DUAL_MODE(fn_8005E838, packedColor, &mTexture0, &mTexture1);
        } else {
            lbl_8087EEB0->fn_8005FD80(packedColor, &mTexture0, &mTexture1, rect.x, rect.y, rect.z, rect.w, rect.h,
                                      uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2], scale[3]);
            D2A_DRAW_DUAL(fn_8005FD80, packedColor, &mTexture0, &mTexture1);
        }
    } else if ((m10 & 8) != 8) {
        if (extra.m04 >= 0) {
            lbl_8087EEB0->fn_8005EEA0(packedColor, &mTexture0, rect.x, rect.y, rect.z, rect.w, rect.h, mB0, mB4,
                                      D2A_DegToRad_unk(extra.m00), uv[0], uv[1], uv[2], uv[3], extra.m04, 1);
            D2A_XFORM_SINGLE_MODE_OUTLINES(fn_8005EEA0);
        } else {
            lbl_8087EEB0->fn_800602E8(packedColor, &mTexture0, rect.x, rect.y, rect.z, rect.w, rect.h, mB0, mB4,
                                      D2A_DegToRad_unk(extra.m00), uv[0], uv[1], uv[2], uv[3]);
            D2A_XFORM_SINGLE_OUTLINES(fn_800602E8);
        }
    } else if (extra.m04 >= 0) {
        lbl_8087EEB0->fn_8005F36C(packedColor, &mTexture0, &mTexture1, rect.x, rect.y, rect.z, rect.w, rect.h, mB0, mB4,
                                  D2A_DegToRad_unk(extra.m00), uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2],
                                  scale[3], extra.m04);
            D2A_XFORM_DUAL_MODE_OUTLINES(fn_8005F36C);
    } else {
        lbl_8087EEB0->fn_800607C0(packedColor, &mTexture0, &mTexture1, rect.x, rect.y, rect.z, rect.w, rect.h, mB0, mB4,
                                  D2A_DegToRad_unk(extra.m00), uv[0], uv[1], uv[2], uv[3], scale[0], scale[1], scale[2],
                                  scale[3]);
            D2A_XFORM_DUAL_OUTLINES(fn_800607C0);
    }
}

void D2A_Texture::vf10() {}

int D2A_Texture::vf1C() {
    if (mTexture0.fn_800D59B8() != 0) {
        return 1;
    }
    if ((m10 & 8) == 8) {
        if (mTexture1.fn_800D59B8() != 0) {
            return 1;
        }
    }
    return 0;
}

// inferred: packed pointer-array view used by the D2A_Layout_unk helpers.
struct D2A_PointerArray_unk {
    unsigned int mSize;
    unsigned int mCapacity;
    void** mData;
};
static void SetLayoutFloat_unk(D2A_PointerArray_unk* array, unsigned int hash, int index, float value);

int atn::D2A_Texture::fn_801FD5A0(const char* path, int arg) {
    char fullPath[0x100];
    char dirPath[0x100];
    char fileName[0x40];
    strcpy(fullPath, path);
    char* sep = strrchr(fullPath, '\\');
    if (sep == 0) {
        sep = strrchr(fullPath, '/');
    }
    if (sep != 0) {
        strcpy(fileName, sep + 1);
        sep[1] = 0;
        strcpy(dirPath, fullPath);
        std::string name(fileName);
        name = fn_8006B174(name);
        name = fn_8006B2D8(name);
        int size = name.size();
        if (size >= 3 && name.substr(size - 3, size) == "_jp") {
            name.replace(size - 3, size - 1, "_xx");
        }
        name += ".texture";
        strcpy(fileName, name.c_str());
    }
    if (arg == 0) {
        return 1;
    }
    this->mTexture0.fn_800D58A4();
    if (fileName[0] == 0) {
        this->mTexture0.fn_800D5908("/common/sys_white.texture");
    } else {
        this->mTexture0.fn_800D5908(fileName);
    }
    this->mTexture0.m2D = 1;
    this->mTexture0.m2E = 1;
    return 1;
}

// Same as fn_801FD5A0 for the second texture; rejects an empty source path.
int atn::D2A_Texture::fn_801FDA20(const char* path, int arg) {
    if (*path == 0) {
        return 0;
    }
    char fullPath[0x100];
    char dirPath[0x100];
    char fileName[0x40];
    strcpy(fullPath, path);
    char* sep = strrchr(fullPath, '\\');
    if (sep == 0) {
        sep = strrchr(fullPath, '/');
    }
    if (sep != 0) {
        strcpy(fileName, sep + 1);
        sep[1] = 0;
        strcpy(dirPath, fullPath);
        std::string name(fileName);
        name = fn_8006B174(name);
        name = fn_8006B2D8(name);
        int size = name.size();
        if (size >= 3 && name.substr(size - 3, size) == "_jp") {
            name.replace(size - 3, size - 1, "_xx");
        }
        name += ".texture";
        strcpy(fileName, name.c_str());
    }
    if (arg == 0) {
        return 1;
    }
    this->mTexture1.fn_800D58A4();
    this->mTexture1.fn_800D5908(fileName);
    this->mTexture1.m2D = 1;
    this->mTexture1.m2E = 1;
    return 1;
}

void D2A_Texture::vf20() { fn_801EDCB8(); }

D2A_Layout_unk::D2A_Layout_unk() {}

D2A_Layout_unk::~D2A_Layout_unk() {
        D2A_Anim_unk<1>** data0 = mAnims1.mData;
        mAnims1.mSize = 0;
        mAnims1.mCapacity = 0;
        if (data0 != 0) {
            delete[] data0;
            mAnims1.mData = 0;
        }
        D2A_Anim_unk<5>** data1 = mAnims5.mData;
        mAnims5.mSize = 0;
        mAnims5.mCapacity = 0;
        if (data1 != 0) {
            delete[] data1;
            mAnims5.mData = 0;
        }
        D2A_TexAnim_unk** data2 = mTextureAnims.mData;
        mTextureAnims.mSize = 0;
        mTextureAnims.mCapacity = 0;
        if (data2 != 0) {
            delete[] data2;
            mTextureAnims.mData = 0;
        }
        D2A_Anim_unk<4>** data3 = mAnims4.mData;
        mAnims4.mSize = 0;
        mAnims4.mCapacity = 0;
        if (data3 != 0) {
            delete[] data3;
            mAnims4.mData = 0;
        }
        D2A_TextParam_unk** data4 = mTexts.mData;
        mTexts.mSize = 0;
        mTexts.mCapacity = 0;
        if (data4 != 0) {
            delete[] data4;
            mTexts.mData = 0;
        }
        D2A_IntAnim_unk** data5 = mIntAnims.mData;
        mIntAnims.mSize = 0;
        mIntAnims.mCapacity = 0;
        if (data5 != 0) {
            delete[] data5;
            mIntAnims.mData = 0;
        }
}

// inferred: reserves the element arrays of the layout (the six counts of the header, not const)
void D2A_Layout_unk::fn_801FE090(D2A_LayoutHeader_unk* header) {
    this->mAnims1.Reserve(header->m00, 8);
    this->mAnims5.Reserve(header->m04, 8);
    this->mTextureAnims.Reserve(header->m08, 8);
    this->mAnims4.Reserve(header->m0C, 8);
    this->mTexts.Reserve(header->m10, 8);
    this->mIntAnims.Reserve(header->m14, 8);
}

// inferred: unregisters an element value from the layout
void atn::D2A_Layout_unk::fn_801FE89C(atn::D2A_Anim_unk<1>* value) { this->mAnims1.Remove(value); }

// inferred: unregisters an element value from the layout
void atn::D2A_Layout_unk::fn_801FE91C(atn::D2A_Anim_unk<5>* value) { this->mAnims5.Remove(value); }

// codegen: unregisters an element value from the layout
// codegen: noinline: the original calls it with bl
__declspec(noinline) void atn::D2A_Layout_unk::fn_801FE99C(atn::D2A_TexAnim_unk* value) { this->mTextureAnims.Remove(value); }

// inferred: unregisters an element value from the layout
void atn::D2A_Layout_unk::fn_801FEA1C(atn::D2A_Anim_unk<4>* value) { this->mAnims4.Remove(value); }

// inferred: unregisters an element value from the layout
void atn::D2A_Layout_unk::fn_801FEA9C(atn::D2A_TextParam_unk* value) { this->mTexts.Remove(value); }

// inferred: unregisters an element value from the layout
void atn::D2A_Layout_unk::fn_801FEB1C(atn::D2A_IntAnim_unk* value) { this->mIntAnims.Remove(value); }

atn::D2A_Anim_unk<1>* atn::D2A_Layout_unk::fn_801FEB9C(const char* name) {
    unsigned int hash = fn_800DC6B4(name);
    D2A_PointerArray_unk* array = (D2A_PointerArray_unk*)&this->mAnims1;
    void** end;
    void* value;
    void** it;
    end = array->mData + array->mSize;
    it = array->mData;
    while (it != end) {
        value = *it;
        if (hash == *(unsigned int*)value) {
            return static_cast<atn::D2A_Anim_unk<1>*>(value);
        }
        it++;
    }
    return 0;
}

atn::D2A_Anim_unk<5>* atn::D2A_Layout_unk::fn_801FEC08(const char* name) {
    unsigned int hash = fn_800DC6B4(name);
    D2A_PointerArray_unk* array = (D2A_PointerArray_unk*)&this->mAnims5;
    void** end;
    void* value;
    void** it;
    end = array->mData + array->mSize;
    it = array->mData;
    while (it != end) {
        value = *it;
        if (hash == *(unsigned int*)value) {
            return static_cast<atn::D2A_Anim_unk<5>*>(value);
        }
        it++;
    }
    return 0;
}

atn::D2A_TextParam_unk* atn::D2A_Layout_unk::fn_801FEC74(const char* name) {
    unsigned int hash = fn_800DC6B4(name);
    D2A_PointerArray_unk* array = (D2A_PointerArray_unk*)&this->mTexts;
    void** end;
    void* value;
    void** it;
    end = array->mData + array->mSize;
    it = array->mData;
    while (it != end) {
        value = *it;
        if (hash == *(unsigned int*)value) {
            return static_cast<atn::D2A_TextParam_unk*>(value);
        }
        it++;
    }
    return 0;
}

static void SetLayoutFloat_unk(D2A_PointerArray_unk* array, unsigned int hash, int index, float value) {
    void** it;
    atn::D2A_Anim_unk<1>* anim;
    void** end;
    it = array->mData;
    end = it + array->mSize;
    while (it != end) {
        anim = (atn::D2A_Anim_unk<1>*)*it;
        if (hash == anim->mName) {
            anim->mTables[index].fn_801F04FC(0, 1, value);
            return;
        }
        it++;
    }
}

void atn::D2A_Layout_unk::fn_801FECE0(unsigned int hash, float value) {
    SetLayoutFloat_unk((D2A_PointerArray_unk*)&this->mAnims1, hash, 0, value);
}

void atn::D2A_Layout_unk::fn_801FED24(unsigned int hash, int index, float value) {
    SetLayoutFloat_unk((D2A_PointerArray_unk*)&this->mAnims5, hash, index, value);
}

void atn::D2A_Layout_unk::fn_801FED70(unsigned int hash, int index, float value) {
    SetLayoutFloat_unk((D2A_PointerArray_unk*)&this->mTextureAnims, hash, index, value);
}

void atn::D2A_Layout_unk::fn_801FEDBC(unsigned int hash, int index, float value) {
    SetLayoutFloat_unk((D2A_PointerArray_unk*)&this->mAnims4, hash, index, value);
}

void atn::D2A_Layout_unk::fn_801FEE08(unsigned int hash, const wchar_t* value) {
    D2A_PointerArray_unk* array = (D2A_PointerArray_unk*)&this->mTexts;
    atn::D2A_TextParam_unk** end = (atn::D2A_TextParam_unk**)array->mData + array->mSize;
    atn::D2A_TextParam_unk** it = (atn::D2A_TextParam_unk**)array->mData;
    while (it != end) {
        if (hash == (*it)->mId) {
            (*it)->fn_801F25E0(0, value, 0, 1);
            return;
        }
        it++;
    }
}

void atn::D2A_Layout_unk::fn_801FEEFC(unsigned int hash, int value) {
    D2A_PointerArray_unk* array = (D2A_PointerArray_unk*)&this->mIntAnims;
    atn::D2A_IntAnim_unk** end;
    atn::D2A_IntAnim_unk* anim;
    atn::D2A_IntAnim_unk** it;
    end = (atn::D2A_IntAnim_unk**)array->mData + array->mSize;
    it = (atn::D2A_IntAnim_unk**)array->mData;
    while (it != end) {
        anim = *it;
        if (hash == anim->mName) {
            fn_801F0364(&anim->mTables[0], 0, value, 1);
            return;
        }
        it++;
    }
}


// inferred: current value of the texts and of the integers (as TexUpdateAnim_unk)
static inline void TexUpdateAnim_unk(D2A_TextParam_unk& text, int frame) {
    for (int i = 0; i < 1; i++) {
        text.mValue[i] = fn_801F0758(&text.mTables[i], frame);
    }
}
static inline void TexUpdateAnim_unk(D2A_IntAnim_unk& anim, int frame) {
    for (int i = 0; i < 1; i++) {
        anim.mValues[i] = fn_801F03AC(&anim.mTables[i], frame);
    }
}


void atn::D2A_Layout_unk::fn_801FEF40(int frame) {
    for (unsigned int i = 0; i < mAnims1.mSize; i++) {
        TexUpdateAnim_unk(*mAnims1[(int)i], frame);
    }
    for (unsigned int i = 0; i < mAnims5.mSize; i++) {
        TexUpdateAnim_unk(*mAnims5[(int)i], frame);
    }
    for (unsigned int i = 0; i < mTextureAnims.mSize; i++) {
        TexUpdateAnim_unk(*mTextureAnims[(int)i], frame);
    }
    for (unsigned int i = 0; i < mAnims4.mSize; i++) {
        TexUpdateAnim_unk(*mAnims4[(int)i], frame);
    }
    for (unsigned int i = 0; i < mTexts.mSize; i++) {
        TexUpdateAnim_unk(*mTexts[(int)i], frame);
    }
    for (unsigned int i = 0; i < mIntAnims.mSize; i++) {
        TexUpdateAnim_unk(*mIntAnims[(int)i], frame);
    }
}
} // namespace atn

// codegen: instantiated here: its "basic_string: out_of_range" goes before the other messages of basic_string in
// the pool (the linker drops the copy), as in atn/FileList.cpp
template std::string std::string::substr(std::string::size_type pos, std::string::size_type n) const;

// inferred: degrees to radians, a global of .sdata2 (defined last: the uses above only see the declaration)
extern "C" {
extern const float lbl_80882CB4 = 0.017453292f;
}

// codegen: explicit instantiation: the string of reserve() goes before the ones of do_replace() in the pool
template void std::basic_string<char>::reserve(std::basic_string<char>::size_type);
