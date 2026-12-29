#ifndef ATN_D2A_REFERENCE_H
#define ATN_D2A_REFERENCE_H

#include "atn/D2A_Common.h"
#include "atn/D2A_Data.h"

namespace atn {

class D2A_Reference : public D2A_Common {
public:
    D2A_Reference(D2A_Data* owner, int id);
    virtual ~D2A_Reference();
    virtual void vf18();

    void AllocChildren_unk(unsigned int count); // inferred: no address (see the .cpp)

    D2A_Buffer_unk<unsigned int> m12C; // inferred: ids of the elements (same layout as D2A_GroupData_unk of the loader)
};

} // namespace atn

#endif
