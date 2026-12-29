#include "atn/D2A_Line.h"
#include "atn/DrawHelper.h"
#include "atn/Helpers_unk.h"

namespace atn {

D2A_Line::D2A_Line(D2A_Data* owner, int id) : D2A_Common(owner, id) {
    mType = 4;
}

D2A_Line::~D2A_Line() {}

void D2A_Line::vf18() {
    if (!fn_801EDC78()) {
        return;
    }
    D2A_DrawRect rect;
    D2A_DrawColor color;
    D2A_DrawExtra extra;
    int work[6];
    fn_801ED928(&rect, &color, &extra, work);
    float x = rect.x;
    float y = rect.y;
    float right = x + rect.w;
    float bottom = y + rect.h;
    unsigned int r = ToU8_unk(color.r);
    unsigned int g = ToU8_unk(color.g);
    unsigned int b = ToU8_unk(color.b);
    unsigned int a = ToU8_unk(color.a);
    lbl_8087EEB0->fn_8006144C(x, y, right, bottom, (a << 24) | (r << 16) | (g << 8) | b, rect.z);
}

} // namespace atn
