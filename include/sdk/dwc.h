#ifndef SDK_DWC_H
#define SDK_DWC_H

// Functions of the DWC library (Nintendo Wi-Fi Connection) used by the game
struct DWCFriendData_unk;
struct MpFriendList_unk;

extern "C" {
int DWC_Init(int flag, const char* gameName, unsigned long gameCode, void* alloc, void* free);
void DWC_SetReportLevel(unsigned long level);
void DWC_Shutdown();
int DWC_GetLastErrorEx(int* code, unsigned int* type);
void DWC_ClearError();
int DWC_GetIngamesnCheckResult();
int DWC_SetBuddyFriendCallback(void (*cb)(int index, void* param), void* param);
int DWC_CheckDirtyFlag(void* data);
void DWC_ClearDirtyFlag(void* data);
int DWC_SetUserSendCallback(void (*cb)(int size, unsigned char aid, void* param), void* param);
int DWC_SetUserRecvCallback(void (*cb)(unsigned char aid, void* data, int size, void* param),
                            void* param);
int DWC_SetUserRecvTimeoutCallback(void (*cb)(unsigned char aid, void* param), void* param);
int DWC_SetUserPingCallback(void (*cb)(int latency, unsigned char aid, void* param), void* param);
int DWC_SetRecvBuffer(unsigned char aid, void* buf, unsigned long size);
int DWC_SetRecvTimeoutTime(unsigned char aid, unsigned long time);
int DWC_SendUnreliable(unsigned char aid, const void* data, unsigned long size);
int DWC_SendReliable(unsigned char aid, const void* data, unsigned long size);
int DWC_IsSendableReliable(unsigned char aid);
int DWC_Ping(unsigned char aid);
int DWC_CheckProfanityAsync(const wchar_t** words, int num, const char* reserved, int timeout,
                            void* result, int* badwordsNum);
int DWC_CheckProfanityProcess();
int DWC_RnkInitialize(const char* secretKey, void* userData);
int DWC_RnkPutScoreAsync(unsigned long category, int region, long score, void* data,
                         unsigned long size);
int DWC_RnkGetScoreAsync(int mode, unsigned long category, int region, void* param);
int DWC_RnkProcess();
int DWC_RnkGetState();
int DWC_RnkResGetRow(void* out, unsigned long index);
int DWC_RnkResGetRowCount(unsigned long* count);
void DWC_CloseAllConnectionsHard();
void DWC_AddMatchKeyInt(int arg, const char* key, int* value);
void DWC_AddMatchKeyString(int arg, const char* key, const char* value);
int DWC_RequestSuspendMatchAsync(int open, void (*cb)(int result, int open, void* param), void* param);
int DWCi_IsMatchingSuspended();
unsigned long long DWC_CreateFriendKey(void* userData);
int DWC_GetFriendDataType(void* friendData);
int DWC_IsValidFriendData(void* friendData);
int DWC_GetGsProfileId(void* userData, void* friendData);
unsigned char DWC_GetFriendStatus(void* friendData, void* status); // inferred: online state
void DWC_CreateUserData(void* userData);
void DWC_ReportUserData(void* userData);
void DWC_ReportFriendData(void* userData, void* friendData);
int DWC_CanChangeFriendList();
void DWC_DeleteBuddyFriendData(void* friendData);
int DWC_CheckFriendKey(void* userData, unsigned long long key);
void DWC_CreateFriendKeyToken(DWCFriendData_unk* token, unsigned long long key);
int DWC_IsEqualFriendData(const void* a, const void* b);
int DWC_GetNumConnectionHost();
int DWC_GetOwnStatusString(char* status);
int DWC_SetOwnStatusString(const char* status);
int DWC_GetMatchIntValue(int index, const char* key, int idefault);

// inferred: DWC functions without a name in symbols.txt (fn_806A8xxx: local play)
void fn_806A8200(int arg);
void fn_806A8270(void (*cb)(int aid, void* data, int size));
void fn_806A8280(void (*cb)(int size, int aid));
void fn_806A8290();
void fn_806A8D90(int count, void (*cb)(int error));
void fn_806A8DB0();
int fn_806A8E80(unsigned char aid, const void* data, unsigned long size, int reliable);
void fn_806AF6A0(MpFriendList_unk* list, int gameCode, const char* gameName, int arg3, int arg4,
                 void* friends, int count);
void fn_806AF910();
void fn_806AFAA0();
int fn_806AFDB0(const wchar_t* name, int arg, void (*cb)(int error, int arg, void* param),
                void* param);
int fn_806B0180(const wchar_t* name, void (*cb0)(int error, int changed, void* param), void* param0,
                void (*cb1)(int index, int status, void* param), void* param1,
                void (*cb2)(int index, int index2, void* param), void* param2);
int fn_806B0260(int count, int arg1, const char* filter, void* cb0, void* p0, void* cb1, void* p1,
                void* cb2, void* p2, void* cb3, void* p3, void* p4);
int fn_806B0410(int count, int arg1, void* cb0, void* p0, void* cb1, void* p1, void* cb2, void* p2,
                void* p3);
int fn_806B05B0(int count, int index, void* cb0, void* p0, void* cb1, void* p1, void* cb2,
                const void* data, void* p3); // inferred: data: the room settings (MpRoomInfo_unk)
void fn_806B0950(void (*cb)(), void* param);
void fn_806B0CF0(unsigned char value);
int fn_806B0EB0(unsigned char** aids);
int fn_806B1170(unsigned char aid);
unsigned long fn_806B3C20();
void fn_806CE060(unsigned long value);
int fn_806CF0E0(void* friendData);
unsigned long long fn_806D0030(void* friendData); // inferred: friend key of the data
int fn_806CF160(void* friendData);
void fn_806AC0A0(const char* keyValues, int arg); // inferred: DWC buddy status data
int fn_806A8E70();
const char* fn_806B3B80(int index, const char* key, const char* sdefault); // DWC_GetMatchStringValue
}

#endif
