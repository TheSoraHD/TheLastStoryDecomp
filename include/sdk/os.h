#ifndef SDK_OS_H
#define SDK_OS_H

// OS and cache functions of the RVL SDK used by the game (prototypes and layouts as in
// libs/RVL_SDK/include/revolution/os; OSThread is opaque here)
struct OSThread {
    unsigned char unk0[0x318];
};

struct OSThreadQueue {
    OSThread* head; // 0x0
    OSThread* tail; // 0x4
};

struct OSMutex {
    OSThreadQueue queue; // 0x0
    OSThread* thread;    // 0x8
    long lock;           // 0xC
    OSMutex* next;       // 0x10
    OSMutex* prev;       // 0x14
};

// bus clock of the console and the time base, a quarter of it (macros of revolution/os.h)
#define OS_BUS_CLOCK (*(unsigned int*)0x800000F8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)
#define OSTicksToSeconds(ticks) ((ticks) / OS_TIMER_CLOCK)
#define OSTicksToMilliseconds(ticks) ((ticks) / (OS_TIMER_CLOCK / 1000))
#define OSMillisecondsToTicks(msec) ((msec) * (OS_TIMER_CLOCK / 1000))
#define OSMicrosecondsToTicks(usec) (((usec) * (OS_TIMER_CLOCK / 125000)) / 8)

extern "C" {
void OSInitMutex(OSMutex* mutex);
void OSLockMutex(OSMutex* mutex);
void OSUnlockMutex(OSMutex* mutex);

int OSCreateThread(OSThread* thread, void* (*func)(void*), void* param, void* stack, unsigned long stackSize,
                   int priority, unsigned short attr);
long OSResumeThread(OSThread* thread);
int OSIsThreadSuspended(OSThread* thread);
int OSIsThreadTerminated(OSThread* thread);
void OSInitThreadQueue(OSThreadQueue* queue);
void OSSleepThread(OSThreadQueue* queue);
void OSWakeupThread(OSThreadQueue* queue);
void OSSleepTicks(long long ticks);

long long OSGetTime();
int OSDisableInterrupts();
int OSRestoreInterrupts(int level);

void OSReport(const char* msg, ...);
void OSPanic(const char* file, int line, const char* msg, ...);

void DCInvalidateRange(void* addr, unsigned long size);
void DCFlushRange(void* addr, unsigned long size);
void DCFlushRangeNoSync(void* addr, unsigned long size);
void DCZeroRange(void* addr, unsigned long size);
}

#endif
