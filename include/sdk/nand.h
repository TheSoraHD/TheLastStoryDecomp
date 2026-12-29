#ifndef SDK_NAND_H
#define SDK_NAND_H

// NAND structures of the RVL SDK used by the game (layouts as in libs/RVL_SDK/include/revolution/nand/nand.h;
// sizes 0x8, 0x8C and 0xBC checked against atn::NandManager)
struct NANDCommandBlock;
struct NANDFileInfo;
struct NANDStatus;

typedef void (*NANDAsyncCallback)(long result, NANDCommandBlock* block);

struct NANDStatus {
    unsigned long ownerId;  // 0x0
    unsigned short groupId; // 0x4
    unsigned char attr;     // 0x6
    unsigned char perm;     // 0x7
};

struct NANDFileInfo {
    long fd;              // 0x0
    long tempFd;          // 0x4
    char openPath[64];    // 0x8
    char tempPath[64];    // 0x48
    unsigned char access; // 0x88
    unsigned char stage;  // 0x89
    unsigned char mark;   // 0x8A
};

struct NANDCommandBlock {
    void* userData;             // 0x0
    NANDAsyncCallback callback; // 0x4
    NANDFileInfo* info;         // 0x8
    void* bytes;                // 0xC
    void* inodes;               // 0x10
    NANDStatus* status;         // 0x14
    unsigned long ownerId;      // 0x18
    unsigned short groupId;     // 0x1C
    unsigned char nextStage;    // 0x1E
    unsigned long attr;         // 0x20
    unsigned long ownerPerm;    // 0x24
    unsigned long groupPerm;    // 0x28
    unsigned long otherPerm;    // 0x2C
    unsigned long dirFileCount; // 0x30
    char path[64];              // 0x34
    unsigned long* length;      // 0x74
    unsigned long* position;    // 0x78
    long state;                 // 0x7C
    void* buffer;               // 0x80
    unsigned long bufferSize;   // 0x84
    unsigned char* type;        // 0x88
    unsigned long uniqueNo;     // 0x8C
    unsigned long reqBlocks;    // 0x90
    unsigned long reqInodes;    // 0x94
    unsigned long* answer;      // 0x98
    unsigned long homeBlocks;   // 0x9C
    unsigned long homeInodes;   // 0xA0
    unsigned long userBlocks;   // 0xA4
    unsigned long userInodes;   // 0xA8
    unsigned long workBlocks;   // 0xAC
    unsigned long workInodes;   // 0xB0
    const char** dir;           // 0xB4
    unsigned long unkB8;        // 0xB8
};

extern "C" {
long NANDRead(NANDFileInfo* info, void* buf, unsigned long length);
long NANDSeek(NANDFileInfo* info, long offset, long whence);
long NANDGetHomeDir(char* path);
long NANDGetStatus(const char* path, NANDStatus* stat);
long NANDSimpleSafeOpen(const char* path, NANDFileInfo* info, unsigned char mode, void* buf, unsigned long length);
long NANDSimpleSafeClose(NANDFileInfo* info);
}

#endif
