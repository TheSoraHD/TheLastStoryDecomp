#ifndef ATN_LH_MODEL_H
#define ATN_LH_MODEL_H

#include "atn/LoadHandle.h"

struct ModelData_unk; // atn/ModelPose_unk.h

namespace atn {

class Matrix3x4;

// inferred from __vt__Q23atn8LH_Model (0x8078FE00)
class LH_Model : public LoadHandle {
public:
    atn::Matrix3x4* fn_80476130();
    void* fn_8047614C(int);
    void* fn_80476170(int);
    void* fn_80476194();
    void* fn_804761B0();
    short* fn_804761CC();
    int fn_804761E8();
    int fn_80476204();
    virtual void vf0C(const char* path); // 0x80475E14: adds ".model" when the path has no
                                         // ".model"/".shader" extension
    virtual ~LH_Model(); // inferred: weak copy 0x80089C8C, defined in atn/Model.cpp after its first user

    ModelData_unk* fn_80475DF8(); // inferred: returns the loaded model data (LoadModel::m5C)
};

} // namespace atn

#endif
