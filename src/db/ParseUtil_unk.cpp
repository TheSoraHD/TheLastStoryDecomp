#include "atn/Csv.h"
#include "atn/Memory.h"
#include "db/ParseUtil_unk.h"
#include "std/string.h"
#include "std/string_members.h"
#include <boost/tokenizer.hpp>

extern "C" int atoi(const char* s);
extern "C" char* strchr(const char* s, int c);
extern "C" float fn_800DC288(const char* s); // inferred: string to float
// inferred: copies a wide text to buf + pos and returns the next position (db/CharaIdTable_unk)
extern "C" int fn_802089C4(const wchar_t** out, const wchar_t* src, wchar_t* buf, int pos);

namespace atn {
// inferred: degrees to radians (math/Vec.h has it inline; here it is called out of line and its
// constant is not in this file's .sdata2, so it is only declared)
float DegToRad_unk(float deg);
} // namespace atn

typedef boost::tokenizer<boost::char_separator<char> > Tokenizer_unk;

void BulletParam_unk::fn_80219F84(atn::Csv* csv, int version, char* buf, wchar_t* texts, int* a, int* b) {
    this->mId = atoi(csv->fn_8005B9CC());
    // inferred: columns that are not used
    csv->fn_8005B9CC();
    csv->fn_8005B9CC();
    csv->fn_8005B9CC();
    this->mKind = atoi(csv->fn_8005B9CC());
    this->m10 = atoi(csv->fn_8005B9CC());
    this->m03 = atoi(csv->fn_8005B9CC());
    this->m02 = atoi(csv->fn_8005B9CC());
    this->m14 = atoi(csv->fn_8005B9CC());
    this->m18 = atoi(csv->fn_8005B9CC());
    this->m1C = atoi(csv->fn_8005B9CC());
    this->m20 = atoi(csv->fn_8005B9CC());
    this->m28 = fn_800DC288(csv->fn_8005B9CC());
    this->m2C = fn_800DC288(csv->fn_8005B9CC());
    this->m30 = fn_800DC288(csv->fn_8005B9CC());
    this->m34 = fn_800DC288(csv->fn_8005B9CC());
    this->m38 = fn_800DC288(csv->fn_8005B9CC());
    this->m3C = atoi(csv->fn_8005B9CC());
    this->m40 = fn_800DC288(csv->fn_8005B9CC());
    this->m44 = fn_800DC288(csv->fn_8005B9CC());
    this->m48 = atoi(csv->fn_8005B9CC());
    this->m4C = fn_800DC288(csv->fn_8005B9CC());
    this->m50 = atn::DegToRad_unk(fn_800DC288(csv->fn_8005B9CC()));
    this->m54 = fn_800DC288(csv->fn_8005B9CC());
    this->m58 = fn_800DC288(csv->fn_8005B9CC());
    this->m5C = atoi(csv->fn_8005B9CC());
    this->m64 = atoi(csv->fn_8005B9CC());
    this->m68 = atoi(csv->fn_8005B9CC());
    this->m6C = atoi(csv->fn_8005B9CC());

    std::string str;
    str = csv->fn_8005B9CC();
    Tokenizer_unk tok(str, boost::char_separator<char>(":"));
    int n = 0;
    memset(this->m74, 0, sizeof(this->m74));
    for (Tokenizer_unk::iterator it = tok.begin(); it != tok.end() && n < 7; it++) {
        this->m74[n] = fn_800DC288(it->c_str());
        n++;
    }

    str = csv->fn_8005B9CC();
    this->m90.mFlags = atoi(str.c_str());
    const char* second = strchr(str.c_str(), ':');
    if (second != 0) {
        this->m94 = atoi(second + 1);
    }

    memset(this->m98, 0, sizeof(this->m98));
    str = csv->fn_8005B9CC();
    tok.assign(str, boost::char_separator<char>(":"));
    n = 0;
    for (Tokenizer_unk::iterator it = tok.begin(); it != tok.end() && n < 4; it++) {
        this->m98[n] = atoi(it->c_str());
        n++;
    }

    // inferred: a list that is read but not used
    str = csv->fn_8005B9CC();
    tok.assign(str, boost::char_separator<char>(":"));
    for (Tokenizer_unk::iterator it = tok.begin(); it != tok.end(); it++) {
    }

    this->mA8 = atoi(csv->fn_8005B9CC());
    // inferred: columns that are not used
    csv->fn_8005B9CC();
    csv->fn_8005B9CC();
    csv->fn_8005B9CC();
    this->mAC = atoi(csv->fn_8005B9CC());
    this->mB0 = atoi(csv->fn_8005B9CC());
    this->m24 = atoi(csv->fn_8005B9CC());
}

BulletParam_unk::BulletParam_unk() {
    m00 = 2;
    mKind = 12;
    m02 = 10;
    m03 = 100;
    mId = 0;
    m10 = 0;
    mA8 = 0;
    mAC = 0;
    mB0 = 0;
    mB4 = 0;
    mB8 = 0.0f;
    m14 = 0;
    m18 = 0;
    m1C = 0;
    m20 = 0;
    m24 = 0;
    m28 = 1.0f;
    m2C = 1.0f;
    m30 = 1.0f;
    m34 = 1.0f;
    m38 = 1.0f;
    m3C = 0;
    m40 = 1.0f;
    m44 = 0.0f;
    m48 = 0;
    m4C = 1.0f;
    m50 = 1.5707964f;
    m54 = 0.0f;
    m58 = 30.0f;
    m5C = 100;
    m60 = 0;
    m64 = 6;
    m68 = 0;
    m6C = 0;
    m70 = 0;
    memset(m74, 0, sizeof(m74));
    m90.mFlags = 0;
    m94 = 0;
    memset(m98, 0, sizeof(m98));
    mName = 0;
    mText = 0;
}

void BulletParam_unk::fn_8021A5F8(atn::CsvU* csv, int version, char* buf, wchar_t* texts, int* a, int* b) {
    *b = fn_802089C4(&this->mName, csv->fn_8005B9CC(), texts, *b);
    *b = fn_802089C4(&this->mText, csv->fn_8005B9CC(), texts, *b);
}


// NONMATCHING: 98.06% - one instruction: the original copies the 0 of the first inlined bool from the
// result register (mr r4, r6) where here it is loaded again (li r4, 0); same in fn_8021A7A0
// (98.97%), fn_8021A9CC (98.06%) and fn_8021AA48 (97.86%). Tried if/else chains, a ternary, a local
// for the first test and other forms of the inlined predicates.
int BulletParam_unk::fn_8021A684() {
    bool result = false;
    if (fn_8021A77C() || (fn_8021A888() && !fn_8021A9CC())) {
        result = true;
    }
    return result;
}

bool BulletParam_unk::fn_8021A77C() {
    return this != 0 && this->mKind == 0;
}

bool BulletParam_unk::fn_8021A7A0() {
    bool result = false;
    if (fn_8021A888() || fn_8021A8D0() || fn_8021A918()) {
        result = true;
    }
    return result;
}

bool BulletParam_unk::fn_8021A888() {
    bool result = false;
    if ((this != 0 && this->mKind == 1) || fn_8021A960()) {
        result = true;
    }
    return result;
}

bool BulletParam_unk::fn_8021A8D0() {
    bool result = false;
    if ((this != 0 && this->mKind == 2) || fn_8021A984()) {
        result = true;
    }
    return result;
}

bool BulletParam_unk::fn_8021A918() {
    bool result = false;
    if ((this != 0 && this->mKind == 3) || fn_8021A9A8()) {
        result = true;
    }
    return result;
}

bool BulletParam_unk::fn_8021A960() {
    return this != 0 && this->mKind == 4;
}

bool BulletParam_unk::fn_8021A984() {
    return this != 0 && this->mKind == 5;
}

bool BulletParam_unk::fn_8021A9A8() {
    return this != 0 && this->mKind == 6;
}

bool BulletParam_unk::fn_8021A9CC() {
    bool result = false;
    if (fn_8021A960() || fn_8021A984() || fn_8021A9A8()) {
        result = true;
    }
    return result;
}

bool BulletParam_unk::fn_8021AA48() {
    bool result = false;
    if (fn_8021A8D0() && this != 0 && (this->mAC & 0x20) == 0x20) {
        result = true;
    }
    return result;
}
