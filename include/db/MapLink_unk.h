#ifndef DB_MAPLINK_UNK_H
#define DB_MAPLINK_UNK_H

// inferred: destination of a map link: map id (kind and two numbers) and an entry point (8 bytes)
struct MapLinkJump_unk {
    MapLinkJump_unk() : mType(0), mMap(0), mPoint(0), mEntry(0) {}
    bool operator==(const MapLinkJump_unk& other) const {
        return mType == other.mType && mMap == other.mMap && mPoint == other.mPoint && mEntry == other.mEntry;
    }

    unsigned char mType;
    unsigned char mMap;
    unsigned char mPoint;
    int mEntry; // inferred: number after ':'
};

extern "C" MapLinkJump_unk* fn_80216544(int id, int chapter, int flag); // inferred: route data of the map table

extern "C" void fn_802150F0();
extern "C" const wchar_t* fn_802168BC(int id);
extern "C" int fn_80216908(int id);
extern "C" int fn_80216954(int index);
extern "C" int fn_80216988();

// inferred: how a map link is shown (2 bytes)
struct MapLinkDisp_unk {
    MapLinkDisp_unk() : mKind(0), mBold(0) {}
    bool operator==(const MapLinkDisp_unk& other) const { return mKind == other.mKind && mBold == other.mBold; }

    signed char mKind;
    unsigned char mBold : 1; // inferred: "bold"
};

extern "C" MapLinkDisp_unk* fn_80216700(int id, int a, int b);

#endif
