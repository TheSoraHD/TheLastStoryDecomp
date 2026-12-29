#ifndef GAME_MODELCALLBACKS_UNK_H
#define GAME_MODELCALLBACKS_UNK_H

#include "atn/ModelPose_unk.h"
#include <boost/function.hpp>

namespace atn {
class Model;
}

// inferred: node callback of a model; the allocator is written out, as in the names of the weak functions of
// boost::function3 (atn::ModelNodeCallback_unk leaves the default one)
typedef boost::function<void(atn::Matrix3x4*, const atn::NodeChunk&, const atn::ModelNodeCallbackContext&),
                        std::allocator<boost::function_base> >
    NodeCallback_unk;

// Weak setters of the callbacks of a model that some units call out of line; the units that hold a copy define them.
extern "C" void fn_800F29D0(atn::Model* model, NodeCallback_unk callback); // inferred: node callback
// inferred: callback run on the motion buffer
extern "C" void fn_8031F2A4(atn::Model* model, boost::function<void(atn::MotionBuffer*, int)> callback);

#endif
