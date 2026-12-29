#include "atn/D2A_Outline_unk.h"
#include "atn/D2A_Frame.h"
#include "atn/Color.h"
#include "atn/DrawHelper.h"

// inferred: 2D renderer instance (class unknown) and its textured quad drawing method

namespace atn {

// inferred: converts a [0,1] float channel to 0..255 (inline, name invented; same as D2A_Line)
static inline unsigned int fn_ToU8(const float& f) {
    return (f >= 1.0f) ? 255 : (f <= 0.0f) ? 0 : (unsigned int)(f * 255.0f + 0.5f);
}

// atn::Color4f_unk is atn::Color (atn/Color.h)


D2A_Frame::D2A_Frame(D2A_Data* owner, int id) : D2A_Common(owner, id) {
    mType = 2;
}

D2A_Frame::~D2A_Frame() {}

void D2A_Frame::vf18() {
    if (!fn_801EDC78()) {
        return;
    }
    D2A_DrawRect rect;
    D2A_DrawColor color;
    D2A_DrawExtra extra;
    D2A_Outline_unk outline;
    fn_801ED928(&rect, &color, &extra, &outline);
    if (color.a <= 0.0f) {
        return;
    }
    Color4f_unk oc(outline.mColor);
    oc.a *= color.a;
    unsigned int r = fn_ToU8(color.r);
    unsigned int g = fn_ToU8(color.g);
    unsigned int b = fn_ToU8(color.b);
    unsigned int a = fn_ToU8(color.a);
    unsigned int c = (a << 24) | (r << 16) | (g << 8) | b;
    r = fn_ToU8(oc.r);
    g = fn_ToU8(oc.g);
    b = fn_ToU8(oc.b);
    a = fn_ToU8(oc.a);
    unsigned int o = (a << 24) | (r << 16) | (g << 8) | b;
    void* tex = &lbl_8087EEB0->m10;
    lbl_8087EEB0->fn_8005E3E4(c, tex, rect.x, rect.y, rect.z, rect.w, rect.h, 0.0f, 0.0f, 1.0f, 1.0f, extra.m04, 1);
    if (m0E == 1) {
        lbl_8087EEB0->fn_8005E3E4(o, tex, rect.x + outline.x, rect.y + outline.y, 0.001f + rect.z, rect.w, rect.h, 0.0f,
                                  0.0f, 1.0f, 1.0f, extra.m04, 1);
    } else if (m0E == 2) {
        lbl_8087EEB0->fn_8005E3E4(o, tex, rect.x + outline.x, rect.y, 0.001f + rect.z, rect.w, rect.h, 0.0f, 0.0f, 1.0f,
                                  1.0f, extra.m04, 1);
        lbl_8087EEB0->fn_8005E3E4(o, tex, rect.x, rect.y + outline.y, 0.001f + rect.z, rect.w, rect.h, 0.0f, 0.0f, 1.0f,
                                  1.0f, extra.m04, 1);
        lbl_8087EEB0->fn_8005E3E4(o, tex, rect.x - outline.x, rect.y, 0.001f + rect.z, rect.w, rect.h, 0.0f, 0.0f, 1.0f,
                                  1.0f, extra.m04, 1);
        lbl_8087EEB0->fn_8005E3E4(o, tex, rect.x, rect.y - outline.y, 0.001f + rect.z, rect.w, rect.h, 0.0f, 0.0f, 1.0f,
                                  1.0f, extra.m04, 1);
    } else if (m0E == 3) {
        lbl_8087EEB0->fn_8005E3E4(o, tex, rect.x + outline.x, rect.y, 0.001f + rect.z, rect.w, rect.h, 0.0f, 0.0f, 1.0f,
                                  1.0f, extra.m04, 1);
        lbl_8087EEB0->fn_8005E3E4(o, tex, rect.x, rect.y + outline.y, 0.001f + rect.z, rect.w, rect.h, 0.0f, 0.0f, 1.0f,
                                  1.0f, extra.m04, 1);
        lbl_8087EEB0->fn_8005E3E4(o, tex, rect.x - outline.x, rect.y, 0.001f + rect.z, rect.w, rect.h, 0.0f, 0.0f, 1.0f,
                                  1.0f, extra.m04, 1);
        lbl_8087EEB0->fn_8005E3E4(o, tex, rect.x, rect.y - outline.y, 0.001f + rect.z, rect.w, rect.h, 0.0f, 0.0f, 1.0f,
                                  1.0f, extra.m04, 1);
        lbl_8087EEB0->fn_8005E3E4(o, tex, rect.x + outline.x, rect.y + outline.y, 0.001f + rect.z, rect.w, rect.h, 0.0f,
                                  0.0f, 1.0f, 1.0f, extra.m04, 1);
        lbl_8087EEB0->fn_8005E3E4(o, tex, rect.x + outline.x, rect.y - outline.y, 0.001f + rect.z, rect.w, rect.h, 0.0f,
                                  0.0f, 1.0f, 1.0f, extra.m04, 1);
        lbl_8087EEB0->fn_8005E3E4(o, tex, rect.x - outline.x, rect.y - outline.y, 0.001f + rect.z, rect.w, rect.h, 0.0f,
                                  0.0f, 1.0f, 1.0f, extra.m04, 1);
        lbl_8087EEB0->fn_8005E3E4(o, tex, rect.x - outline.x, rect.y + outline.y, 0.001f + rect.z, rect.w, rect.h, 0.0f,
                                  0.0f, 1.0f, 1.0f, extra.m04, 1);
    }
}

} // namespace atn
