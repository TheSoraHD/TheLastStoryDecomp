#ifndef MP_SESSIONREF_UNK_H
#define MP_SESSIONREF_UNK_H

// inferred: accessor of the session (file name invented)
#include "MP/Manager2.h"

// codegen: lbl_8087F610 through a reference (the original reloads the global after the time check)
static inline MP::Manager2*& SessionRef_unk() { return *(MP::Manager2**)&lbl_8087F610; }

#endif
