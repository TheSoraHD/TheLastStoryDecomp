#include "atn/D2A_Outline_unk.h"
#include "atn/D2A_Frame.h"
#include "atn/Color.h"
#include "atn/DrawHelper.h"
#include "atn/Helpers_unk.h"

namespace atn {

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
    unsigned int r = ToU8_unk(color.r);
    unsigned int g = ToU8_unk(color.g);
    unsigned int b = ToU8_unk(color.b);
    unsigned int a = ToU8_unk(color.a);
    unsigned int c = (a << 24) | (r << 16) | (g << 8) | b;
    r = ToU8_unk(oc.r);
    g = ToU8_unk(oc.g);
    b = ToU8_unk(oc.b);
    a = ToU8_unk(oc.a);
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
