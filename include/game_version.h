#ifndef GAME_VERSION_H
#define GAME_VERSION_H

// Everything that changes between the PAL (SLSP01) and the USA (SLSEXJ) main.dol, all of it in the online:
// the game code for DWC, the region of the rankings and the group of the matchmaking.
// configure.py defines VERSION_<id>; without it, the PAL values.
#ifdef VERSION_SLSEXJ
#define GAME_CODE_UNK 0x534C5345 // "SLSE"
#define RANKING_REGION_UNK 2
#define MATCH_GROUP_UNK 2
#else
#define GAME_CODE_UNK 0x534C5350 // "SLSP"
#define RANKING_REGION_UNK 4
#define MATCH_GROUP_UNK 1
#endif

#endif
