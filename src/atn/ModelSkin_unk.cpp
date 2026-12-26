// atn/ModelSkin_unk.cpp: skin matrices streamed through the locked cache (file name invented).
//
// inferred: a file of its own, after atn/Model.cpp: the last function of the original Model.cpp is the weak copy of
// boost::function2<...>::dummy::nonnull (0x80099F70, the test of atn::Model::m35C), which MWCC emits behind every other function
// of the file.
#include "math/Vec.h"
#include "atn/SkinWeight_unk.h"

extern "C" unsigned long LCLoadData(void* dst, void* src, unsigned long size);
extern "C" void LCQueueWait(unsigned long len);

// inferred: double-buffered transfer of an array to the locked cache, 32 entries a block (buffers at
// 0xE0001800 and right after the first one); names invented
template <class T>
struct LCStream_unk {
    LCStream_unk(const T* src, int count) {
        mSrc = src;
        mCount = count;
        mIndex = 0;
        mBuf[0] = (T*)0xE0001800;
        mBuf[1] = (T*)(0xE0001800 + 32 * sizeof(T) + 32);
    }
    unsigned long Load_unk(int count) {
        mOffset[mIndex] = (unsigned long)mSrc & 31;
        unsigned long n = LCLoadData(mBuf[mIndex], (char*)mSrc - mOffset[mIndex], count * sizeof(T));
        mSrc += count;
        mCount -= count;
        return n;
    }

    const T* mSrc;
    int mCount;
    int mIndex;
    T* mBuf[2];
    int mOffset[2];
};

// inferred: skin matrices of the two-joint weights: out[i] = mats[w.mIndex0] * w.mWeight0 +
// mats[w.mIndex1] * w.mWeight1 (paired singles on the locked cache; asm approved for this function)
extern "C" asm void fn_80099F74(register const SkinWeight2_unk* w, register const atn::Matrix3x4* mats,
                     register atn::Matrix3x4* out, register int n) {
    nofralloc
    mtctr r6
    subi r5, r5, 0x8
L_80099F7C:
    lwz r7, 0x4(r3)
    lwz r8, 0xc(r3)
    lfs f0, 0x8(r3)
    lfs f1, 0x10(r3)
    mulli r7, r7, 0x30
    mulli r8, r8, 0x30
    psq_lux f2, r7, r4, 0, 0
    psq_lu f3, 0x8(r7), 0, 0
    psq_lu f4, 0x8(r7), 0, 0
    psq_lu f5, 0x8(r7), 0, 0
    psq_lu f6, 0x8(r7), 0, 0
    psq_lu f7, 0x8(r7), 0, 0
    psq_lux f8, r8, r4, 0, 0
    psq_lu f9, 0x8(r8), 0, 0
    psq_lu f10, 0x8(r8), 0, 0
    psq_lu f11, 0x8(r8), 0, 0
    psq_lu f12, 0x8(r8), 0, 0
    psq_lu f13, 0x8(r8), 0, 0
    ps_muls0 f2, f2, f0
    ps_muls0 f3, f3, f0
    ps_muls0 f4, f4, f0
    ps_muls0 f5, f5, f0
    ps_muls0 f6, f6, f0
    ps_muls0 f7, f7, f0
    ps_madds0 f2, f8, f1, f2
    ps_madds0 f3, f9, f1, f3
    ps_madds0 f4, f10, f1, f4
    ps_madds0 f5, f11, f1, f5
    ps_madds0 f6, f12, f1, f6
    ps_madds0 f7, f13, f1, f7
    psq_stu f2, 0x8(r5), 0, 0
    psq_stu f3, 0x8(r5), 0, 0
    psq_stu f4, 0x8(r5), 0, 0
    psq_stu f5, 0x8(r5), 0, 0
    psq_stu f6, 0x8(r5), 0, 0
    psq_stu f7, 0x8(r5), 0, 0
    addi r3, r3, 0x14
    bdnz L_80099F7C
    blr
}

// inferred: same with three joints (SkinWeight3_unk, 0x1C bytes; asm approved for this function)
extern "C" asm void fn_8009A018(register const SkinWeight3_unk* w, register const atn::Matrix3x4* mats,
                     register atn::Matrix3x4* out, register int n) {
    nofralloc
    mtctr r6
    subi r5, r5, 0x8
L_8009A020:
    lwz r7, 0x4(r3)
    lwz r8, 0xc(r3)
    lfs f0, 0x8(r3)
    lfs f1, 0x10(r3)
    mulli r7, r7, 0x30
    mulli r8, r8, 0x30
    psq_lux f2, r7, r4, 0, 0
    psq_lu f3, 0x8(r7), 0, 0
    psq_lu f4, 0x8(r7), 0, 0
    psq_lu f5, 0x8(r7), 0, 0
    psq_lu f6, 0x8(r7), 0, 0
    psq_lu f7, 0x8(r7), 0, 0
    psq_lux f8, r8, r4, 0, 0
    psq_lu f9, 0x8(r8), 0, 0
    psq_lu f10, 0x8(r8), 0, 0
    psq_lu f11, 0x8(r8), 0, 0
    psq_lu f12, 0x8(r8), 0, 0
    psq_lu f13, 0x8(r8), 0, 0
    ps_muls0 f2, f2, f0
    ps_muls0 f3, f3, f0
    ps_muls0 f4, f4, f0
    ps_muls0 f5, f5, f0
    ps_muls0 f6, f6, f0
    ps_muls0 f7, f7, f0
    ps_madds0 f2, f8, f1, f2
    ps_madds0 f3, f9, f1, f3
    ps_madds0 f4, f10, f1, f4
    ps_madds0 f5, f11, f1, f5
    ps_madds0 f6, f12, f1, f6
    ps_madds0 f7, f13, f1, f7
    lwz r8, 0x14(r3)
    lfs f1, 0x18(r3)
    mulli r8, r8, 0x30
    psq_lux f8, r8, r4, 0, 0
    psq_lu f9, 0x8(r8), 0, 0
    psq_lu f10, 0x8(r8), 0, 0
    psq_lu f11, 0x8(r8), 0, 0
    psq_lu f12, 0x8(r8), 0, 0
    psq_lu f13, 0x8(r8), 0, 0
    ps_madds0 f2, f8, f1, f2
    ps_madds0 f3, f9, f1, f3
    ps_madds0 f4, f10, f1, f4
    ps_madds0 f5, f11, f1, f5
    ps_madds0 f6, f12, f1, f6
    ps_madds0 f7, f13, f1, f7
    psq_stu f2, 0x8(r5), 0, 0
    psq_stu f3, 0x8(r5), 0, 0
    psq_stu f4, 0x8(r5), 0, 0
    psq_stu f5, 0x8(r5), 0, 0
    psq_stu f6, 0x8(r5), 0, 0
    psq_stu f7, 0x8(r5), 0, 0
    addi r3, r3, 0x1c
    bdnz L_8009A020
    blr
}

// inferred: skin matrices of the two-joint weights, streamed through the locked cache
// inferred: the block pointer is declared before the loop (registers of the queue count and the block)
extern "C" void fn_8009A0F8(atn::Matrix3x4* out, const atn::Matrix3x4* mats, const SkinWeight2_unk* w, int n) {
    if (n == 0) {
        return;
    }
    LCStream_unk<SkinWeight2_unk> stream(w, n);
    int first;
    first = (n >= 32) ? 32 : n;
    if (first != 0) {
        stream.Load_unk(first);
    }
    SkinWeight2_unk* cur;
    unsigned long pending = 0;
    do {
        int count = (n > 32) ? 32 : n;
        cur = stream.mBuf[stream.mIndex] + stream.mOffset[stream.mIndex];
        stream.mIndex = (stream.mIndex + 1) % 2;
        unsigned long loads;
        int next = (stream.mCount >= 32) ? 32 : stream.mCount;
        if (next != 0) {
            loads = stream.Load_unk(next);
        } else {
            loads = 0;
        }
        LCQueueWait(pending + loads);
        pending = 0;
        fn_80099F74(cur, mats, out, count);
        out += count;
        n -= count;
    } while (n > 0);
}

// inferred: same with three joints; the output pointer is advanced
extern "C" void fn_8009A2C0(atn::Matrix3x4** out, const atn::Matrix3x4* mats, const SkinWeight3_unk* w, int n) {
    if (n == 0) {
        return;
    }
    int first;
    LCStream_unk<SkinWeight3_unk> stream(w, n);
    first = (n >= 32) ? 32 : n;
    if (first != 0) {
        stream.Load_unk(first);
    }
    SkinWeight3_unk* cur;
    unsigned long pending = 0;
    do {
        int count = (n > 32) ? 32 : n;
        cur = stream.mBuf[stream.mIndex] + stream.mOffset[stream.mIndex];
        stream.mIndex = (stream.mIndex + 1) % 2;
        int next = (stream.mCount >= 32) ? 32 : stream.mCount;
        unsigned long loads;
        if (next != 0) {
            loads = stream.Load_unk(next);
        } else {
            loads = 0;
        }
        LCQueueWait(pending + loads);
        pending = 0;
        fn_8009A018(cur, mats, *out, count);
        *out += count;
        n -= count;
    } while (n > 0);
}

extern "C" void fn_8009A490(Mtx* out, const Mtx* a, const Mtx* b, int n, const Mtx root) {
    const Mtx* pa = a;
    const Mtx* pb = b;
    while (n != 0) {
        PSMTXConcat(*pb, *pa, *out);
        PSMTXConcat(root, *out, *out);
        out++;
        n--;
        pa++;
        pb++;
    }
}

// inferred: out[i] = root * mats[index[i]] * a[i]
extern "C" void fn_8009A504(Mtx* out, const Mtx* a, const Mtx* mats, const int* index, int n, const Mtx root) {
    const int* p = index;
    const Mtx* pa = a;
    while (n != 0) {
        PSMTXConcat(mats[*p], *pa, *out);
        PSMTXConcat(root, *out, *out);
        out++;
        pa++;
        p++;
        n--;
    }
}
