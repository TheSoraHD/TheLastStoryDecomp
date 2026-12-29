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


#endif
