#ifndef ATN_PAD_UNK_H
#define ATN_PAD_UNK_H

// inferred: game pad (atn/Pad_unk.cpp): an empty object, the functions read the WPad_unk of the port

struct Pad_unk;
extern "C" Pad_unk* lbl_8087EF70;

extern "C" {
int fn_800A555C(Pad_unk* pad, int port, int button);
int fn_800A5584(Pad_unk* pad, int port, int button);
int fn_800A55AC(Pad_unk* pad, int port, int button);
int fn_800A55D4(Pad_unk* pad, int port, int button);
float fn_800A5648(Pad_unk* pad, int port, int button);
float fn_800A56A8(Pad_unk* pad, int port, unsigned int axis, int flag); // inferred: stick axis
int fn_800A5870(Pad_unk* pad, int port, int axis, float threshold);
unsigned int fn_800A58D0(Pad_unk* pad, int port);
unsigned int fn_800A58F8(Pad_unk* pad, int port);
}

#endif
