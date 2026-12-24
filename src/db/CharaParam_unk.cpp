#include "db/CharaIdTable_unk.h"
#include "atn/LoadManager.h"
#include "game/CharaStatus.h"
#include "atn/Csv.h"
#include "atn/Memory.h"
#include "std/string.h"
#include "std/string_members.h"
#include <boost/tokenizer.hpp>

inline CharaStatusClearPair_unk::CharaStatusClearPair_unk() { memset(this, 0, sizeof(*this)); }

extern "C" int strcmp(const char* a, const char* b);
extern "C" int strncmp(const char* a, const char* b, unsigned long n);
extern "C" int atoi(const char* s);
extern "C" float fn_800DC288(const char* s);        // inferred: string to float
extern "C" unsigned int fn_800DC6B4(const char* s); // inferred: hash of a name

// inferred: resource manager (lbl_8087F518): loads a whole file / releases it
namespace atn {
class Loader;
}
extern "C" atn::Loader* lbl_8087F518;

// inferred: current field of the CSV reader (weak copy of an inline accessor of atn::CsvBase in
// another file; its name is unknown)

extern "C" CharaIdEntry_unk* fn_802091E8(int member);

// inferred: accessor of the resource manager (weak copy fn_8020A3E4)
inline atn::Loader* ResMgr_unk() {
    return lbl_8087F518;
}

// inferred: kind names (four tables; the third one has a free slot)
static const char* const sKindsA[8] = {"aN", "aI", "aF", "aW", "aE", "aH", "aD", "aS"};
static const char* const sKindsB[10] = {"SP", "HM", "GG", "LZ", "UD", "GI", "BS", "RN", "MN", "DM"};
static const char* const sKindsC[6] = {"cX", "cF", "cM", "cH", "cA"};
static const char* const sKindsD[4] = {"sN", "sM", "sW", "sR"};
static const char sFileNameStr[] = "/boot/chara_param.csv";
static const char* const sFileName = sFileNameStr; // inferred: .rodata array + .sdata2 pointer

static chr::CharaData_unk* sEntries;
static int sCount;

// inferred: index of a name in a table (0 if not found)
extern "C" int fn_802098E0(const char* name, const char* const* table, int count) {
    for (int i = 0; i < count; i++) {
        if (strcmp(name, table[i]) == 0) {
            return i;
        }
    }
    return 0;
}

// weak copy fn_8020A5D4 (tokenizer::assign): matches with the copy of the second separator string
// through a reference to *this in basic_string::operator= (std/string.h)
typedef boost::tokenizer<boost::char_separator<char> > Tokenizer_unk;

// inferred: loads /boot/chara_param.csv
// inferred: the pair values are indexed by the counter (a pointer stepped in the loop renumbers the
// saved registers of the whole function)
extern "C" void fn_80209960() {
    unsigned long size = 0;
    atn::Csv csv;
    if (sEntries == 0) {
        void* data = (ResMgr_unk())->fn_8046DC5C(sFileName, &size, 0x20);
        csv.SetData((const char*)data, size);
        while (csv.fn_8005BBF8() != 0) {
            if (strlen(csv.fn_8005B9CC()) != 0) {
                sCount++;
            }
        }
        sEntries = new ((MemoryTag)3, "", "", 0) chr::CharaData_unk[sCount];
        csv.SetData((const char*)data, size);
        int i = 0;
        while (csv.fn_8005BBF8() != 0) {
            const char* name = csv.fn_8005B9CC();
            if (strlen(name) == 0) {
                continue;
            }
            memset(&sEntries[i], 0, sizeof(chr::CharaData_unk));
            sEntries[i].mHash = fn_800DC6B4(name);
            csv.fn_8005B9CC(); // inferred: a column that is not used
            sEntries[i].mParam.m78 = atoi(csv.fn_8005B9CC());
            sEntries[i].mParam.m7C = atoi(csv.fn_8005B9CC());
            sEntries[i].mC8 = atoi(csv.fn_8005B9CC());
            sEntries[i].mCC = atoi(csv.fn_8005B9CC());
            sEntries[i].mParam.m80 = atoi(csv.fn_8005B9CC());
            sEntries[i].mParam.m98 = atoi(csv.fn_8005B9CC());
            sEntries[i].mParam.m84 = atoi(csv.fn_8005B9CC());
            sEntries[i].mParam.m88 = atoi(csv.fn_8005B9CC());
            if (sEntries[i].mParam.m88 <= 0) {
                sEntries[i].mParam.m88 = 100;
            }
            sEntries[i].mParam.m00 = fn_800DC288(csv.fn_8005B9CC());
            sEntries[i].mParam.m04 = fn_800DC288(csv.fn_8005B9CC());
            sEntries[i].mParam.m08 = fn_800DC288(csv.fn_8005B9CC());
            sEntries[i].mParam.m0C = fn_800DC288(csv.fn_8005B9CC());
            sEntries[i].mParam.m10 = fn_800DC288(csv.fn_8005B9CC());
            sEntries[i].mParam.m14 = fn_800DC288(csv.fn_8005B9CC());
            sEntries[i].mParam.m94 = atoi(csv.fn_8005B9CC());
            sEntries[i].mParam.m28 = fn_800DC288(csv.fn_8005B9CC());
            sEntries[i].mParam.m2C = fn_800DC288(csv.fn_8005B9CC());
            sEntries[i].mParam.m20 = atoi(csv.fn_8005B9CC());
            sEntries[i].mParam.m24 = atoi(csv.fn_8005B9CC());
            sEntries[i].mParam.m18 = fn_800DC288(csv.fn_8005B9CC());
            sEntries[i].mParam.m1C = fn_800DC288(csv.fn_8005B9CC());
            sEntries[i].mParam.m30 = atoi(csv.fn_8005B9CC());
            sEntries[i].mParam.m34 = atoi(csv.fn_8005B9CC());
            sEntries[i].m134 = fn_800DC288(csv.fn_8005B9CC());
            sEntries[i].mParam.m8C = fn_800DC288(csv.fn_8005B9CC());
            sEntries[i].mParam.m90 = fn_800DC288(csv.fn_8005B9CC());
            if (sEntries[i].mParam.m90 <= 0.0f) {
                sEntries[i].mParam.m90 = 5.0f;
            }
            std::string str(csv.fn_8005B9CC());
            Tokenizer_unk tok(str, boost::char_separator<char>(":"));
            int n = 0;
            for (Tokenizer_unk::iterator it = tok.begin(); it != tok.end() && n < 7; it++) {
                sEntries[i].mParam.m38[n] = fn_800DC288(it->c_str());
                n++;
            }
            str = csv.fn_8005B9CC();
            tok.assign(str, boost::char_separator<char>(":"));
            n = 0;
            for (Tokenizer_unk::iterator it = tok.begin(); it != tok.end() && n < 7; it++) {
                sEntries[i].mParam.m54[n] = fn_800DC288(it->c_str());
                n++;
            }
            sEntries[i].m124 = fn_800DC288(csv.fn_8005B9CC());
            sEntries[i].m128 = atoi(csv.fn_8005B9CC());
            sEntries[i].m12C = atoi(csv.fn_8005B9CC());
            sEntries[i].m130 = atoi(csv.fn_8005B9CC());
            sEntries[i].mD0 = atoi(csv.fn_8005B9CC());
            sEntries[i].m11C = atoi(csv.fn_8005B9CC());
            for (int j = 0; j < 4; j++) {
                if (strcmp(csv.fn_8005B9CC(), "") == 0) {
                    sEntries[i].mD4[j] = 3;
                    sEntries[i].mD8[j] = 0;
                } else {
                    if (strncmp(csv.GetField_unk(), "ws", 2) == 0) {
                        sEntries[i].mD4[j] = 0;
                    } else if (strncmp(csv.GetField_unk(), "wg", 2) == 0) {
                        sEntries[i].mD4[j] = 1;
                    } else {
                        sEntries[i].mD4[j] = 2;
                    }
                    sEntries[i].mD8[j] = atoi(csv.GetField_unk() + 2);
                }
            }
            for (int j = 0; j < 4; j++) {
                CharaStatusClearPair_unk pair;
                int count = 0;
                std::string text(csv.fn_8005B9CC());
                Tokenizer_unk pairTok(text, boost::char_separator<char>(":"));
                for (Tokenizer_unk::iterator it = pairTok.begin(); it != pairTok.end() && count < 2; ++it) {
                    pair.m[count] = atoi(it->c_str());
                    count++;
                }
                static_cast<CharaStatusPair_unk&>(sEntries[i].mE8[j]) = pair;
            }
            for (int j = 0; j < 5; j++) {
                sEntries[i].m108[j] = atoi(csv.fn_8005B9CC() + 2);
            }
            sEntries[i].mParam.m9C = atoi(csv.fn_8005B9CC());
            sEntries[i].m138 = fn_800DC288(csv.fn_8005B9CC());
            sEntries[i].m120[0] = fn_802098E0(csv.fn_8005B9CC(), sKindsA, 8);
            sEntries[i].m120[1] = fn_802098E0(csv.fn_8005B9CC(), sKindsB, 10);
            sEntries[i].m120[2] = fn_802098E0(csv.fn_8005B9CC(), sKindsC, 5);
            sEntries[i].m120[3] = fn_802098E0(csv.fn_8005B9CC(), sKindsD, 4);
            sEntries[i].mC4 = atoi(csv.fn_8005B9CC());
            i++;
        }
        (ResMgr_unk())->fn_8046DD20(data);
    }
}

// inferred: parameters of a character by name (the first entry if unknown)
extern "C" chr::CharaData_unk* fn_8020A81C(const char* name) {
    if (name != 0) {
        unsigned int hash = fn_800DC6B4(name);
        for (int i = 0; i < sCount; i++) {
            if (hash == sEntries[i].mHash) {
                return &sEntries[i];
            }
        }
    }
    return sEntries;
}

// inferred: parameters of a party member
extern "C" chr::CharaData_unk* fn_8020A888(int member) {
    CharaIdEntry_unk* entry = fn_802091E8(member);
    if (entry != 0) {
        return fn_8020A81C(entry->m14);
    }
    return 0;
}
