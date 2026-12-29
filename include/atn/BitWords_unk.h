#ifndef ATN_BITWORDS_UNK_H
#define ATN_BITWORDS_UNK_H

// inferred: bit set of words from 0x08 (atn/PacketPack.cpp fn_804D0140 tests bit `bit` of word
// `word`); the owner of these functions is unknown, they are in atn/Csv_unk.cpp
struct BitWords_unk {
    unsigned char m00[0x08];
    unsigned int mWords[1]; // 0x08
};

extern "C" BitWords_unk* lbl_8087EEA8;
extern "C" int fn_8005C220(const BitWords_unk* bits, int word, int bit);

#endif
