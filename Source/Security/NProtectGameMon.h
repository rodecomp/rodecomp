#ifndef RAGNAROK_SOURCE_SECURITY_NPROTECTGAMEMON_H
#define RAGNAROK_SOURCE_SECURITY_NPROTECTGAMEMON_H

enum NPGAMEMON_MESSAGE : int {
  NPGAMEMON_COMM_ERROR = 1001,
  NPGAMEMON_COMM_CLOSE = 1002,
  NPGAMEMON_SPEEDHACK = 1011,
  NPGAMEMON_GAMEHACK_KILLED = 1012,
  NPGAMEMON_GAMEHACK_DETECT = 1013,
  NPGAMEMON_INIT_ERROR = 1014,
  NPGAMEMON_GAMEHACK_DOUBT = 1015,
  NPGAMEMON_CHECK_CSAUTH2 = 1017,
  NPGAMEMON_GAMEHACK_REPORT = 1018,
  NPGAMEMON_CHECK_CSAUTH3 = 1019,
  NPGAMEMON_SUCCESS = 1877,
};

int CheckNPGameMon();
void CloseNPGameMon();
void PreInitNPGameMonA(const char* name);
int InitNPGameMon();
void SetCallbackToGameMon(int(__stdcall* callback)(int, const int*));
int Send_CSAuth3ToGameMon(const unsigned char* packet, unsigned long size, unsigned long serverNumber);
int SendUserIDToGameMon(const char* userId);
void SetHwndToGameMon(unsigned long window);
const char* GetGameMonInfo();

#endif
