#ifndef ATN_DWCALLOCATOR_UNK_H
#define ATN_DWCALLOCATOR_UNK_H

// inferred: allocation callbacks of the network libraries (atn/DwcAllocator_unk.cpp)
extern "C" void fn_8050D3E8();
extern "C" void fn_8050D484();
extern "C" void* fn_8050D500(int name, unsigned long size, int align); // inferred: DWCAllocEx
extern "C" void fn_8050D5B8(int name, void* p, unsigned long size);    // inferred: DWCFreeEx
extern "C" void* fn_8050D67C(int arg, unsigned long size);             // inferred: 32-byte aligned
extern "C" void fn_8050D728(int arg, void* p, long);

#endif
