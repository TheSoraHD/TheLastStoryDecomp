#ifndef STD_LOCALE_FACET_UNK_H
#define STD_LOCALE_FACET_UNK_H

// inferred: std::locale::facet, apart from std/locale_facets_unk.h: game/GameEventScript defines it before std::ios_base (order
// of the names of the classes, 0x8074F738-0x8074F748). File name invented.
#include "std/locale.h"

namespace std {

// inferred: reference-counted base of the facets (the deleting destructors of the facets only test the
// count argument)
class locale::facet {
protected:
    explicit facet(size_t refs = 0) : refs_(refs) {}
    virtual inline ~facet(); // inferred: defined in std/locale_facet_dtor_unk.h

    size_t refs_;
};

} // namespace std

#endif
