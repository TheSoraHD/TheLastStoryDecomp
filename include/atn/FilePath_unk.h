#ifndef ATN_FILEPATH_UNK_H
#define ATN_FILEPATH_UNK_H

#include "std/string.h"

// inferred: path helpers of atn/FileList.cpp, apart from atn/FileList.h (its vector of entries changes the order
// of the weak functions of the units that only build a path)
extern "C" std::string fn_8006AFF8(const std::string& a, const std::string& b); // inferred: a + b
extern "C" int fn_8006AA20(const char* path);                                     // inferred: the file exists
extern "C" std::string& fn_8006AD24(std::string& path, const std::string& ext);  // inferred: changes the extension
extern "C" std::string fn_8006B174(const std::string& path);                     // inferred: file name of a path
extern "C" std::string fn_8006B2D8(const std::string& path);                     // inferred: name without extension

#endif
