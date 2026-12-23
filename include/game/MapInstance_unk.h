#ifndef GAME_MAPINSTANCE_UNK_H
#define GAME_MAPINSTANCE_UNK_H

// inferred: model instances placed by game/MapPartsLocatorSet (0x90 bytes, created with new(0xC));
// names invented (classes of game/MapInstance_unk.cpp)
#include "gmk/Lemon.h"

// inferred: LOD distances of a locator
struct MapLod_unk {
    const char* mName; // inferred: name of the model ("data/building/%s.building")
    float m04;
    float m08;
    float m0C;
};

// inferred: locator of a map model (name, position, rotation in degrees, scale)
struct MapLocator_unk {
    const char* mName;     // 0x00
    atn::Vector3 mPos;     // 0x04
    atn::Vector3 mRot;     // 0x10
    atn::Vector3 mScale;   // 0x1C
    unsigned char m28[0x04];
    MapLod_unk* mLod;      // 0x2C
};

// inferred: locator with a shear (m30: xy, m34: xz, m38: yz)
struct MapLocatorShear_unk : public MapLocator_unk {
    float m30;
    float m34;
    float m38;
};

class MapInstance_unk {
public:
    MapInstance_unk(const char* path, const MapLocator_unk* loc);
    MapInstance_unk(const char* path, const MapLocatorShear_unk* loc);
    int fn_80490DE8();
    void fn_80490E38();
    void fn_80490EA0(int arg);

    atn::ModelInstance mInst;  // 0x00
    unsigned int mHidden : 1;  // 0x88
    unsigned int mFrame : 15;
    unsigned int mId : 16;
    unsigned int mHash;        // 0x8C
};

// inferred: header of a chunk of a binary map file and of the file itself (16 bytes, as BinChunk_unk of
// atn/LH_Binary.cpp, the loader that turns the offsets into pointers); names invented
struct MapChunkHeader_unk {
    unsigned int mTag; // four-character code
    unsigned int mVersion;
    unsigned int m08;
    unsigned int mSize;
};

// inferred: chunk of locators of a map file ('locs': 0x3C bytes per locator, with a shear; 'loct': 0x30
// bytes), read by game/MapPartsLocatorSet (".building") and game/MapPartsGimmickLoc; names invented
struct MapLocatorTable_unk {
    // inferred: weak copy 0x80498E7C (game/MapPartsGimmickLoc)
    MapLocator_unk* GetLocator_unk(int i) {
        if (mHeader.mTag == 'locs') {
            return (MapLocator_unk*)(mLocators + i * 0x3C);
        }
        return (MapLocator_unk*)(mLocators + i * 0x30);
    }

    MapChunkHeader_unk mHeader;
    const char* mTexture; // 0x10: inferred: texture of the part (in "<dir>/textures/")
    int mCount;           // 0x14
    char* mLocators;      // 0x18
};

// inferred: map file with one chunk of locators (".building" files, locators of the gimmicks)
struct MapLocatorFile_unk {
    MapChunkHeader_unk mHeader;
    MapLocatorTable_unk mTable; // 0x10
};

#endif
