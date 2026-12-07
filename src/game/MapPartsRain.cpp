#include "game/MapPartsRain.h"
#include "atn/Memory.h"

extern "C" int strcmp(const char* a, const char* b);
extern "C" float fn_800DC288(const char* str); // inferred: string to float
extern "C" int fn_800DC12C(const char* str);    // inferred: string to int
// inferred: minimum and maximum rain drop count (.sdata 0x8087E0D0/0x8087E0D4). The original keeps the zero in
// .sdata, which MWCC only does with explicit_zero_data (approved exception, only around the zero definition).
extern "C" {
#pragma push
#pragma explicit_zero_data on
int lbl_8087E0D0 = 0;
#pragma pop
int lbl_8087E0D4 = 0x1000;
}

// inferred: clamp helper (the bounds are read twice at 0x8049CFB8)
template <class T>
inline T __Clamp_unk(T v, const T& lo, const T& hi) {
    return (v < lo) ? lo : ((v > hi) ? hi : v);
}

MapPartsRain* MapPartsRain::fn_8049CDBC(atn::Task* parent, int type, atn::CsvTab* csv) {
    if (parent != 0) {
        return new ((MemoryTag)12, "", "", 0) MapPartsRain(parent, type, csv);
    }
    return 0;
}

// inferred: the BOX corners are copied into a local box with the paired-single copy helper itself
// (src address hoisted before dst, as in the original); mRain.mArea = box reads mMax through box + 0xC
MapPartsRain::MapPartsRain(atn::Task* parent, int type, atn::CsvTab* csv)
    : MapPartsBase(parent, type), mOn(0) {
    const char* field = csv->mField;
    do {
        if (strcmp(field, "ON") == 0) {
            mOn = 1;
        } else if (strcmp(field, "COLOR") == 0) {
            atn::RainColor_unk color;
            color.r = fn_800DC288(csv->fn_8005B9CC());
            color.g = fn_800DC288(csv->fn_8005B9CC());
            color.b = fn_800DC288(csv->fn_8005B9CC());
            color.a = fn_800DC288(csv->fn_8005B9CC());
            mRain.mColor = color;
        } else if (strcmp(field, "DIR") == 0) {
            atn::Vector3 dir;
            dir.x = fn_800DC288(csv->fn_8005B9CC());
            dir.y = fn_800DC288(csv->fn_8005B9CC());
            dir.z = fn_800DC288(csv->fn_8005B9CC());
            mRain.mDirection = dir;
        } else if (strcmp(field, "COUNT") == 0) {
            int count = fn_800DC12C(csv->fn_8005B9CC());
            mRain.mCount = __Clamp_unk(count, lbl_8087E0D0, lbl_8087E0D4);
        } else if (strcmp(field, "SIZE") == 0) {
            mRain.mSize = fn_800DC288(csv->fn_8005B9CC());
        } else if (strcmp(field, "SPEED") == 0) {
            float min = fn_800DC288(csv->fn_8005B9CC());
            float max = fn_800DC288(csv->fn_8005B9CC());
            mRain.mMinSpeed = min;
            mRain.mMaxSpeed = max;
        } else if (strcmp(field, "LENGTH") == 0) {
            mRain.mLength = fn_800DC288(csv->fn_8005B9CC());
        } else if (strcmp(field, "LENGTHV") == 0) {
            mRain.mLengthVar = fn_800DC288(csv->fn_8005B9CC());
        } else if (strcmp(field, "BOX") == 0) {
            atn::Vector3 a;
            a.x = fn_800DC288(csv->fn_8005B9CC());
            a.y = fn_800DC288(csv->fn_8005B9CC());
            a.z = fn_800DC288(csv->fn_8005B9CC());
            atn::Vector3 b;
            b.x = fn_800DC288(csv->fn_8005B9CC());
            b.y = fn_800DC288(csv->fn_8005B9CC());
            b.z = fn_800DC288(csv->fn_8005B9CC());
            atn::RainBox_unk box;
            __VecCopy(&box.mMin.x, &a.x);
            __VecCopy(&box.mMax.x, &b.x);
            mRain.mArea = box;
        }
        field = csv->fn_8005B9CC();
    } while (field != 0 && strcmp("", field) != 0);
}

void MapPartsRain::fn_8049D1A4(MapPartsRain* a, MapPartsRain* b, float t) {
    mRain.fn_800B28F8(&a->mRain, &b->mRain, t);
}

void MapPartsRain::vf1C(atn::MindowsFolder* menu) {
    mRain.fn_800B23C8(menu);
}

MapPartsRain::~MapPartsRain() {}

int MapPartsRain::vf0C() {
    return 1;
}

void MapPartsRain::vf10() {
    if (mOn != 0) {
        mRain.fn_800B2D2C();
    }
}

void MapPartsRain::vf14() {
    if (mOn != 0) {
        mRain.fn_800B1C1C();
    }
}
