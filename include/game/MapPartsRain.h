#ifndef GAME_MAPPARTSRAIN_H
#define GAME_MAPPARTSRAIN_H

namespace atn {
class MindowsFolder;
}

#include "atn/Csv.h"
#include "game/MapPartsBase.h"
#include "atn/Rain.h"
#include "math/Vec.h"

class MapPartsRain : public MapPartsBase {
public:
    MapPartsRain(atn::Task* parent, int type, atn::CsvTab* csv); // 0x8049CE40
    virtual ~MapPartsRain();
    virtual int vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf1C(atn::MindowsFolder* menu);

    // inferred: factory used by the map parts loader
    static MapPartsRain* fn_8049CDBC(atn::Task* parent, int type, atn::CsvTab* csv);
    void fn_8049D1A4(MapPartsRain* a, MapPartsRain* b, float t);
    // inferred: starts the rain when it is on (weak copy 0x804948D8, game/MapPartsBase.cpp)
    void fn_804948D8() {
        if (mOn != 0) {
            mRain.fn_800B2180();
        }
    }

    int mOn;          // 0x50
    atn::Rain mRain;  // 0x54: direction, colour, box, count, speeds, size and lengths of the CSV
    int mB4;
};

#endif
