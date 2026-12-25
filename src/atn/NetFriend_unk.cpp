// inferred: network statistics timer (counters per second) and the friend list of the Wi-Fi
// Connection (DWC friend data, names and friend keys). Names invented. Not reconstructed:
// nothing (all the functions are written). The two wide formats end with an explicit NUL
// (L"Friend%02d\0", L"%s\0"): the original pool has the extra empty strings at 0x16 and 0x20.

#include "std/string.h"
#include "atn/Font_unk.h"
#include "std/string_members.h"
#include "atn/net/Manager.h"

extern "C" void* memset(void* dst, int c, unsigned long n);
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" long long OSGetTime();
extern "C" int fn_800DD3FC(wchar_t* s, const wchar_t* format, ...); // inferred: wide sprintf
extern "C" unsigned int fn_800DC500(const void* data, unsigned long len); // inferred: hash
extern "C" int DWC_CheckDirtyFlag(void* data);
extern "C" unsigned long long DWC_CreateFriendKey(void* userData);
extern "C" int DWC_GetFriendDataType(void* friendData);
extern "C" int DWC_IsValidFriendData(void* friendData);
extern "C" int DWC_GetGsProfileId(void* userData, void* friendData);
extern "C" int fn_806CF0E0(void* friendData);
extern "C" unsigned long long fn_806D0030(void* friendData); // inferred: friend key of the data
extern "C" unsigned char DWC_GetFriendStatus(void* friendData, void* status); // inferred: online state
extern "C" int fn_806CF160(void* friendData);

#define OS_TIMER_CLOCK_UNK (*(unsigned int*)0x800000F8 / 4)

NetStats_unk::NetStats_unk() : mPeriod(OS_TIMER_CLOCK_UNK), mLastTime(0) {}

void NetStats_unk::fn_8050E6CC(int ms) {
    mPeriod = ms * (OS_TIMER_CLOCK_UNK / 1000);
}

void NetStats_unk::fn_8050E6F4() {
    long long now = OSGetTime();
    if (now - mLastTime > (int)mPeriod) {
        m10.Update();
        m30.Update();
        m20.Update();
        m40.Update();
        mLastTime = now;
    }
}

// inferred: value per period, per tick, per millisecond or per second
float NetStats_unk::fn_8050E7DC(float value, int unit) {
    float result = 0.0f;
    switch (unit) {
    case 0:
        result = value;
        break;
    case 1:
        result = value / (int)mPeriod;
        break;
    case 2:
        result = value / ((long long)(int)mPeriod / (OS_TIMER_CLOCK_UNK / 1000));
        break;
    case 3:
        result = value / ((long long)(int)mPeriod / OS_TIMER_CLOCK_UNK);
        break;
    }
    return result;
}

MpFriendList_unk::MpFriendList_unk() {
    m1E0 = 1;
    m1E4 = 0;
    m1E8 = 0;
    m1EC = 0;
    mFriendKey = 0;
    mA04 = 0;
    mName[0] = 0;
    memset(&mSave, 0, sizeof(mSave));
    memset(mFriendNames, 0, sizeof(mFriendNames));
    memset(mFriendKeys, 0, sizeof(mFriendKeys));
    for (int i = 0; i < 32; i++) {
        fn_800DD3FC(mFriendNames[i], L"Friend%02d\0", i + 1);
    }
}

extern "C" void DWC_CreateUserData(void* userData);
extern "C" void DWC_ReportUserData(void* userData);
extern "C" void DWC_ReportFriendData(void* userData, void* friendData);
extern "C" wchar_t* wcsncpy(wchar_t* dst, const wchar_t* src, unsigned long n);
namespace atn {
class Font_unk;
}
extern "C" atn::Font_unk* lbl_8087EEC8; // inferred: font
// inferred: wide to multibyte text with the font

// inferred: debug report of every friend (two inline levels: they give the registers of the original loop)
static inline void ReportFriends_unk(MpFriendList_unk* list) {
    unsigned char status[0x110];
    char buf[0x200];
    for (int i = 0; i < 32; i++) {
        DWCFriendData_unk* data = &list->mFriends[i];
        if (DWC_IsValidFriendData(data)) {
            status[0] = 0;
            std::basic_string<wchar_t> text(list->fn_8050F2F0(data, status, 0));
            lbl_8087EEC8->fn_8006F420(buf, text.c_str(), 0x200);
            DWC_ReportFriendData(list, data);
        }
    }
}
static inline void ReportFriends0_unk(MpFriendList_unk* list) {
    ReportFriends_unk(list);
}
// inferred: creates new DWC user data and clears the friend list (debug report of every friend)
int MpFriendList_unk::fn_8050E994() {
    DWC_CreateUserData(this);
    DWC_ReportUserData(this);
    memset(this->mFriends, 0, sizeof(this->mFriends));
    ReportFriends0_unk(this);
    wcsncpy(this->mName, L"", 16);
    memset(&this->mSave, 0, sizeof(this->mSave));
    return 1;
}

int MpFriendList_unk::fn_8050EAE4() {
    return DWC_CheckDirtyFlag(this);
}

// inferred: marks the list as saved (hash of everything before mHash)
int MpFriendList_unk::fn_8050EAE8() {
    this->m1E0 = 1;
    this->mHash = fn_800DC500(this, (char*)&this->mHash - (char*)this);
    return 1;
}

// inferred: nonzero when the list changed since fn_8050EAE8
int MpFriendList_unk::fn_8050EB2C() {
    if (this->m1E0 >= 1) {
        return fn_800DC500(this, (char*)&this->mHash - (char*)this) != this->mHash;
    }
    return 0;
}

int MpFriendList_unk::fn_8050EB88() {
    this->mFriendKey = DWC_CreateFriendKey(this);
    return this->mFriendKey != 0;
}

extern "C" int DWC_CanChangeFriendList();
extern "C" void DWC_DeleteBuddyFriendData(void* friendData);
extern "C" void DWC_ClearDirtyFlag(void* data);
// inferred: writes `size` bytes at `offset` of a save file (atn/NandManager.cpp)
extern "C" int fn_800A5218(const char* path, int offset, const void* data, int size);
extern "C" int DWC_CheckFriendKey(void* userData, unsigned long long key);
extern "C" void DWC_CreateFriendKeyToken(DWCFriendData_unk* token, unsigned long long key);
extern "C" int DWC_IsEqualFriendData(const void* a, const void* b);
extern "C" std::basic_string<wchar_t> fn_8050F470(unsigned long long key);

static unsigned int lbl_8087F880;

// inferred: first valid friend slot from the iterator lbl_8087F880 (-1: none); names invented
static inline int __NextFriend_unk(MpFriendList_unk* list) {
    for (unsigned int i = lbl_8087F880; i < 32; i++) {
        lbl_8087F880++;
        if (DWC_IsValidFriendData(&list->mFriends[i])) {
            return i;
        }
    }
    return -1;
}

static inline int __FirstFriend_unk(MpFriendList_unk* list) {
    lbl_8087F880 = 0;
    return __NextFriend_unk(list);
}

// inferred: first free friend slot (-1: none)
static inline int __FreeSlot_unk(DWCFriendData_unk* friends) {
    for (int i = 0; i < 32; i++) {
        if (!DWC_IsValidFriendData(&friends[i])) {
            return i;
        }
    }
    return -1;
}

// inferred: the friend is already in the list
static inline bool __HasFriend_unk(DWCFriendData_unk* friends, const DWCFriendData_unk* data) {
    for (int i = 0; i < 32; i++) {
        if (DWC_IsEqualFriendData(&friends[i], data)) {
            return true;
        }
    }
    return false;
}

// inferred: name of a friend slot (name invented)
static inline void SetFriendName_unk(MpFriendList_unk* list, int slot, const wchar_t* name) {
    fn_800DD3FC(list->mFriendNames[slot], L"%s\0", name);
}

// inferred: adds a friend by friend key; mA04 gets the result (0 added, 1 own key, 2 already in the
// list, 3 invalid key, 4 list full, 5 cannot change the list)
int MpFriendList_unk::fn_8050EBC8(unsigned long long key, int save) {
    DWCFriendData_unk token;
    char text[0x200];
    {
        std::basic_string<wchar_t> str = fn_8050F470(key);
        lbl_8087EEC8->fn_8006F420(text, str.c_str(), 0x200);
    }
    if (key == this->mFriendKey && key != 0) {
        this->mA04 = 1;
        return 0;
    }
    if (key == 0 || !DWC_CheckFriendKey(this, key)) {
        this->mA04 = 3;
        return 0;
    }
    DWCFriendData_unk* friends = this->mFriends;
    for (int id = __FirstFriend_unk(this); id != -1; id = __NextFriend_unk(this)) {
        unsigned long long other = fn_806D0030(&this->mFriends[id]);
        if (other == 0) {
            memcpy(&other, this->mFriendKeys[id], 8);
        }
        if (key == other) {
            this->mA04 = 2;
            return 0;
        }
    }
    int slot = __FreeSlot_unk(friends);
    if (slot == -1) {
        this->mA04 = 4;
        return 0;
    }
    if (!DWC_CanChangeFriendList()) {
        this->mA04 = 5;
        return 0;
    }
    DWC_CreateFriendKeyToken(&token, key);
    if (__HasFriend_unk(friends, &token)) {
        return 0;
    }
    this->mFriends[slot] = token;
    SetFriendName_unk(this, slot, L"");
    memcpy(this->mFriendKeys[slot], &key, 8);
    if (save) {
        if (DWC_CheckDirtyFlag(this)) {
            DWC_ClearDirtyFlag(this);
            fn_800A5218("online/playerinfo7", 0, this, sizeof(this->mUserData));
        }
        fn_800A5218("online/playerinfo7", sizeof(this->mUserData), this->mFriends, 0x9B0);
    }
    this->mA04 = 0;
    return 1;
}

// inferred: removes friend `id`; with `save`, writes the user data (if changed) and the friend list
int MpFriendList_unk::fn_8050EF14(int id, int save) {
    if (!DWC_CanChangeFriendList()) {
        return 0;
    }
    DWC_DeleteBuddyFriendData(&this->mFriends[id]);
    if (save) {
        if (DWC_CheckDirtyFlag(this)) {
            DWC_ClearDirtyFlag(this);
            fn_800A5218("online/playerinfo7", 0, this, sizeof(this->mUserData));
        }
        fn_800A5218("online/playerinfo7", sizeof(this->mUserData), this->mFriends, 0x9B0);
    }
    return 1;
}

extern "C" int wcscmp(const wchar_t* a, const wchar_t* b);
extern "C" wchar_t* wcscpy(wchar_t* dst, const wchar_t* src);
extern "C" void fn_806AC0A0(const char* keyValues, int arg); // inferred: DWC buddy status data

// inferred: calls fn_8050F198, defined below and inlined by -ipa file (stack slots and registers)
// inferred: sets the own name (reported to the friends as "\name\<name>"); with `save`, writes the list
void MpFriendList_unk::fn_8050EFCC(const wchar_t* name, int save) {
    if (wcscmp(this->mName, name) == 0) {
        return;
    }
    wcscpy(this->mName, name);
    if (save) {
        if (DWC_CheckDirtyFlag(this)) {
            DWC_ClearDirtyFlag(this);
            fn_800A5218("online/playerinfo7", 0, this, sizeof(this->mUserData));
        }
        fn_800A5218("online/playerinfo7", sizeof(this->mUserData), this->mFriends, 0x9B0);
    }
    fn_8050F198();
}

// inferred: reports the own name again
void MpFriendList_unk::fn_8050F198() {
    std::basic_string<wchar_t> status(L"\\name\\");
    status += this->mName;
    char buf[0x100];
    lbl_8087EEC8->fn_8006F420(buf, status.c_str(), status.size() * 2);
    fn_806AC0A0(buf, 0);
}

// inferred: state of a friend as text (and the raw state in `state`)
const wchar_t* MpFriendList_unk::fn_8050F2F0(DWCFriendData_unk* data, unsigned char* status, int* state) {
    if (status != 0) {
        *status = 0;
    }
    if (data == 0) {
        return 0;
    }
    unsigned char s = DWC_GetFriendStatus(data, status);
    if (state != 0) {
        *state = s;
    }
    switch (s) {
    case 0:
        return L"OFFLINE";
    case 1:
        return L"ONLINE";
    case 2:
        return L"PLAYING";
    case 3:
        return L"MATCH ANYBODY";
    case 4:
        return L"MATCH FRIEND";
    case 6:
        return L"MATCH SERVER";
    case 5:
        return L"MATCH CLIENT";
    }
    return 0;
}

// inferred: first free friend slot (-1: none)
int MpFriendList_unk::fn_8050F404() {
    for (int i = 0; i < 32; i++) {
        if (!DWC_IsValidFriendData(&this->mFriends[i])) {
            return i;
        }
    }
    return -1;
}

extern "C" std::basic_string<wchar_t> fn_8050F470(unsigned long long key);

// inferred: friend key of the list as text
std::basic_string<wchar_t> MpFriendList_unk::fn_8050F464() {
    return fn_8050F470(this->mFriendKey);
}

// inferred: friend key as text ("0000-0000-0000", dashes when there is none)
extern "C" std::basic_string<wchar_t> fn_8050F470(unsigned long long key) {
    wchar_t buf[0x100];
    if (key != 0) {
        fn_800DD3FC(buf, L"%04d-%04d-%04d", (int)(key / 10000 / 10000 % 10000), (int)(key / 10000 % 10000),
                    (int)(key % 10000));
    } else {
        fn_800DD3FC(buf, L"--------------");
    }
    return std::basic_string<wchar_t>(buf);
}

// inferred: registered friend (friend key exchanged)
static inline bool __IsRegistered_unk(DWCFriendData_unk* data) {
    if (DWC_GetFriendDataType(data) == 3 && fn_806CF0E0(data) != 0) {
        return true;
    }
    return false;
}

// inferred: first friend slot (only registered ones when `registered` is 1)
// inferred: first friend slot: the search of fn_8050F664 (inlined) from slot 0
int MpFriendList_unk::fn_8050F5A8(unsigned int registered) {
    lbl_8087F880 = 0;
    return fn_8050F664(registered);
}

// inferred: next friend slot
int MpFriendList_unk::fn_8050F664(unsigned int registered) {
    for (unsigned int i = lbl_8087F880; i < 32; i++) {
        lbl_8087F880++;
        if (registered != 1 || __IsRegistered_unk(&this->mFriends[i])) {
            if (DWC_IsValidFriendData(&this->mFriends[i])) {
                return i;
            }
        }
    }
    return -1;
}

wchar_t* MpFriendList_unk::fn_8050F724(int id) {
    return this->mFriendNames[id];
}

void MpFriendList_unk::fn_8050F734(int id, const wchar_t* name) {
    fn_800DD3FC(this->mFriendNames[id], L"%s\0", name);
}

int MpFriendList_unk::fn_8050F754(int id) {
    return DWC_GetGsProfileId(this, &this->mFriends[id]);
}

unsigned long long MpFriendList_unk::fn_8050F764(int id) {
    unsigned long long key = fn_806D0030(&this->mFriends[id]);
    if (key == 0) {
        memcpy(&key, this->mFriendKeys[id], 8);
    }
    return key;
}

// inferred: state of a friend (0 offline, 1 online, 2 playing, 3 matching, -1 other)
int MpFriendList_unk::fn_8050F7D8(int id) {
    switch (DWC_GetFriendStatus(&this->mFriends[id], 0)) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
    case 3:
    case 4:
    case 5:
        return 2;
    case 6:
        return 3;
    default:
        return -1;
    }
}

const wchar_t* MpFriendList_unk::fn_8050F858(int id, unsigned char* out, int* arg) {
    return fn_8050F2F0(&this->mFriends[id], out, arg);
}

int MpFriendList_unk::fn_8050F868(int id) {
    return DWC_GetFriendDataType(&this->mFriends[id]) == 3;
}

int MpFriendList_unk::fn_8050F8A0(int id) {
    return fn_806CF160(&this->mFriends[id]);
}

static const char sLwMode[] = "lw_mode";
static const char sLwGroup[] = "lw_group";
static const char sLwLevel[] = "lw_level";
static const char sLwPenalty[] = "lw_penalty";
static const char sLwInvite[] = "lw_invite";
static const char* sLwKeys[] = {sLwMode, sLwGroup, sLwLevel, sLwPenalty, sLwInvite};

// inferred: key name of the matchmaking values
const char* MpFriendList_unk::fn_8050F8B0(int index) {
    return sLwKeys[index];
}

// inferred: adjusts the penalty (+5 up to 128 on a disconnection, else -5, and -10 more every ten
// games)
void MpFriendList_unk::fn_8050F8C4(unsigned int disconnected) {
    if (disconnected == 1) {
        this->m1E8 += 5;
        if (this->m1E8 > 0x80) {
            this->m1E8 = 0x80;
        }
        return;
    }
    this->m1EC++;
    if (this->m1EC % 10 == 0) {
        this->m1E8 -= 10;
    }
    this->m1E8 -= 5;
    if (this->m1E8 < 0) {
        this->m1E8 = 0;
    }
}

// inferred: explicit instantiation: the string of reserve() goes before the ones of do_replace() in the pool
template void std::basic_string<char>::reserve(std::basic_string<char>::size_type);
