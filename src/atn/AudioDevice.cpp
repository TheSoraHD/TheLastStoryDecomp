// atn/AudioDevice.cpp: the sound engine of the game (atn::AudioDevice, singleton lbl_8087EE90).
// It owns the NW4R sound archive (DVD), its player, three sound heaps, the 3D sound manager, the
// effects of the AUX bus, the list of loaded banks (groups of the archive) and the sound id table
// read from "rsid.csv". Only the members used here are declared; the NW4R classes are not
// reconstructed (their functions keep the fn_ names).
#include "std/tree.h"
#include "atn/Memory.h"
#include "atn/Array_unk.h"
#include "atn/MemoryManager.h"
#include "atn/Csv.h"
#include "std/string.h"
#include "std/msl_common.h"
#include "std/new.h"
#include <boost/function.hpp>
#include "std/string_members.h"
#include "atn/DebugMessages_unk.h"

extern "C" int sprintf(char* s, const char* format, ...);
extern "C" unsigned long strlen(const char* s);
extern "C" void OSSleepTicks(long long ticks);



extern "C" unsigned int fn_800DC6B4(const char* s); // inferred: hash of a name
extern "C" int fn_800DC12C(const char* s);          // inferred: atoi

// inferred: per-frame callbacks (also run by atn::LoadHandle and main)
typedef atn::SimpleVector<boost::function<void()> > FrameCallbacks_unk;
extern "C" FrameCallbacks_unk* lbl_8087EE94;


#include "atn/AudioDevice.h"

using atn::AudioBank_unk;
using atn::AudioDevice;
using atn::Sound3DManager_unk;

extern "C" int lbl_8087EE80;
extern "C" int lbl_8087EE84;
extern "C" unsigned int* lbl_8087EE88;
extern "C" char* lbl_8087EE8C;
extern "C" AudioDevice* lbl_8087EE90;

int lbl_8087EE80;
int lbl_8087EE84;
unsigned int* lbl_8087EE88;
char* lbl_8087EE8C;
AudioDevice* lbl_8087EE90;
FrameCallbacks_unk* lbl_8087EE94; // inferred: per-frame callbacks (filled by game/main.cpp)

// inferred: callbacks of the remote speaker (empty)
extern "C" void fn_80046220(int result, unsigned long arg) {
}

extern "C" void fn_80046224(int result, unsigned long arg) {
}

// inferred: calls every per-frame callback (same inline as game/main.cpp; name invented)
inline void CallAll_unk(FrameCallbacks_unk* callbacks) {
    for (unsigned int i = 0; i < callbacks->size(); i++) {
        (*callbacks)[i]();
    }
}

// inferred: wait callback of the sound archive: runs the per-frame callbacks and sleeps 1 ms
extern "C" void fn_80046228() {
    FrameCallbacks_unk* callbacks = lbl_8087EE94;
    if (callbacks != 0) {
        CallAll_unk(callbacks);
    }
    OSSleepTicks((*(unsigned int*)0x800000F8 / 4) / 1000);
}

// inferred: error callback of the sound archive
extern "C" void fn_80046398(int error) {
    lbl_8087EE80 = 1;
    lbl_8087EE84 = error;
}

// inferred: creates the device
extern "C" void fn_800463A8() {
    if (lbl_8087EE90 == 0) {
        lbl_8087EE90 = new ((MemoryTag)10, "", "", 0) AudioDevice;
    }
}

extern "C" void* memset(void* dst, int c, unsigned long n);

// inferred: allocation of the device buffers (aligned to 32, heap 10)
static inline void* AudioAlloc_unk(unsigned long size) {
    return atn::MemoryManager::Instance()->AllocFromMem2(size, 0x20, (MemoryTag)10, "", "", 0, 0);
}

AudioDevice::AudioDevice()
    : m04(0), m194(0), m198(0), m2C4(0), m2C8(0), m2F8(0), m2FC(0), m32C(0), m35C(0), m360(0x1E000), m390(0),
      m404(0), m408(0), m40C(0), m8BC(0), m8C0(0), m8C4(0), m8C8(0), m8CC(1), m8E0(0), m8E4(0) {
    lbl_8087EE88 = new ((MemoryTag)10, "", "", 0) unsigned int[0x200];
    memset(lbl_8087EE88, 0, 0x800);
    lbl_8087EE8C = new ((MemoryTag)10, "", "", 0) char[0x100];
    memset(lbl_8087EE8C, 0, 0x100);
    sprintf(lbl_8087EE8C, "stream");
}

AudioDevice::~AudioDevice() {
    this->fn_80047628();
    delete[] lbl_8087EE88;
    lbl_8087EE88 = 0;
    delete[] lbl_8087EE8C;
    lbl_8087EE8C = 0;
}

extern "C" int fn_8006BA6C();                          // inferred: current language
extern "C" void fn_8006A9A4(std::string& path);        // inferred: path normalisation
extern "C" std::string fn_8006B53C(const std::string& path);
extern "C" std::string fn_8006B594(const std::string& path);
extern "C" int fn_8006AA20(const char* path);          // inferred: the file exists
extern "C" void fn_8006AD24(std::string& path, const std::string& name); // inferred: replaces the file name
extern "C" void AIInit(void* stack);
extern "C" void AXInit();
extern "C" unsigned char SCGetSoundMode();

// inferred: initializes the device with the sound archive `path`
int AudioDevice::fn_80046EE0(const char* path) {
    if (m04 != 0) {
        this->fn_80047628();
    }
    m91C.m00 = fn_8006BA6C();
    m91C.mPath = path;
    AIInit(0);
    AXInit();
    nw4r::snd::SoundSystem::InitSoundSystem(4, 3);
    std::string file(path);
    fn_8006A9A4(file);
    file = fn_8006B53C(file);
    if (fn_8006BA6C() == 0) {
        file = fn_8006B594(file);
    }
    if (fn_8006AA20(file.c_str()) == 0) {
        file = fn_8006B594(file);
        if (fn_8006AA20(file.c_str()) == 0) {
            return 0;
        }
    }
    std::string ids(file);
    fn_8006AD24(ids, std::string("rsid.csv"));
    if (fn_8006AA20(ids.c_str()) != 0) {
        this->fn_8004A3FC(ids.c_str());
    }
    mArchive.Open(file.c_str());
    unsigned long size = mArchive.mHeaderSize;
    m194 = AudioAlloc_unk(size);
    mArchive.LoadHeader(m194, size);
    mBankFile = mArchive.mFileInfo;
    if (m8E0 == 0) {
        unsigned long labelSize = mArchive.mLabelSize;
        m198 = AudioAlloc_unk(labelSize);
        mArchive.LoadLabelStringData(m198, labelSize);
    }
    unsigned long playerSize = mPlayer.GetRequiredMemSize(&mArchive);
    unsigned long strmSize = mPlayer.GetRequiredStrmBufferSize(&mArchive) * 2;
    m2C4 = AudioAlloc_unk(playerSize);
    m2C8 = AudioAlloc_unk(strmSize);
    memset(m2C4, 0, playerSize);
    memset(m2C8, 0, strmSize);
    mPlayer.Setup(&mArchive, m2C4, playerSize, m2C8, strmSize);
    unsigned long size3d = m364.GetRequiredMemSize(reinterpret_cast<const nw4r::snd::SoundArchive*>(&mArchive));
    m390 = AudioAlloc_unk(size3d);
    m364.Setup(reinterpret_cast<const nw4r::snd::SoundArchive*>(&mArchive), m390, size3d);
    m364.mMaxPriorityReduction = 0x20;
    m364.SetEngine(reinterpret_cast<nw4r::snd::Sound3DEngine*>(&m900));
    this->fn_80047B54(0x2D5000);
    unsigned char mode = SCGetSoundMode();
    if (mode == 0) {
        nw4r::snd::detail::AxManager::GetInstance().SetOutputMode(nw4r::snd::OUTPUT_MODE_MONO);
    } else if (mode == 2) {
        nw4r::snd::detail::AxManager::GetInstance().SetOutputMode(nw4r::snd::OUTPUT_MODE_DPL2);
    } else {
        nw4r::snd::detail::AxManager::GetInstance().SetOutputMode(nw4r::snd::OUTPUT_MODE_STEREO);
    }
    m04 = 1;
    return 1;
}


// inferred: shuts the device down
void AudioDevice::fn_80047628() {
    UnloadBanks_unk();
    this->fn_80047B54(0);
    mPlayer.Shutdown();
    mArchive.Close();
    AudioDevice::Free_unk(m194);
    AudioDevice::Free_unk(m198);
    AudioDevice::Free_unk(m2C4);
    AudioDevice::Free_unk(m2C8);
    AudioDevice::Free_unk(m390);
    m8D0.clear();
    m8E0 = 0;
    m8E8.clear();
    m8F4.clear();
    if (m8E4 != 0) {
        delete[] m8E4;
        m8E4 = 0;
    }
    nw4r::snd::SoundSystem::ShutdownSoundSystem();
    m04 = 0;
}

// inferred: sets the size of the bank heap
void AudioDevice::fn_80047B54(unsigned long size) {
    ((void)0); // inferred: release asserts (the original calls this function out of line)
    ((void)0);
    ((void)0);
    ((void)0);
    if (m04 == 0) {
        return;
    }
    if (m300.IsValid()) {
        if (size == m300.GetFreeSize()) {
            return;
        }
        m300.Clear();
        m300.Destroy();
        atn::MemoryManager::Instance()->Free(m32C);
        m32C = 0;
        mBanks.clear();
    }
    if (size != 0) {
        m32C = AudioAlloc_unk(size);
        memset(m32C, 0, size);
        m300.Create(m32C, size);
    }
}


// inferred: starts the reverb and the remote speaker
void AudioDevice::fn_80047C74() {
    if (m04 == 0) {
        return;
    }
    if (m408 != 0) {
        m8C4 = AudioAlloc_unk(m8C8);
        memset(m8C4, 0, m8C8);
        mReverb.AssignWorkBuffer(m8C4, m8C8);
    }
    nw4r::snd::detail::RemoteSpeakerManager::GetInstance().GetRemoteSpeaker(0).Setup(reinterpret_cast<void (*)(long, long)>(fn_80046220));
}

// inferred: stops them
void AudioDevice::fn_80047D20() {
    if (m04 == 0) {
        return;
    }
    if (m408 != 0) {
        this->fn_8004A1D4(0);
        mReverb.ReleaseWorkBuffer();
    }
    AudioDevice::Free_unk(m8C4);
    nw4r::snd::detail::RemoteSpeakerManager::GetInstance().GetRemoteSpeaker(0).Shutdown(reinterpret_cast<void (*)(long, long)>(fn_80046224));
}

// inferred: DVD read callback of the banks
extern "C" void fn_80047DBC(long result, DVDFileInfo_unk* fileInfo) {
    ((AudioBank_unk*)fileInfo->mUserData)->mBusy = 0;
}

extern "C" int DVDReadAsyncPrio(DVDFileInfo_unk* file, void* addr, long length, long offset,
                                void (*callback)(long, DVDFileInfo_unk*), int prio);


// inferred: updates the device and the loads of the banks
void AudioDevice::fn_80047DCC() {
    if (m04 == 0) {
        return;
    }
    mPlayer.Update();
    if (m400 != 0) {
        for (AudioBank_unk* bank = mBankQueue.mData;
             bank != mBankQueue.mData + mBankQueue.mSize; bank++) {
            if (bank->mBusy != 0) {
                break;
            }
            if (bank->mState == 0) {
                bank->mState = 1;
                bank->mBusy = 1;
                mBankFile.mUserData = bank;
                if (bank->mBuffer0 == 0 ||
                    DVDReadAsyncPrio(&mBankFile, bank->mBuffer0, bank->mInfo[3], bank->mInfo[2],
                                     fn_80047DBC, 2) == 0) {
                    bank->mState = 4;
                    bank->mBusy = 0;
                }
                break;
            } else if (bank->mState == 1) {
                bank->mState = 2;
                bank->mBusy = 1;
                mBankFile.mUserData = bank;
                if (bank->mBuffer1 == 0 ||
                    DVDReadAsyncPrio(&mBankFile, bank->mBuffer1, bank->mInfo[5], bank->mInfo[4],
                                     fn_80047DBC, 2) == 0) {
                    bank->mState = 4;
                    bank->mBusy = 0;
                }
                break;
            } else if (bank->mState == 2) {
                bank->mState = 3;
                if (mPlayer.LoadGroup_unk(bank->mId - 1, bank->mBuffer0, bank->mBuffer1) == 0) {
                    bank->mState = 4;
                }
            } else if (bank->mState == 4) {
                char buf[0x100];
                sprintf(buf, "SoundError: LoadError Bank[%s]\0", bank);
                if (lbl_8087EEB8 != 0) {
                    lbl_8087EEB8->fn_800697D8(buf);
                }
                bank->mState = 3;
            }
        }
        m400 = 0;
        for (AudioBank_unk* bank = mBankQueue.mData;
             bank != mBankQueue.mData + mBankQueue.mSize; bank++) {
            if (bank->mState != 3 && bank->mState != 4) {
                m400 = 1;
                return;
            }
        }
    } else if (m404 != 0) {
        AudioBank_unk* bank = &mExtraBank;
        if (bank->mBusy != 0) {
            return;
        }
        if (bank->mState == 0) {
            bank->mState = 1;
            bank->mBusy = 1;
            mBankFile.mUserData = bank;
            if (bank->mBuffer0 == 0 ||
                DVDReadAsyncPrio(&mBankFile, bank->mBuffer0, bank->mInfo[3], bank->mInfo[2], fn_80047DBC,
                                 2) == 0) {
                bank->mState = 4;
                bank->mBusy = 0;
            }
        } else if (bank->mState == 1) {
            bank->mState = 2;
            bank->mBusy = 1;
            mBankFile.mUserData = bank;
            if (bank->mBuffer1 == 0 ||
                DVDReadAsyncPrio(&mBankFile, bank->mBuffer1, bank->mInfo[5], bank->mInfo[4], fn_80047DBC,
                                 2) == 0) {
                bank->mState = 4;
                bank->mBusy = 0;
            }
        } else if (bank->mState == 2) {
            bank->mState = 3;
            if (mPlayer.LoadGroup_unk(bank->mId - 1, bank->mBuffer0, bank->mBuffer1) == 0) {
                bank->mState = 4;
            }
            m404 = 0;
        } else if (bank->mState == 4) {
            char buf[0x100];
            sprintf(buf, "SoundError: LoadError Extra Bank[%s]\0", bank);
            if (lbl_8087EEB8 != 0) {
                lbl_8087EEB8->fn_800697D8(buf);
            }
            bank->mState = 3;
            m404 = 0;
        }
    } else {
        for (AudioBank_unk* bank = mBanks.mData; bank != mBanks.mData + mBanks.mSize;
             bank++) {
            if (bank->mBusy != 0) {
                return;
            }
            if (bank->mState == 0) {
                bank->mState = 1;
                bank->mBusy = 1;
                mBankFile.mUserData = bank;
                if (bank->mBuffer0 == 0 ||
                    DVDReadAsyncPrio(&mBankFile, bank->mBuffer0, bank->mInfo[3], bank->mInfo[2],
                                     fn_80047DBC, 2) == 0) {
                    bank->mState = 4;
                    bank->mBusy = 0;
                }
                return;
            } else if (bank->mState == 1) {
                bank->mState = 2;
                bank->mBusy = 1;
                mBankFile.mUserData = bank;
                if (bank->mBuffer1 == 0 ||
                    DVDReadAsyncPrio(&mBankFile, bank->mBuffer1, bank->mInfo[5], bank->mInfo[4],
                                     fn_80047DBC, 2) == 0) {
                    bank->mState = 4;
                    bank->mBusy = 0;
                }
                return;
            } else if (bank->mState == 2) {
                bank->mState = 3;
                if (mPlayer.LoadGroup_unk(bank->mId - 1, bank->mBuffer0, bank->mBuffer1) == 0) {
                    bank->mState = 4;
                }
            } else if (bank->mState == 4) {
                char buf[0x100];
                sprintf(buf, "SoundError: LoadError Bank[%s]\0", bank);
                if (lbl_8087EEB8 != 0) {
                    lbl_8087EEB8->fn_800697D8(buf);
                }
                bank->mState = 3;
            }
        }
    }
}


// inferred: loads the banks `names` into the queue heap
int AudioDevice::fn_8004829C(const char** names, unsigned int n) {
    if (m2F8 == 0) {
        m2FC = 0;
        for (unsigned int i = 0; i < n; i++) {
            const char* name = names[i];
            if (name != 0 && strlen(name) != 0) {
                unsigned int info[6];
                mArchive.detail_ReadGroupInfo(GetSoundId_unk(name) - 1, reinterpret_cast<nw4r::snd::SoundArchive::GroupInfo*>(info));
                m2FC += info[3];
                m2FC += info[5];
                m2FC += 0x100;
            }
        }
        m2F8 = AudioAlloc_unk(m2FC);
        memset(m2F8, 0, m2FC);
    }
    if (!m2CC.IsValid()) {
        m2CC.Create(m2F8, m2FC);
    }
    for (unsigned int i = 0; i < n; i++) {
        const char* name = names[i];
        if (name != 0 && strlen(name) != 0) {
            unsigned int id = GetSoundId_unk(name);
            AudioBank_unk bank;
            sprintf(bank.mName, "%s\0", names[i]);
            bank.mId = id;
            mArchive.detail_ReadGroupInfo(id - 1, reinterpret_cast<nw4r::snd::SoundArchive::GroupInfo*>(bank.mInfo));
            bank.mBuffer0 = m2CC.Alloc(bank.mInfo[3]);
            bank.mBuffer1 = m2CC.Alloc(bank.mInfo[5]);
            m2CC.SaveState();
            bank.mHeapState = m2CC.GetCurrentLevel();
            mBankQueue.push_back(bank);
            m400 = 1;
        }
    }
    return 1;
}

// inferred: unloads the bank queue
void AudioDevice::fn_8004895C() {
    if (m04 == 0) {
        return;
    }
    if (m2CC.IsValid()) {
        m2CC.Clear();
        m2CC.Destroy();
        atn::MemoryManager::Instance()->Free(m2F8);
        m2F8 = 0;
    }
    mBankQueue.clear();
    m400 = 0;
}

// inferred: loads a bank (reference counted)
int AudioDevice::fn_800489F4(const char* name) {
    if (m04 == 0) {
        return 1;
    }
    if (name == 0 || strlen(name) == 0) {
        return 0;
    }
    unsigned int id = GetSoundId_unk(name);
    for (AudioBank_unk* it = mBanks.mData; it != mBanks.mData + mBanks.mSize; it++) {
        if (id == it->mId) {
            it->mRefCount++;
            return 1;
        }
    }
    AudioBank_unk bank;
    sprintf(bank.mName, "%s\0", name);
    bank.mId = id;
    mArchive.detail_ReadGroupInfo(id - 1, reinterpret_cast<nw4r::snd::SoundArchive::GroupInfo*>(bank.mInfo));
    bank.mBuffer0 = m300.Alloc(bank.mInfo[3]);
    bank.mBuffer1 = m300.Alloc(bank.mInfo[5]);
    m300.SaveState();
    bank.mHeapState = m300.GetCurrentLevel();
    mBanks.push_back(bank);
    return 1;
}

// inferred: a bank (or any bank when name is 0) is still loading
int AudioDevice::fn_80048F8C(const char* name) {
    if (m04 == 0) {
        return 0;
    }
    if (name == 0) {
        for (AudioBank_unk* it = mBanks.mData; it != mBanks.mData + mBanks.mSize; it++) {
            if (it->mState != 3 && it->mState != 4) {
                return 1;
            }
        }
        if (m400 != 0 && IsQueueLoading_unk()) {
            return 1;
        }
        if (HasExtra_unk() && IsExtraLoading_unk()) {
            return 1;
        }
    } else if (lbl_8087EE90->GetSoundIndex_unk(name) != 0xFFFFFFFF) {
        unsigned int id = GetSoundId_unk(name);
        for (AudioBank_unk* it = mBanks.mData; it != mBanks.mData + mBanks.mSize; it++) {
            if (id == it->mId && it->mState != 3 && it->mState != 4) {
                return 1;
            }
        }
    }
    return 0;
}

// inferred: the bank is loaded
int AudioDevice::fn_80049268(const char* name) {
    if (!IsInit_unk()) {
        return 1;
    }
    unsigned int id = GetSoundId_unk(name);
    for (AudioBank_unk* it = mBanks.mData; it != mBanks.mData + mBanks.mSize; it++) {
        if (id == it->mId) {
            return 1;
        }
    }
    return 0;
}

// inferred: releases a bank; the heap is rolled back to the highest state still in use
void AudioDevice::fn_8004937C(const char* name) {
    if (m04 == 0 || !m300.IsValid()) {
        return;
    }
    if (name == 0 || strlen(name) == 0) {
        return;
    }
    unsigned int id = GetSoundId_unk(name);
    AudioBank_unk* it = mBanks.mData;
    while (it != mBanks.mData + mBanks.mSize) {
        if (id == it->mId) {
            if (--it->mRefCount <= 0) {
                EraseBank_unk(it);
            } else {
                it++;
            }
        } else {
            it++;
        }
    }
    int level = 0;
    for (it = mBanks.mData; it != mBanks.mData + mBanks.mSize; it++) {
        if (level < it->mHeapState) {
            level = it->mHeapState;
        }
    }
    if (level < m300.GetCurrentLevel()) {
        m300.LoadState(level);
    }
}

// inferred: unloads every bank
void AudioDevice::fn_80049654() {
    UnloadBanks_unk();
}

// inferred: loads the extra bank
int AudioDevice::fn_800496C0(const char* name) {
    if (name == 0 || strlen(name) == 0) {
        return 0;
    }
    unsigned int id = GetSoundId_unk(name);
    if (mExtraBank.mId == id) {
        return 1;
    }
    m35C = AudioAlloc_unk(m360);
    memset(m35C, 0, m360);
    m330.Create(m35C, m360);
    AudioBank_unk* bank = &mExtraBank;
    sprintf(bank->mName, "%s\0", name);
    bank->mId = id;
    mArchive.detail_ReadGroupInfo(id - 1, reinterpret_cast<nw4r::snd::SoundArchive::GroupInfo*>(bank->mInfo));
    bank->mBuffer0 = m330.Alloc(bank->mInfo[3]);
    bank->mBuffer1 = m330.Alloc(bank->mInfo[5]);
    bank->mHeapState = m300.GetCurrentLevel(); // inferred: the original reads the bank heap here
    m404 = 1;
    return 1;
}

// inferred: the extra bank is loading
int AudioDevice::fn_800498A4() {
    return IsExtraLoading_unk();
}

// inferred: unloads the extra bank
void AudioDevice::fn_800498D4() {
    if (m04 == 0) {
        return;
    }
    if (m330.IsValid()) {
        m330.Clear();
        m330.Destroy();
        atn::MemoryManager::Instance()->Free(m35C);
        m35C = 0;
    }
    mExtraBank = AudioBank_unk();
    m404 = 0;
}

// inferred: output mode of the AX manager
int AudioDevice::fn_800499D0() {
    return nw4r::snd::detail::AxManager::GetInstance().GetOutputMode();
}

void AudioDevice::fn_800499F4(int mode) {
    nw4r::snd::detail::AxManager::GetInstance().SetOutputMode((nw4r::snd::OutputMode)mode);
}

// inferred: current master volume
float AudioDevice::fn_80049A28() {
    nw4r::snd::detail::AxManager* ax = &nw4r::snd::detail::AxManager::GetInstance();
    if (ax->mMasterVolumeFrame >= ax->mMasterVolumeFrames) {
        return ax->mMasterVolumeTarget;
    }
    return ax->mMasterVolumeStart + (float)ax->mMasterVolumeFrame * (ax->mMasterVolumeTarget - ax->mMasterVolumeStart) /
                                        (float)ax->mMasterVolumeFrames;
}

void AudioDevice::fn_80049AAC(float volume) {
    nw4r::snd::detail::AxManager::GetInstance().SetMasterVolume(volume, 0);
}

// inferred: starts a sound (the handle and the start info are passed through)
int AudioDevice::fn_80049AE4(void* handle, unsigned long id, void* info) {
    if (m04 == 0) {
        return 0;
    }
    return reinterpret_cast<nw4r::snd::SoundStartable*>(mPlayer.mStartable)
        ->detail_StartSound(static_cast<nw4r::snd::SoundHandle*>(handle), id - 1,
                            static_cast<const nw4r::snd::SoundStartable::StartInfo*>(info));
}

int AudioDevice::fn_80049B08(void* handle, unsigned long id, void* info) {
    if (m04 == 0) {
        return 0;
    }
    return reinterpret_cast<nw4r::snd::SoundStartable*>(mPlayer.mStartable)
        ->detail_PrepareSound(static_cast<nw4r::snd::SoundHandle*>(handle), id - 1,
                              static_cast<const nw4r::snd::SoundStartable::StartInfo*>(info));
}

// inferred: the sound is a stream
int AudioDevice::fn_80049B2C(unsigned long id) {
    if (m04 != 0) {
        return mArchive.GetSoundType(id - 1) == 2;
    }
    return 0;
}

// inferred: group id of a label
unsigned int AudioDevice::fn_80049B74(const char* name) {
    return GetGroupId_unk(name);
}

// inferred: bank of a label (rsid.csv)
int AudioDevice::fn_80049C3C(const char* name) {
    return GetBank_unk(name);
}

// inferred: label of a sound id
const char* AudioDevice::fn_80049CDC(unsigned int id) {
    return GetLabel_unk(id);
}

unsigned int AudioDevice::fn_80049D74(const char* name) {
    return GetSoundId_unk(name);
}

int AudioDevice::fn_80049E3C(unsigned int) {
    return 1;
}

float AudioDevice::fn_80049E44(const atn::SoundCore* core) {
    return m900.fn_800CB1F4(this, core);
}

// inferred: one row of /boot/reverb_preset_param.csv (db/ReverbPresetParam_unk.cpp)
struct ReverbPreset_unk {
    int mId;
    int mType;
    float m08;
    float m0C;
    float m10;
    float m14;
    float m18;
    float m1C;
    float m20;
};


#define AUDIO_MAX_UNK(a, b) ((a) > (b) ? (a) : (b))
#define AUDIO_MIN_UNK(a, b) ((a) < (b) ? (a) : (b))

// inferred: adds a reverb preset
void AudioDevice::fn_80049E54(const ReverbPreset_unk* preset) {
    AudioFxPreset_unk param;
    param.m1C = preset->mType;
    param.m04 = preset->m08;
    param.m14 = AUDIO_MIN_UNK(AUDIO_MAX_UNK((int)preset->m0C, 5), 40) / 5 - 1;
    param.m0C = preset->m10;
    param.m18 = 0.05f;
    param.m00 = AUDIO_MIN_UNK(preset->m14, 0.05f);
    param.m08 = preset->m18;
    param.m20 = preset->m1C;
    param.m24 = preset->m20;
    param.m10 = 0.5f;
    AudioMap_unk<int, AudioFxPreset_unk, 4>::Value value;
    value.first = preset->mId;
    value.second = param;
    m8AC.insert(value);
    mReverb.SetParam(reinterpret_cast<const nw4r::snd::detail::FxReverbStdParam&>(param));
    unsigned long size = mReverb.GetRequiredMemSize();
    if (m8C8 < size) {
        m8C8 = size;
    }
}

// inferred: removes the reverb presets
void AudioDevice::fn_8004A03C() {
    this->fn_8004A1D4(0);
    m8AC.clear();
    m8C8 = 0;
    m8BC = 0;
    m8C0 = 0;
}


// inferred: selects the reverb preset (0: none)
void AudioDevice::fn_8004A1D4(int preset) {
    if (m408 == 0) {
        return;
    }
    if (preset == m8BC) {
        return;
    }
    m8C0 = m8BC;
    if (preset <= 0) {
        nw4r::snd::detail::AxManager::GetInstance().ClearEffect(nw4r::snd::AUX_A, 0);
        m8BC = 0;
        return;
    }
    AudioMap_unk<int, AudioFxPreset_unk, 4>::Node* it = m8AC.find(preset);
    if (it != m8AC.end()) {
        mReverb.SetParam(reinterpret_cast<const nw4r::snd::detail::FxReverbStdParam&>(it->mValue.second));
        if (m8BC <= 0) {
            nw4r::snd::detail::AxManager::GetInstance().AppendEffect(nw4r::snd::AUX_A, &mReverb);
        }
    }
    m8BC = preset;
}

// inferred: suspends the reverb (mask of the users, fade in milliseconds)
void AudioDevice::fn_8004A2CC(int suspend, unsigned int mask, int fade) {
    if (suspend != 0) {
        if (m40C == 0) {
            nw4r::snd::detail::AxManager::GetInstance().ClearEffect(nw4r::snd::AUX_A, fade * 1000 / 30);
        }
        m40C |= mask;
    } else {
        if ((m40C &= ~mask) == 0 && m8BC > 0) {
            nw4r::snd::detail::AxManager::GetInstance().AppendEffect(nw4r::snd::AUX_A, &mReverb);
        }
    }
}

extern "C" void AXSetCompressor(unsigned long on);

void AudioDevice::fn_8004A388(int on) {
    if (on != 0 && m8CC == 0) {
        AXSetCompressor(1);
        m8CC = 1;
    } else if (on == 0 && m8CC != 0) {
        AXSetCompressor(0);
        m8CC = 0;
    }
}

// inferred: resource manager (lbl_8087F518): loads a whole file / releases it
namespace atn {
class Loader;
}
extern "C" atn::Loader* lbl_8087F518;
extern "C" void* fn_8046DC5C(atn::Loader* mgr, const char* path, unsigned long* size, int align);
extern "C" void fn_8046DD20(atn::Loader* mgr, void* data);

// inferred: reads the sound id table (rsid.csv: label, id, bit, flag, bank)
void AudioDevice::fn_8004A3FC(const char* path) {
    if (m8E0 != 0) {
        return;
    }
    unsigned long size = 0;
    void* data = fn_8046DC5C(lbl_8087F518, path, &size, 0x20);
    atn::Csv csv;
    ((atn::CsvBase<char, ',', '\r', '"'>&)csv).SetData((const char*)data, size);
    do {
        char name[0x100];
        sprintf(name, "%s\0", csv.fn_8005B9CC());
        int id = fn_800DC12C(csv.fn_8005B9CC());
        int bit = fn_800DC12C(csv.fn_8005B9CC());
        if (fn_800DC12C(csv.fn_8005B9CC()) > 0) {
            lbl_8087EE88[bit / 32] |= 1 << (bit % 32);
        }
        int bank = fn_800DC12C(csv.fn_8005B9CC());
        AudioSoundId_unk& entry = m8D0[fn_800DC6B4(name)];
        entry.mId = id;
        entry.mBank = bank;
    } while (csv.fn_8005BBF8() != 0);
    fn_8046DD20(lbl_8087F518, data);
    m8E0 = 1;
}

// inferred: the weak copies of the maps follow the order of the original (0x8004A600-0x8004AD9C); the explicit
// instantiations place them as in the original, around the last function of the file
template AudioMap_unk<unsigned int, AudioSoundId_unk, 4>::Node*
AudioMap_unk<unsigned int, AudioSoundId_unk, 4>::FindInsertPos(const unsigned int& key, Node*& pred, bool& left,
                                                              bool& leftmost);

// inferred: empty (SoundManager::fn_800CE6E0 calls it with lbl_8087EE90 at the end of its update)
void AudioDevice::fn_8004A660() {}

template void AudioMap_unk<unsigned int, const char*, 0>::Destroy(Node* node);
template AudioMap_unk<unsigned int, AudioSoundId_unk, 4>::Node*
AudioMap_unk<unsigned int, AudioSoundId_unk, 4>::InsertNode(Node* parent, bool left, bool leftmost, const Value& value);
template void AudioMap_unk<unsigned int, AudioSoundId_unk, 4>::Destroy(Node* node);
template AudioMap_unk<int, AudioFxPreset_unk, 4>::Node*
AudioMap_unk<int, AudioFxPreset_unk, 4>::InsertNode(Node* parent, bool left, bool leftmost, const Value& value);
template void AudioMap_unk<int, AudioFxPreset_unk, 4>::Destroy(Node* node);
template AudioMap_unk<int, AudioFxPreset_unk, 4>::Node*
AudioMap_unk<int, AudioFxPreset_unk, 4>::FindInsertPos(const int& key, Node*& pred, bool& left, bool& leftmost);
