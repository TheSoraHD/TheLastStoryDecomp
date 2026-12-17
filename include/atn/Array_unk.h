#ifndef ATN_ARRAY_UNK_H
#define ATN_ARRAY_UNK_H

#include "atn/Memory.h"

extern "C" void* memset(void* dst, int c, unsigned long n);

namespace atn {

// atn::SimpleVector (name and operator[](int) from the RSO; the other method names are invented):
// growable array {size, capacity, data} allocated with new[]. Its
// members are defined in the class body: their literals are @STRING@ objects in .sdata
// (0x8087DF10/0x8087DF14 for the new[] of GimmickManager::fn_803EE7FC).
// inferred: non-template base of atn::SimpleVector holding the size: the size accessor is a single
// function for every element type (weak copy 0x803D6ED4 of game/GameUI.cpp, called out of line by
// GameUI on SimpleVector<CharaTask::Item14_unk> and by TacView on SimpleVector<CharaTask*>). Name invented.
class SimpleVectorBase_unk {
public:
    SimpleVectorBase_unk() : mSize(0) {}
    unsigned int size() const { return mSize; }

    unsigned int mSize;
};

template <class T>
class SimpleVector : public SimpleVectorBase_unk {
public:
    SimpleVector() : mCapacity(0), mData(0) {}
    // inferred: copy (weak copy 0x80544070 of Event/Sequence.cpp, called by the implicit copy of
    // Event::Actor; inlined in the copy of Event::ActorAnim_unk, 0x80543C00)
    SimpleVector(const SimpleVector& o) : mCapacity(0), mData(0) {
        Resize_unk(o.mSize);
        for (unsigned int i = 0; i < mSize; i++) {
            mData[i] = o[i];
        }
    }
    ~SimpleVector() {
        if (mData != 0) {
            delete[] mData;
        }
    }
    void clear() {
        mSize = 0;
        mCapacity = 0;
        if (mData != 0) {
            delete[] mData;
            mData = 0;
        }
    }
    // inferred: the heap is a parameter (CharaTask::vf50 reserves from heap 3)
    void reserve(unsigned int n, int heap = 0) {
        if (mCapacity > n) {
            return;
        }
        T* data = new ((MemoryTag)heap, "", "", 0) T[n];
        if (mData != 0) {
            // inferred: the ternary gives the register order of the original (0x803EE7FC)
            unsigned int count = (n > mSize) ? mSize : n;
            for (unsigned int i = 0; i < count; i++) {
                data[i] = mData[i];
            }
            delete[] mData;
        }
        mData = data;
        mCapacity = n;
    }
    // inferred: sets size and capacity to n, keeping the first elements (names invented;
    // CharaTask::fn_8017B1C4)
    void Resize_unk(unsigned int n) {
        T* data = (n != 0) ? new ((MemoryTag)0, "", "", 0) T[n] : 0;
        if (mData != 0) {
            unsigned int count = (n > mSize) ? mSize : n;
            for (unsigned int i = 0; i < count; i++) {
                data[i] = mData[i];
            }
            delete[] mData;
        }
        mData = data;
        mSize = n;
        mCapacity = n;
    }
    // inferred: same from the given heap; the weak copies of game/MotionCommand_unk.cpp
    // (0x801204A8, 0x80120C30, 0x80120D44, 0x80120E48) take a third argument they never read
    void Resize_unk(unsigned int n, int heap, int unused) {
        T* data = (n != 0) ? new ((MemoryTag)heap, "", "", 0) T[n] : 0;
        if (mData != 0) {
            unsigned int count = (n > mSize) ? mSize : n;
            for (unsigned int i = 0; i < count; i++) {
                data[i] = mData[i];
            }
            delete[] mData;
        }
        mData = data;
        mSize = n;
        mCapacity = n;
    }
    // inferred: copy of another vector (name invented; CharaTask::fn_8017B1C4)
    // inferred: the size through size() gives the register order of Event::DialogHead::fn_80227434
    void Assign_unk(const SimpleVector& o) {
        clear();
        Resize_unk(o.size());
        for (unsigned int i = 0; i < mSize; i++) {
            mData[i] = o[i];
        }
    }
    // inferred: same body as Assign_unk, not a call to it (registers of atn::Model::fn_80094420)
    SimpleVector& operator=(const SimpleVector& o) {
        clear();
        Resize_unk(o.size());
        for (unsigned int i = 0; i < mSize; i++) {
            mData[i] = o[i];
        }
        return *this;
    }
    T& operator[](int i) { return mData[i]; }
    const T& operator[](int i) const { return mData[i]; }
    // inferred: the weak copy 0x8047AEBC (game/main.cpp, the frame callbacks) has the body of push_back one
    // inline level down (the stack slots of the boost::function temporaries of the two reserves and of the
    // assignment come out mirrored otherwise), while the users that inline push_back (GimmickManager
    // fn_803EE7FC, the vf50 of the enemies) and the weak copy of TacView take it directly: a second method
    // that appends through push_back. Name invented; defined in game/main.cpp, its only user (a parameter
    // name here takes an @N in every unit that includes this header).
    void Add_unk(const T&);
    void push_back(const T& value) {
        if (mData == 0 || mCapacity == 0) {
            reserve(8);
        } else if (mSize >= mCapacity) {
            reserve(mSize * 2);
        }
        mData[mSize] = value;
        mSize++;
    }

    unsigned int mCapacity;
    T* mData;
};

// inferred: non-template base of atn::SimpleArray holding the size: the size accessor is a single
// function for every element type (weak copy 0x80089ACC of atn/Model.cpp, called out of line by
// GameScene, EnvSeManager, MiniMapTask and PacketPack on arrays of different types). Name invented.
class SimpleArrayBase_unk {
public:
    SimpleArrayBase_unk() : mSize(0) {}
    unsigned int size() const { return mSize; }

    int mSize;
};

// atn::SimpleArray (name from the RSO: SimpleArray<T>, SetMotionParts takes a
// SimpleArray<CharaFaceControl::MotionPart>); array allocated once with new[] {size, data};
// member names invented
template <class T>
class SimpleArray : public SimpleArrayBase_unk {
public:
    SimpleArray() : mData(0) {}
    // inferred: weak copy 0x80514218 (inlined in the copy of a record of game/NewCampPartsGmk.cpp)
    SimpleArray(const SimpleArray& o) : mData(0) {
        Resize_unk(o.mSize, 0, 0);
        for (unsigned int i = 0; i < mSize; i++) {
            mData[i] = o.mData[i];
        }
    }
    ~SimpleArray() {
        if (mData != 0) {
            delete[] mData;
        }
        mData = 0;
        mSize = 0;
    }
    // inferred: same body as the destructor, called by the destructor of CampSaveLoad (inlined at
    // 0x801177E8) before the member is destroyed (name invented)
    void Free_unk() {
        if (mData != 0) {
            delete[] mData;
        }
        mData = 0;
        mSize = 0;
    }
    void Alloc(int n) {
        if (mData != 0) {
            delete[] mData;
        }
        mSize = n;
        // inferred: "!= 0", not "> 0": the test is folded but the store of the dead branch stays
        // (GimmickManager ctor, 0x803EE024)
        if (mSize != 0) {
            mData = new ((MemoryTag)1, "", "", 0) T[mSize];
        } else {
            mData = 0;
        }
        memset(mData, 0, mSize * sizeof(T));
    }
    // inferred: as Alloc, but from the given heap and without clearing (atn::LoadScene 0x804778DC
    // uses heap 0, atn::LoadModel 0x804749C8 heap 6)
    void Resize_unk(int n, int heap) {
        if (mData != 0) {
            delete[] mData;
        }
        mSize = n;
        if (mSize != 0) {
            mData = new ((MemoryTag)heap, "", "", 0) T[mSize];
        } else {
            mData = 0;
        }
    }
    // inferred: Resize_unk from heap 0 (weak copies 0x8004269C and 0x80042E28 in
    // game/AreaEffConfig.cpp; name invented)
    void Alloc0_unk(int n) { Resize_unk(n, 0, 0); }
    // inferred: weak copy inside AreaEffConfig's row assignment (0x80042EEC)
    SimpleArray& operator=(const SimpleArray& o) {
        Resize_unk(o.mSize, 0, 0);
        for (unsigned int i = 0; i < mSize; i++) {
            mData[i] = o[i];
        }
        return *this;
    }
    // inferred: as Resize_unk(n, heap); the third argument is the name of the owner, unused in release
    // (weak copies 0x803F0280-0x803F0538, game/GimmickStateCommand.cpp)
    void Resize_unk(int n, int heap, const char* name) {
        if (mData != 0) {
            delete[] mData;
        }
        mSize = n;
        if (mSize != 0) {
            mData = new ((MemoryTag)heap, "", "", 0) T[mSize];
        } else {
            mData = 0;
        }
    }
    // inferred: data pointer (weak copies 0x803C63C8... of game/GameScene.cpp; name invented)
    T* GetData_unk() const { return mData; }
    // inferred: resize keeping the first elements (weak copies 0x803C647C... of game/GameScene.cpp;
    // name invented). The third argument is the name of the owner, unused in release.
    void Grow_unk(unsigned int n, int heap, const char* name) {
        T* data;
        unsigned int old = mSize;
        if (n == old) {
            return;
        }
        mSize = n;
        data = mData;
        if (mSize != 0) {
            mData = new ((MemoryTag)heap, "", "", 0) T[mSize];
            if (data != 0 && old != 0) {
                for (unsigned int i = 0; i < (old < (unsigned int)mSize ? old : (unsigned int)mSize); i++) {
                    mData[i] = data[i];
                }
            }
        } else {
            mData = 0;
        }
        if (data != 0) {
            delete[] data;
        }
    }
    // name from the copies of game/GameScene.cpp (__vc__Q23atn31SimpleArray<Q22gs11NpcSetPoint>CFUi)
    T& operator[](unsigned int i) const { return mData[i]; }

    T* mData;
};

} // namespace atn

#endif
