#include "game/MapPartsBase.h"

int MapPartsBase::vf30() {
    return 0;
}

void MapPartsBase::vf2C(unsigned int, int) {}

void MapPartsBase::vf28(atn::CsvTab*) {}

bool MapPartsBase::vf20(const atn::Vector3&) {
    return false;
}
MapPartsBase::MapPartsBase(atn::Task* parent, int type) : atn::Task(parent), mType(type), mNext(0) {}

// inferred: appends `part` at the end of the list that starts here (MapTask::CreateParts)
void MapPartsBase::fn_804963F8(MapPartsBase* part) {
    MapPartsBase* last = this;
    while (last->mNext != 0) {
        last = last->mNext;
    }
    last->mNext = part;
}

// inferred: sets the next part (MapTask::CreateParts)
void MapPartsBase::fn_80496414(MapPartsBase* next) {
    mNext = next;
}

void MapPartsBase::vf1C(atn::MindowsFolder*) {}
