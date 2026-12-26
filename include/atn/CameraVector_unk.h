#ifndef ATN_CAMERAVECTOR_UNK_H
#define ATN_CAMERAVECTOR_UNK_H

#include "atn/Camera_unk.h"
#include "std/vector.h"

// inferred: a camera is constructed through one inline more than the other elements of a vector: the loop that
// copies the six planes of its frustum has the source in the first register (0x80514118). Names invented.
inline void ConstructCamera_unk(atn::Camera* p, const atn::Camera& camera) {
    new (p) atn::Camera(camera);
}
namespace std {

template <>
inline void vector<atn::Camera>::__construct_at_end_unk(const atn::Camera*& first, const atn::Camera* const& last) {
    atn::Camera* p = this->mData + this->mSize;
    for (; first != last; ++first, ++p) {
        ConstructCamera_unk(p, *first);
        ++this->mSize;
    }
}

} // namespace std

#endif
