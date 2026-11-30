#ifndef ATN_AUDIODEVICE_H
#define ATN_AUDIODEVICE_H

// atn::AudioDevice (lbl_8087EE90, src/atn/AudioDevice.cpp): the sound device of the engine on the NW4R sound
// library (archive, player, heaps, effects and the sound ids of rsid.csv). The nw4r classes are declared with
// what the device uses (their real layouts are in libs/nw4r, out of the game include path).

#include "std/tree.h"
#include "sdk/dvd.h"
#include "atn/Memory.h"
#include "atn/Array_unk.h"
#include "atn/MemoryManager.h"
#include "atn/Csv.h"
#include "std/string.h"
#include "std/msl_common.h"
#include "std/new.h"
#include <boost/function.hpp>
#include "std/string_members.h"
#include "atn/SoundCore.h"
#include "nw4r/snd/DvdSoundArchive.h"
#include "nw4r/snd/Sound3DEngine.h"

extern "C" unsigned int fn_800DC6B4(const char*); // inferred: hash of a name
struct ReverbPreset_unk; // inferred: reverb preset of the map (src/atn/AudioDevice.cpp)

// inferred: std::map of MSL C++ (nodes {left, right, parent, value}); only what this file uses,
// names invented. Extra is the size of the word between the root and the leftmost node (the maps
// of 0x10 bytes have one).
template <class K, class V, int Extra>
class AudioMap_unk {
public:
    struct Value {
        Value() {}
        Value(const K& k, const V& v) : first(k), second(v) {}
        K first;
        V second;
    };
    struct Node {
        Node* mLeft;
        Node* mRight;
        Node* mParent;
        Value mValue;
    };

    AudioMap_unk() : mSize(0), mRoot(0), mLeftmost(end()) {}
    ~AudioMap_unk() {
        if (mRoot != 0) {
            Destroy(mRoot);
        }
    }
    Node* end() { return (Node*)&mRoot; }
    // inferred: MSL __tree::lower_bound, inlined by find (with the result declared before the node)
    Node* lower_bound_unk(const K& key) {
        Node* result = end();
        Node* node = mRoot;
        while (node != 0) {
            if (!(node->mValue.first < key)) {
                result = node;
                node = node->mLeft;
            } else {
                node = node->mRight;
            }
        }
        return result;
    }
    Node* find(const K& key) {
        Node* result = lower_bound_unk(key);
        if (result == end() || key < result->mValue.first) {
            result = end();
        }
        return result;
    }
    void clear() {
        if (mRoot != 0) {
            Destroy(mRoot);
            mSize = 0;
            mRoot = 0;
            mLeftmost = end();
        }
    }
    void Destroy(Node* node);
    static Node* __allocate() {
        Node* p = (Node*)::operator new(sizeof(Node));
        if (p == 0) {
            __msl_error("Memory allocation failure");
        }
        return p;
    }
    // inferred: frees the node if the construction does not finish (names invented)
    struct NodeHolder_unk {
        NodeHolder_unk(void* alloc, Node* node) : mAlloc(alloc), mNode(node) {}
        ~NodeHolder_unk() {
            if (mNode != 0) {
                delete mNode;
            }
        }
        Node* release() {
            Node* node = mNode;
            mNode = 0;
            return node;
        }
        void* mAlloc;
        Node* mNode;
    };
    Node* FindInsertPos(const K& key, Node*& pred, bool& left, bool& leftmost);
    Node* InsertNode(Node* parent, bool left, bool leftmost, const Value& value);
    void insert(const Value& value) {
        Node* pred;
        bool leftmost;
        bool left;
        Node* parent = FindInsertPos(value.first, pred, left, leftmost);
        if (pred == 0 || pred->mValue.first < value.first) {
            InsertNode(parent, left, leftmost, value);
        }
    }
    V& operator[](const K& key) {
        Node* pred;
        bool left;
        bool leftmost;
        Node* parent = FindInsertPos(key, pred, left, leftmost);
        Value* v;
        if (pred == 0 || (v = &pred->mValue, v->first < key)) {
            v = &InsertNode(parent, left, leftmost, Value(key, V()))->mValue;
        }
        return v->second;
    }

    unsigned long mSize;
    Node* mRoot;
    unsigned char mExtra[Extra];
    Node* mLeftmost;
};

template <class K, class V, int Extra>
typename AudioMap_unk<K, V, Extra>::Node* AudioMap_unk<K, V, Extra>::FindInsertPos(const K& key, Node*& pred,
                                                                                   bool& left, bool& leftmost) {
    pred = 0;
    Node* parent = end();
    Node* node = mRoot;
    left = true;
    leftmost = true;
    while (node != 0) {
        parent = node;
        if (key < node->mValue.first) {
            node = node->mLeft;
            left = true;
        } else {
            pred = node;
            node = node->mRight;
            left = false;
            leftmost = false;
        }
    }
    return parent;
}

template <class K, class V, int Extra>
typename AudioMap_unk<K, V, Extra>::Node* AudioMap_unk<K, V, Extra>::InsertNode(Node* parent, bool left,
                                                                                bool leftmost, const Value& value) {
    if (mSize == 0xFFFFFFFF) {
        __msl_error("tree::insert length error");
    }
    NodeHolder_unk holder(&mRoot, __allocate());
    ::new (&holder.mNode->mValue) Value(value);
    Node* node = holder.release();
    node->mRight = 0;
    node->mLeft = 0;
    ::new (&node->mParent) Node*(parent);
    if (left) {
        parent->mLeft = node;
    } else {
        parent->mRight = node;
    }
    mSize++;
    std::__red_black_tree_void::balance_insert((std::__tree_node_base_void*)node, (std::__tree_node_base_void*)mRoot);
    if (leftmost) {
        mLeftmost = node;
    }
    return node;
}

// inferred: release assert of the maps (the expression is evaluated, the result is ignored). It makes the
// recursive Destroy big enough for the inliner to expand two levels, as in the original (without it MWCC
// expands three).
#define AUDIOMAP_ASSERT(x) ((void)(x))

template <class K, class V, int Extra>
void AudioMap_unk<K, V, Extra>::Destroy(Node* node) {
    if (node->mLeft != 0) {
        AUDIOMAP_ASSERT(node->mLeft->mParent == node);
        Destroy(node->mLeft);
    }
    if (node->mRight != 0) {
        AUDIOMAP_ASSERT(node->mRight->mParent == node);
        Destroy(node->mRight);
    }
    delete node;
}

// inferred: the maps without the extra word
template <class K, class V>
class AudioMap_unk<K, V, 0> {
public:
    struct Value {
        K first;
        V second;
    };
    struct Node {
        Node* mLeft;
        Node* mRight;
        Node* mParent;
        Value mValue;
    };

    AudioMap_unk() : mSize(0), mRoot(0), mLeftmost(end()) {}
    ~AudioMap_unk() {
        if (mRoot != 0) {
            Destroy(mRoot);
        }
    }
    Node* end() { return (Node*)&mRoot; }
    // inferred: MSL __tree::lower_bound, inlined by find
    Node* lower_bound_unk(const K& key) {
        Node* result = end();
        Node* node = mRoot;
        while (node != 0) {
            if (!(node->mValue.first < key)) {
                result = node;
                node = node->mLeft;
            } else {
                node = node->mRight;
            }
        }
        return result;
    }
    // inferred: the key is copied to a local (gives the register of the key of fn_80049CDC)
    Node* find(const K& key) {
        K k = key;
        Node* result = lower_bound_unk(k);
        if (result == end() || k < result->mValue.first) {
            result = end();
        }
        return result;
    }
    void clear() {
        if (mRoot != 0) {
            Destroy(mRoot);
            mSize = 0;
            mRoot = 0;
            mLeftmost = end();
        }
    }
    void Destroy(Node* node);

    unsigned long mSize;
    Node* mRoot;
    Node* mLeftmost;
};

template <class K, class V>
void AudioMap_unk<K, V, 0>::Destroy(Node* node) {
    if (node->mLeft != 0) {
        AUDIOMAP_ASSERT(node->mLeft->mParent == node);
        Destroy(node->mLeft);
    }
    if (node->mRight != 0) {
        AUDIOMAP_ASSERT(node->mRight->mParent == node);
        Destroy(node->mRight);
    }
    delete node;
}

// inferred: the maps of the device are destroyed through five nested destructors (~AudioDevice tests
// the address of each map five times before the tree is freed), as the layers of an MSL std::map over
// its tree. Names invented.
template <class K, class V, int N>
struct AudioMapL1_unk : public AudioMap_unk<K, V, N> {
    ~AudioMapL1_unk() {}
};
template <class K, class V, int N>
struct AudioMapL2_unk : public AudioMapL1_unk<K, V, N> {
    ~AudioMapL2_unk() {}
};
template <class K, class V, int N>
struct AudioMapL3_unk : public AudioMapL2_unk<K, V, N> {
    ~AudioMapL3_unk() {}
};
template <class K, class V, int N>
struct AudioMapL4_unk : public AudioMapL3_unk<K, V, N> {
    ~AudioMapL4_unk() {}
};

// inferred: sound id of a name in rsid.csv (id and bank)
struct AudioSoundId_unk {
    int mId;
    int mBank;
};

// inferred: effect preset (0x28 bytes after the key; parameters of the reverb with their defaults)
struct AudioFxPreset_unk {
    AudioFxPreset_unk()
        : m00(0.02f), m08(0.6f), m0C(0.4f), m10(1.0f), m14(5), m18(0.02f), m20(0.0f), m24(1.0f) {}
    float m00;
    float m04;
    float m08;
    float m0C;
    float m10;
    int m14;
    float m18;
    int m1C;
    float m20;
    float m24;
};


extern "C" void OSLockMutex(OSMutex_unk* mutex);
extern "C" void OSUnlockMutex(OSMutex_unk* mutex);


// inferred: nw4r::ut::AutoMutexLock
struct AutoMutexLock_unk {
    AutoMutexLock_unk(OSMutex_unk& mutex) : mMutex(mutex) { OSLockMutex(&mMutex); }
    ~AutoMutexLock_unk() { OSUnlockMutex(&mMutex); }
    OSMutex_unk& mMutex;
};

namespace nw4r {
namespace snd {

class SoundHandle;


class SoundSystem {
public:
    static void InitSoundSystem(long priority, long dvdPriority);
    static void ShutdownSoundSystem();
};

class RemoteSpeaker {
public:
    void Setup(void (*callback)(long, long));
    void Shutdown(void (*callback)(long, long));
};

namespace detail {
class FrameHeap {
public:
    int GetCurrentLevel() const;
    unsigned long GetSize_unk() const; // inferred: MEMGetHeapTotalSize (libs/nw4r snd_FrameHeap.cpp)
    unsigned char m00[0x10];
};
struct FxReverbStdParam;
} // namespace detail

// inferred: the NW4R effects of the AUX bus (libs/ss_nw4r/include/nw4r/snd/Fx*.h); only the members
// used here. The destructors are inline in the NW4R headers: their weak copies are emitted here.
class FxBase {
public:
    virtual ~FxBase() {}
    virtual bool StartUp();
    virtual void Shutdown();
    virtual void UpdateBuffer(int channels, void** buffer, unsigned long size, int format, float sampleRate,
                              int mode);
    virtual void OnChangeOutputMode();

    unsigned char mFxLink[0x08]; // 0x04: ut::LinkListNode
};

class FxReverbStdDpl2 : public FxBase {
public:
    FxReverbStdDpl2();
    virtual ~FxReverbStdDpl2() {
        Shutdown();
        ReleaseWorkBuffer();
    }
    virtual bool AssignWorkBuffer(void* buffer, unsigned long size);
    virtual void ReleaseWorkBuffer();
    unsigned long GetRequiredMemSize();
    bool SetParam(const detail::FxReverbStdParam& param);

    unsigned char m0C[0x230 - 0x0C];
};

class FxChorus : public FxBase {
public:
    FxChorus();
    virtual ~FxChorus() {
        Shutdown();
        ReleaseWorkBuffer();
    }
    virtual bool AssignWorkBuffer(void* buffer, unsigned long size);
    virtual void ReleaseWorkBuffer();

    unsigned char m0C[0x184 - 0x0C];
};

class FxDelay : public FxBase {
public:
    FxDelay();
    virtual ~FxDelay() {
        Shutdown();
        ReleaseWorkBuffer();
    }
    virtual bool AssignWorkBuffer(void* buffer, unsigned long size);
    virtual void ReleaseWorkBuffer();

    unsigned char m0C[0xE8 - 0x0C];
};

enum OutputMode { OUTPUT_MODE_STEREO, OUTPUT_MODE_SURROUND, OUTPUT_MODE_DPL2, OUTPUT_MODE_MONO };

namespace detail {
// inferred: only the members used here; the master volume is a MoveValue at 0x1C (start, target,
// frames, current frame)
class AxManager {
public:
    static AxManager& GetInstance();
    OutputMode GetOutputMode();
    void SetOutputMode(OutputMode mode);
    void SetMasterVolume(float volume, int frames);
    bool AppendEffect(AuxBus bus, FxBase* fx);
    void ClearEffect(AuxBus bus, int frames);

    unsigned char m00[0x1C];
    float mMasterVolumeStart;  // 0x1C
    float mMasterVolumeTarget; // 0x20
    int mMasterVolumeFrames;   // 0x24
    int mMasterVolumeFrame;    // 0x28
};

class RemoteSpeakerManager {
public:
    static RemoteSpeakerManager& GetInstance();
    RemoteSpeaker& GetRemoteSpeaker(int i);
};
} // namespace detail

// The names of the classes are in the DOL (vtables 0x80796BF0 and 0x80796D38).

class SoundArchivePlayer {
public:
    SoundArchivePlayer();
    ~SoundArchivePlayer();
    unsigned long GetRequiredMemSize(const SoundArchive* archive);
    unsigned long GetRequiredStrmBufferSize(const SoundArchive* archive);
    int Setup(const SoundArchive* archive, void* buffer, unsigned long size, void* strmBuffer,
              unsigned long strmSize);
    void Shutdown();
    void Update();
    int LoadGroup_unk(unsigned long id, const void* address, const void* waveDataAddress); // inferred
    unsigned char m00[0x0C];
    unsigned char mStartable[0xEC - 0x0C]; // 0x0C: inferred: SoundStartable base
};

// inferred: nw4r::snd::SoundHeap (vtable, mutex, frame heap)
class SoundHeap {
public:
    SoundHeap();
    ~SoundHeap();
    virtual void vf08();
    virtual void* Alloc(unsigned long size); // 0x0C
    int Create(void* buffer, unsigned long size);
    void Destroy();
    void Clear();
    int SaveState();
    void LoadState(int level);
    // inferred: inline members of the NW4R header
    int GetCurrentLevel() {
        AutoMutexLock_unk lock(mMutex);
        return mFrameHeap.GetCurrentLevel();
    }
    unsigned long GetFreeSize() {
        AutoMutexLock_unk lock(mMutex);
        return mFrameHeap.GetSize_unk();
    }
    bool IsValid() { return *(void**)&mFrameHeap != 0; }

    OSMutex_unk mMutex;          // 0x04
    detail::FrameHeap mFrameHeap; // 0x1C
};

} // namespace snd
} // namespace nw4r



namespace atn {

class AudioDevice;

// inferred: user parameter of Sound3DParam (soundUserParam): an attenuation shape
struct SoundShape_unk {
    int mType;      // 0x00
    Vector3 mCenter; // 0x04
    float mRadius;  // 0x10
};

// inferred: 3D sound engine of the device (AudioDevice::m900; atn/Sound3dEngine.cpp)
class Sound3dEngine : public nw4r::snd::Sound3DEngine {
public:
    typedef void (Sound3dEngine::*ShapeFunc)(const SoundShape_unk* shape, const Vector3& pos, float* volume);

    Sound3dEngine();
    virtual ~Sound3dEngine();

protected:
    virtual void UpdateAmbientParam(const nw4r::snd::Sound3DManager* manager, const nw4r::snd::Sound3DParam* param,
                                    unsigned long id, unsigned long updateFlag,
                                    nw4r::snd::SoundAmbientParam* ambientParam);

public:
    void fn_800CB09C(const SoundShape_unk* shape, const Vector3& pos, float* volume);
    void fn_800CB0A0(const SoundShape_unk* shape, const Vector3& pos, float* volume);
    void fn_800CB14C(const SoundShape_unk* shape, const Vector3& pos, float* volume);
    float fn_800CB1F4(AudioDevice* engine, const SoundCore* core);

    static const ShapeFunc sShapeFuncs[3];

    const nw4r::snd::Sound3DManager* mManager;   // 0x14
    const nw4r::snd::Sound3DListener* mListener; // 0x18
};

// inferred: data path of the device (fn_80046EE0; names invented)
struct AudioPath_unk {
    AudioPath_unk() : m00(-1) {}
    int m00;
    std::string mPath;
};


} // namespace atn

namespace nw4r {
namespace snd {
class SoundArchive;
class Sound3DEngine;
// inferred: only what atn::AudioDevice uses (implicit destructor: only its list at 0x0C)
class Sound3DManager {
public:
    Sound3DManager();
    unsigned long GetRequiredMemSize(const SoundArchive* archive);
    bool Setup(const SoundArchive* archive, void* buffer, unsigned long size);
    void SetEngine(Sound3DEngine* engine);

    // inferred: inline ut::LinkList<Sound3DListener, 0x64> members with the NW4R pointer assert
    // (atn/Sound3dListener.cpp)
    static ut::LinkListNode* GetNodeFromPointer(Sound3DListener* p) {
        if (p == 0) {
            db::Panic("LinkList.h", 0x233, "NW4R:Pointer must not be NULL (p)");
        }
        return &p->mLinkNode;
    }
    void Insert(ut::detail::LinkListImpl::Iterator it, Sound3DListener* p) { mList.Insert(it, GetNodeFromPointer(p)); }
    void PushBack(Sound3DListener* p) { Insert(mList.ut::detail::LinkListImpl::GetEndIter(), p); }
    void Erase(Sound3DListener* p) { mList.Erase(GetNodeFromPointer(p)); }

    typedef ut::LinkList<Sound3DListener, 0x64> ListenerList;
    const ListenerList& GetListenerList() const { return mList; }
    int GetMaxPriorityReduction() const { return mMaxPriorityReduction; }

    unsigned char m00[0x0C];
    ut::LinkList<Sound3DListener, 0x64> mList; // 0x0C: the listeners
    unsigned char m18[0x1C - 0x18];
    int mMaxPriorityReduction; // 0x1C
    unsigned char m20[0x2C - 0x20];
};
} // namespace snd
} // namespace nw4r

namespace atn {
typedef nw4r::snd::Sound3DManager Sound3DManager_unk;

// inferred: one bank (group of the sound archive) loaded or being loaded (0x54 bytes, names invented)
struct AudioBank_unk {
    // inferred: weak copy 0x800465E8 (constructor of the arrays of banks)
    AudioBank_unk() : mId(0), mRefCount(1), mHeapState(0), mState(0), mBusy(0), mBuffer0(0), mBuffer1(0) {}

    char mName[0x20];
    unsigned int mId;  // 0x20: sound archive item id + 1
    int mRefCount;     // 0x24
    int mHeapState;    // 0x28: state of the sound heap when the bank was loaded
    int mState;        // 0x2C: 0 load header, 1 load data, 2 attach, 3 done, 4 error
    int mBusy;         // 0x30: a DVD read is running
    unsigned int mInfo[6]; // 0x34: group info of the archive (offsets and sizes)
    void* mBuffer0;    // 0x4C
    void* mBuffer1;    // 0x50
};

class AudioDevice {
public:
    AudioDevice();
    virtual ~AudioDevice();

    // inferred: sound id of a label (from rsid.csv when it is loaded), 0 when unknown
    unsigned int GetSoundId_unk(const char* name) {
        if (m8E0 != 0) {
            AudioMap_unk<unsigned int, AudioSoundId_unk, 4>::Node* it = m8D0.find(fn_800DC6B4(name));
            if (it != m8D0.end()) {
                return it->mValue.second.mId + 1;
            }
            return 0;
        }
        if (m04 != 0) {
            return mArchive.ConvertLabelStringToGroupId(name) + 1;
        }
        return 0;
    }
    // inferred: index of the sound in the archive (name invented)
    int GetSoundIndex_unk(const char* name) { return GetSoundId_unk(name) - 1; }
    // inferred: name invented; as an accessor its test is not reused by the one of GetSoundId_unk
    // (fn_80049268 reads m04 again)
    bool IsInit_unk() const { return m04 != 0; }
    // inferred: names invented (fn_80049B74, fn_80049C3C, fn_80049CDC)
    unsigned int GetGroupId_unk(const char* name) {
        if (m8E0 != 0) {
            AudioMap_unk<unsigned int, AudioSoundId_unk, 4>::Node* it = m8D0.find(fn_800DC6B4(name));
            if (it != m8D0.end()) {
                return it->mValue.second.mId + 1;
            }
            return 0;
        }
        if (m04 != 0) {
            return mArchive.ConvertLabelStringToSoundId(name) + 1;
        }
        return 0;
    }
    int GetBank_unk(const char* name) {
        if (m8E0 != 0) {
            AudioMap_unk<unsigned int, AudioSoundId_unk, 4>::Node* it = m8D0.find(fn_800DC6B4(name));
            if (it != m8D0.end()) {
                return it->mValue.second.mBank;
            }
        }
        return 0;
    }
    const char* GetLabel_unk(unsigned int id) {
        if (m8E0 != 0) {
            AudioMap_unk<unsigned int, const char*, 0>::Node* it = m8E8.find(id - 1);
            if (it != m8E8.end()) {
                return it->mValue.second;
            }
            return 0;
        }
        if (m04 != 0) {
            return mArchive.GetSoundLabelString(id - 1);
        }
        return 0;
    }
    // inferred: frees a buffer of the memory manager (name invented)
    static void Free_unk(void*& p) {
        if (p != 0) {
            atn::MemoryManager::Instance()->Free(p);
            p = 0;
        }
    }
    // inferred: the queued banks are loading (names invented)
    bool IsQueueLoading_unk() {
        for (AudioBank_unk* it = mBankQueue.mData; it != mBankQueue.mData + mBankQueue.mSize; it++) {
            if (it->mState != 3 && it->mState != 4) {
                return true;
            }
        }
        return false;
    }
    // inferred: an extra bank is set (an accessor: the original reads m404 again in IsExtraLoading_unk)
    bool HasExtra_unk() const { return m404 != 0; }
    bool IsExtraLoading_unk() {
        if (m404 != 0 && mExtraBank.mState != 3 && mExtraBank.mState != 4) {
            return true;
        }
        return false;
    }
    void EraseBank_unk(AudioBank_unk* it) {
        if (it == mBanks.mData + mBanks.mSize) {
            return;
        }
        for (int i = it - mBanks.mData; i < mBanks.mSize - 1; i++) {
            mBanks.mData[i] = mBanks.mData[i + 1];
        }
        mBanks.mSize = mBanks.mSize - 1;
    }
    // inferred: unloads every bank (body of fn_80049654, inlined in fn_80047628)
    void UnloadBanks_unk() {
        if (m04 != 0) {
            mBanks.clear();
            m300.LoadState(0);
        }
    }

    int m04; // inferred: initialized
    nw4r::snd::DvdSoundArchive mArchive; // 0x08
    void* m194; // inferred: header buffer of the archive
    void* m198; // inferred: label buffer of the archive
    DVDFileInfo mBankFile;           // 0x19C: inferred: copy of the archive file (bank loads)
    nw4r::snd::SoundArchivePlayer mPlayer; // 0x1D8
    void* m2C4;
    void* m2C8;
    nw4r::snd::SoundHeap m2CC;           // inferred: heap of the bank queue
    void* m2F8;
    unsigned long m2FC;
    nw4r::snd::SoundHeap m300;           // inferred: heap of the banks
    void* m32C;
    nw4r::snd::SoundHeap m330;           // inferred: heap of the extra bank
    void* m35C;
    unsigned long m360;
    Sound3DManager_unk m364;
    void* m390;
    SimpleVector<AudioBank_unk> mBanks;      // 0x394
    SimpleVector<AudioBank_unk> mBankQueue;  // 0x3A0
    AudioBank_unk mExtraBank;              // 0x3AC
    int m400; // inferred: banks of the queue are being loaded
    int m404; // inferred: the extra bank is being loaded
    int m408; // inferred: the reverb is enabled
    unsigned int m40C;
    nw4r::snd::FxReverbStdDpl2 mReverb; // 0x410
    nw4r::snd::FxChorus mChorus;        // 0x640: inferred: never used after its construction
    nw4r::snd::FxDelay mDelay;          // 0x7C4: inferred: never used after its construction
    AudioMapL4_unk<int, AudioFxPreset_unk, 4> m8AC; // inferred: effect presets
    int m8BC;
    int m8C0;
    void* m8C4;
    unsigned long m8C8;
    int m8CC;
    AudioMapL4_unk<unsigned int, AudioSoundId_unk, 4> m8D0; // inferred: sound ids (rsid.csv)
    int m8E0;
    char* m8E4;
    AudioMapL4_unk<unsigned int, const char*, 0> m8E8; // inferred: labels of the sound ids
    AudioMapL4_unk<unsigned int, const char*, 0> m8F4;
    Sound3dEngine m900;
    AudioPath_unk m91C;
    // inferred: were extern "C" functions with the device (automatic names)
    int fn_80046EE0(const char*);
    void fn_80047628();
    void fn_80047B54(unsigned long);
    void fn_80047C74();
    void fn_80047D20();
    void fn_80047DCC();
    int fn_8004829C(const char**, unsigned int);
    void fn_8004895C();
    int fn_800489F4(const char*);
    int fn_80048F8C(const char*);
    int fn_80049268(const char*);
    void fn_8004937C(const char*);
    void fn_80049654();
    int fn_800496C0(const char*);
    int fn_800498A4();
    void fn_800498D4();
    int fn_800499D0();
    void fn_800499F4(int);
    float fn_80049A28();
    void fn_80049AAC(float);
    int fn_80049AE4(void*, unsigned long, void*);
    int fn_80049B08(void*, unsigned long, void*);
    int fn_80049B2C(unsigned long);
    unsigned int fn_80049B74(const char*);
    int fn_80049C3C(const char*);
    const char* fn_80049CDC(unsigned int); // inferred: label of a sound id
    unsigned int fn_80049D74(const char*);
    int fn_80049E3C(unsigned int); // inferred: the id is not used
    float fn_80049E44(const atn::SoundCore*);
    void fn_80049E54(const ReverbPreset_unk*);
    void fn_8004A03C();
    void fn_8004A1D4(int);
    void fn_8004A2CC(int, unsigned int, int);
    void fn_8004A388(int);
    void fn_8004A3FC(const char*);
    void fn_8004A660();
};

} // namespace atn

extern "C" atn::AudioDevice* lbl_8087EE90; // inferred: the sound device

#endif
