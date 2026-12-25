// atn/DebugMessages_unk.cpp: lista de mensajes de depuracion en pantalla ("LoadError: ..."). Nombre de fichero
// inventado. Era el final de atn/FileUtil_unk.cpp: sEndian (0x808809E8, 2 bytes) y las constantes de aqui (0x808809F0)
// estan en dos .sdata2 alineadas a 8.
#include "atn/Memory.h"
#include "std/string_substr.h"
#include "atn/DrawHelper.h"
extern "C" unsigned long strlen(const char* s);
extern "C" char* strncpy(char* dst, const char* src, unsigned long n);

#include "atn/DebugMessages_unk.h"

extern "C" {
DebugMessages_unk* lbl_8087EEB8;
}

extern "C" void fn_800696C8() {
    if (lbl_8087EEB8 == 0) {
        lbl_8087EEB8 = new ((MemoryTag)1, "", "", 0) DebugMessages_unk;
    }
}

DebugMessage_unk::DebugMessage_unk() {}

DebugMessage_unk::~DebugMessage_unk() {}

void DebugMessages_unk::fn_800697D8(const char* text) {
    Add_unk(text, 0xFFFF0000);
}

void DebugMessages_unk::fn_800698DC(const char* path) {
    std::string msg("LoadError: ");
    std::string str(path);
    std::string::size_type pos = str.find("dvdroot");
    if (pos != std::string::npos) {
        str = str.substr(pos + 7);
    }
    msg.append(str);
    Add_unk(msg.c_str(), 0xFFFF0000);
}

// inferred: the original emits this weak copy right after fn_800698DC (0x80069BF4); its
// "basic_string: out_of_range" follows the strings of that function in the pool
template std::string std::string::substr(std::string::size_type pos, std::string::size_type n) const;

void DebugMessages_unk::fn_80069D48(const char* text) {
    Add_unk(text, 0xFF00FFFF);
}

// inferred: text of a message (name invented)
static inline const char* TextOf_unk(const DebugMessage_unk& m) {
    return m.mText.mStr;
}

// inferred: removes a message, moving the next ones down (name invented)
inline void EraseMessage_unk(DebugMessages_unk* m, DebugMessage_unk* msg) {
    for (unsigned int i = msg - m->mMessages; i < m->mCount - 1; i++) {
        m->mMessages[i].mText = TextOf_unk(m->mMessages[i + 1]);
        m->mMessages[i].mTimer = m->mMessages[i + 1].mTimer;
        m->mMessages[i].mColor = m->mMessages[i + 1].mColor;
    }
    m->mCount = m->mCount - 1;
}

void DebugMessages_unk::fn_80069E50(int draw) {
    if (draw != 0) {
        for (unsigned int i = 0; i < mCount; i++) {
            const char* text = TextOf_unk(mMessages[i]);
            unsigned int color = mMessages[i].mColor;
            lbl_8087EEB0->fn_800616C0(10.0f, 12.0f * i + 20.0f, -1000.0f, 12.0f, 12.0f, text, color, 0.0f, 1, 1, 0);
        }
    }
    DebugMessage_unk* msg = mMessages;
    while (msg != &mMessages[mCount]) {
        if (--msg->mTimer <= 0) {
            EraseMessage_unk(this, msg);
        } else {
            msg++;
        }
    }
}

// inferred: the original emits this weak copy right after fn_80069E50 (0x8006A004)
template std::string::size_type std::string::find(const char* s, std::string::size_type pos, std::string::size_type n) const;

// inferred: explicit instantiation: the string of reserve() goes before the ones of do_replace() in the pool
template void std::basic_string<char>::reserve(std::basic_string<char>::size_type);
