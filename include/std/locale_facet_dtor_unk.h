#ifndef STD_LOCALE_FACET_DTOR_UNK_H
#define STD_LOCALE_FACET_DTOR_UNK_H

// inferred: destructor of locale::facet, in a file of its own: in atn/EffectManager.cpp its weak copy (0x8023B9D0) is in front
// of the one of basic_ostream::operator<<(int), which uses it (it is emitted where it is defined)
#include "std/locale_facets_unk.h"

namespace std {
inline locale::facet::~facet() {}
} // namespace std

#endif
