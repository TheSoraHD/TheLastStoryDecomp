#include "MP/CryptMP.h"
#include "atn/net/PacketPack.h"
#include "atn/MemoryManager.h"
#include "std/ios_init.h" // inferred: the __sinit (0x804AE7C4) constructs the MSL iostream statics
#include "sdk/dwc.h"
#include "atn/net/Manager.h"

// codegen: inline in the class (weak copy 0x804AE3C4); defined here so that atn/PPDATAU.cpp, which
// calls it, does not emit a copy
inline int atn::net::PacketPack::vf0C() {
    return 0;
}

extern "C" unsigned short OSCalcCRC16(const void* data, unsigned long len);

// inferred: global packet manager (lbl_8087F628) and packer (lbl_8087F62C)
extern "C" atn::net::PacketPack* lbl_8087F62C;

// codegen: getter of the packer, called out of line from about 200 places in the DOL (weak copy
// emitted after its first user): it is never inlined
__declspec(noinline) inline atn::net::PacketPack* fn_804AE3BC() {
    return lbl_8087F62C;
}

#include "atn/MtRandom_unk.h"

namespace MP {

char* CryptMP::vf0C() {
    if (m10 == 0) {
        RandomGen_unk gen(0xFC06A148);
        RandomGen_unk& rand = gen;
        unsigned int k;
        for (k = 0; k < vf10() * 2; k++) {
            m14[k] = (int)(93.0 * rand.Get_unk()) + 0x21;
        }
        m14[k] = 0;
        m10 = 1;
    }
    int j = 0;
    for (unsigned int k = 0; k < vf10() * 2; k++) {
        if ((int)k % 2 == 0) {
            m18[j++] = m14[k];
        }
    }
    int pos = 0;
    m18[j] = 0;
    unsigned long key = fn_806B3C20();
    for (unsigned int n = 0; n < vf10() / 4; n++) {
        unsigned long& word = *(unsigned long*)(m18 + pos);
        word ^= key;
        key = word;
        pos += sizeof(unsigned long);
    }
    return m18;
}

unsigned int CryptMP::vf10() {
    return 0x20;
}

unsigned char* CryptMP::vf1C(int flag, unsigned char* buf, int len) {
    int k;
    unsigned char* result;
    if (flag == 0) {
        result = buf + len;
        unsigned char* p = result;
        for (k = 0; k < 16; k++) {
            *p++ = (int)(93.0 * fn_800A2664()->Get_unk()) + 0x21;
        }
    } else {
        result = &buf[len - 16];
    }
    return result;
}

int CryptMP::vf14(unsigned char* dst, unsigned int dstSize, const unsigned char* src, unsigned int len) {
    unsigned short crc = OSCalcCRC16(src, len);
    if (len + 2 > dstSize) {
        return 0;
    }
    memcpy(dst + len, &crc, 2);
    return 1;
}

int CryptMP::vf18(unsigned char* data, int maxLen) {
    if (lbl_8087F628 == 0) {
        return 0;
    }
    unsigned char* p = data;
    while (true) {
        atn::net::PacketPack* pack = fn_804AE3BC();
        unsigned char end = pack->vf0C();
        unsigned char c = fn_804AE3BC()->fn_8050E410(&p, 0);
        if (c == end) {
            break;
        }
        if (p - data > maxLen) {
            return 0;
        }
    }
    p++;
    unsigned short crc = OSCalcCRC16(data, p - data);
    unsigned short stored;
    memcpy(&stored, p, 2);
    return crc == stored;
}


CryptMP::~CryptMP() {
    char* p = m14;
    if (p != 0) {
        atn::MemoryManager::Instance()->Free(p);
        m14 = 0;
    }
    p = m18;
    if (p != 0) {
        atn::MemoryManager::Instance()->Free(p);
        m18 = 0;
    }
}

} // namespace MP

inline atn::net::Crypt::~Crypt() {
    char* p = m08;
    if (p != 0) {
        atn::MemoryManager::Instance()->Free(p);
        m08 = 0;
    }
    p = m0C;
    if (p != 0) {
        atn::MemoryManager::Instance()->Free(p);
        m0C = 0;
    }
}
