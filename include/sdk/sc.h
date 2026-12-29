#ifndef SDK_SC_H
#define SDK_SC_H

// System configuration functions of the RVL SDK used by the game (libs/RVL_SDK/include/revolution/sc)
extern "C" {
unsigned char SCGetLanguage();
unsigned char SCGetProgressiveMode();
unsigned char SCGetSoundMode();
int SCCheckPCMessageRestriction();
}

#endif
