#ifndef SDK_VI_H
#define SDK_VI_H

// Video interface functions of the RVL SDK used by the game (libs/RVL_SDK/include/revolution/vi)
typedef void (*VIRetraceCallback)(unsigned long count);

extern "C" {
VIRetraceCallback VISetPreRetraceCallback(VIRetraceCallback callback);
VIRetraceCallback VISetPostRetraceCallback(VIRetraceCallback callback);
void VIWaitForRetrace();
void VIFlush();
void VISetBlack(int black);
unsigned long VIGetTvFormat();
unsigned long VIGetDTVStatus();
}

#endif
