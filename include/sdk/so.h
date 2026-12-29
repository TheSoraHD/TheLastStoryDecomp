#ifndef SDK_SO_H
#define SDK_SO_H

// SO (sockets) and NET (AES) functions of the RVL SDK used by the game
struct SOLibraryConfig_unk {
    void* (*mAlloc)(int name, long size);
    void (*mFree)(int name, void* p, long size);
};

struct NETAESContext_unk {
    unsigned char m00[0xFC];
};

extern "C" {
int SOInit(SOLibraryConfig_unk* config);
int SOStartup();
int SOCleanup();
int SOFinish();
int NETAESCreate(NETAESContext_unk* ctx, const void* key, unsigned int keyLen, const void* iv);
int NETAESEncrypt(NETAESContext_unk* ctx, void* dst, const void* src, unsigned int len);
int NETAESDecrypt(NETAESContext_unk* ctx, void* dst, const void* src, unsigned int len);
int NETAESDelete(NETAESContext_unk* ctx);
}

#endif
