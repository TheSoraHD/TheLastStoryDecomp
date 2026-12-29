#ifndef SDK_WPAD_H
#define SDK_WPAD_H

// WPAD and KPAD (Wii Remote) functions of the RVL SDK used by the game
struct KPADStatus_unk; // atn/WPad_unk.h

extern "C" {
void WPADRegisterAllocator(void* (*alloc)(unsigned int), int (*free)(void*));
void KPADInit();
void KPADSetConnectCallback(int chan, void (*cb)(int, int));
void KPADDisableDPD(int chan);
void KPADEnableDPD(int chan);
void KPADEnableAimingMode(int chan);
int KPADRead(int chan, KPADStatus_unk* samples, int count);
void WPADSetAutoSleepTime(unsigned char minute);
void WPADResetAutoSleepTimeCount(int chan);
void WPADDisconnect(int chan);
int WPADGetInfo(int chan, void* info);
void WPADControlMotor(int chan, unsigned int command);
int WPADProbe(int chan, unsigned long* type);
}

#endif
