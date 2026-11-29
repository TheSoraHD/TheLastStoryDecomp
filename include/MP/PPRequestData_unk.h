#ifndef MP_PPREQUESTDATA_UNK_H
#define MP_PPREQUESTDATA_UNK_H

// inferred: the 8 bytes of the reply to a request (message 0x1F, fn_804F5B08): two words (the item and its
// argument for gmk/DropItem and chr/ControlCannonLift, a result for MP/D2AMpMenuLobby) or the OSGetTime of the
// sender (4-byte aligned in PPRequest_unk); names invented
struct PPRequestData_unk {
    int m00;
    int m04;
};

#endif
