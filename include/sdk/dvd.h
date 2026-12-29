#ifndef SDK_DVD_H
#define SDK_DVD_H

// DVD structures of the RVL SDK used by the game (layouts as in libs/RVL_SDK/include/revolution/dvd/dvd.h)
struct DVDCommandBlock;
struct DVDFileInfo;
struct DVDDiskID;

typedef void (*DVDAsyncCallback)(long result, DVDFileInfo* info);
typedef void (*DVDCommandCallback)(long result, DVDCommandBlock* block);

struct DVDCommandBlock {
    DVDCommandBlock* next;       // 0x0
    DVDCommandBlock* prev;       // 0x4
    unsigned long command;       // 0x8
    volatile long state;         // 0xC
    unsigned long offset;        // 0x10
    unsigned long length;        // 0x14
    void* addr;                  // 0x18
    unsigned long transferSize;  // 0x1C
    unsigned long transferTotal; // 0x20
    DVDDiskID* id;               // 0x24
    DVDCommandCallback callback; // 0x28
    void* userData;              // 0x2C
};

struct DVDFileInfo {
    DVDCommandBlock block;     // 0x0
    unsigned long offset;      // 0x30: start of the file on the disc, in words
    unsigned long size;        // 0x34
    DVDAsyncCallback callback; // 0x38
};

extern "C" {
long DVDConvertPathToEntrynum(const char* path);
int DVDFastOpen(long entrynum, DVDFileInfo* info);
int DVDOpen(const char* path, DVDFileInfo* info);
int DVDClose(DVDFileInfo* info);
int DVDReadAsyncPrio(DVDFileInfo* info, void* addr, long length, long offset, DVDAsyncCallback callback, long prio);
long DVDReadPrio(DVDFileInfo* info, void* addr, long length, long offset, long prio);
}

#endif
