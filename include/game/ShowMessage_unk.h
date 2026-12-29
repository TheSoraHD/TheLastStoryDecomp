#ifndef GAME_SHOWMESSAGE_UNK_H
#define GAME_SHOWMESSAGE_UNK_H

#include <string.h>

#include "atn/NumberFormat_unk.h"
#include "atn/TextTable_unk.h"
#include "game/BattleTask.h"
#include "game/CharaTask.h"

// inferred: shows the message `id` of the text table with the name of `chara`: the same steps in 24 places of the
// enemies (name invented)
static inline void ShowCharaMessage_unk(const CharaTask* chara, int id) {
    wchar_t text[256];
    memset(text, 0, sizeof(text));
    fn_800DD3FC(text, lbl_8087F1E4->Get_unk(id), chara->m60->mName);
    lbl_8087F048->fn_80109828(text);
}

#endif
