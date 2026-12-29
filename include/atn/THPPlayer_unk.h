#ifndef ATN_THPPLAYER_UNK_H
#define ATN_THPPLAYER_UNK_H

// inferred: THP player of the SDK sample "thpsimple" (atn/THPPlayer_unk.cpp); the names of the sample are in the
// comments

struct THPVideoInfo {
    unsigned int xSize;
    unsigned int ySize;
    unsigned int videoType;
};

struct THPAudioInfo {
    unsigned int sndChannels;
    unsigned int sndFrequency;
    unsigned int sndNumSamples;
    unsigned int sndNumTracks;
};

extern "C" {
int fn_805B55A8(int audioSystem);                // THPSimpleInit
void fn_805B56C0(void);                          // THPSimpleQuit
int fn_805B5710(const char* fileName);           // THPSimpleOpen
int fn_805B59BC(void);                           // THPSimpleClose
unsigned int fn_805B5A4C(void);                  // THPSimpleCalcNeedMemory
int fn_805B5AD4(unsigned char* buffer);          // THPSimpleSetBuffer
int fn_805B5E7C(int loop);                       // THPSimplePreLoad
void fn_805B6004(void);                          // THPSimpleAudioStart
void fn_805B6018(void);                          // THPSimpleAudioStop
int fn_805B602C(void);                           // THPSimpleLoadStop
int fn_805B6120(int audioTrack);                 // THPSimpleDecode
int fn_805B6474(void* rmode, unsigned int x, unsigned int y, unsigned int polygonW,
                unsigned int polygonH);          // THPSimpleDrawCurrentFrame
int fn_805B68A0(THPVideoInfo* videoInfo);        // THPSimpleGetVideoInfo
int fn_805B68E8(THPAudioInfo* audioInfo);        // THPSimpleGetAudioInfo
float fn_805B6930(void);                         // THPSimpleGetFrameRate
unsigned int fn_805B6954(void);                  // THPSimpleGetTotalFrame
int fn_805B6AE0(int vol, int time);              // THPSimpleSetVolume
int fn_805B6C0C(void);                           // THPSimpleGetVolume
void fn_805B6C44(unsigned int mode);             // inferred: stereo (1) or mono (0) output
}

#endif
