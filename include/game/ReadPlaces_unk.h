#ifndef GAME_READPLACES_UNK_H
#define GAME_READPLACES_UNK_H

#include "atn/Csv.h"
#include "atn/Util_unk.h"
#include "game/GameScene.h"
#include "game/GameTask.h"
#include "std/vector.h"

// inferred: reads a list of places of the route table by id, ended by 0: the same steps in the data files of a dozen
// enemies (names invented)
static inline void AddPlace_unk(std::vector<gs::WarpPoint*>& places, int id) {
    gs::WarpPoint* place = lbl_8087F430->m10D8->FindPlace_unk(id);
    if (place != 0) {
        places.push_back(place);
    }
}
static inline void ReadPlaces_unk(atn::Csv& csv, std::vector<gs::WarpPoint*>& places) {
    int id;
    do {
        id = fn_800DC12C(csv.fn_8005B9CC());
        AddPlace_unk(places, id);
    } while (id != 0);
}

#endif
