#ifndef ATN_IPOSTFX_H
#define ATN_IPOSTFX_H

#include "atn/IRender.h"

namespace atn {

// inferred: base of the post effects (only its RTTI is known, emitted by atn/PostFxBloom.cpp)
class IPostFx : public IRender {};

} // namespace atn

#endif
