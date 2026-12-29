#ifndef ATN_PAD_UNK_H
#define ATN_PAD_UNK_H

// inferred: game pad (empty object created by fn_800A5508); the functions do not use it
struct Pad_unk {};

extern "C" {
extern Pad_unk* lbl_8087EF70;                                         // inferred: pad input
void fn_800A5554(Pad_unk* pad);
int fn_800A555C(Pad_unk* pad, int port, int button);                  // inferred: button triggered
int fn_800A5584(Pad_unk* pad, int port, int button);                  // inferred: button released
int fn_800A55AC(Pad_unk* pad, int port, int button);                  // inferred: button repeated
int fn_800A55D4(Pad_unk* pad, int port, int button);                  // inferred: button held
bool fn_800A55FC(Pad_unk* pad, int port, int button);                 // inferred: button not held
float fn_800A5648(Pad_unk* pad, int port, int button);                // inferred: analog button
float fn_800A56A8(Pad_unk* pad, int port, unsigned int axis, int flag); // inferred: value of a stick axis
int fn_800A5870(Pad_unk* pad, int port, int axis, float threshold);   // inferred: remote swung
unsigned int fn_800A58D0(Pad_unk* pad, int port);                     // inferred: classic controller connected
unsigned int fn_800A58F8(Pad_unk* pad, int port);
int fn_800A5920(Pad_unk* pad, int port, int all);                     // inferred: a button was pressed
int fn_800A59F0(Pad_unk* pad, int port);                              // inferred: a stick was moved
int fn_800A5AA4(Pad_unk* pad, int port);
void fn_800A5B30(Pad_unk* pad, int sensitivity);
int fn_800A5B38(Pad_unk* pad);                                        // inferred: battery level of the remote
}

extern "C" void fn_800A5508(); // inferred: creates lbl_8087EF70

#endif
