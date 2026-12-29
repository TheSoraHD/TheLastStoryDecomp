#ifndef ATN_RENDERSYSTEM_UNK_H
#define ATN_RENDERSYSTEM_UNK_H

// inferred: functions and flags of atn/RenderSystem_unk.cpp
extern "C" void fn_800BC798(); // inferred: creates the render manager
// inferred: converts an image between the linear and the tiled layout of its GX format, and flushes it
extern "C" int fn_800C0D4C(unsigned char* image, unsigned int format, unsigned int width, unsigned int height);
extern "C" int fn_800C0FBC(unsigned char* image, unsigned int format, unsigned int width, unsigned int height);
extern "C" unsigned char lbl_8087EFB0; // inferred: the z pre-pass flag

#endif
