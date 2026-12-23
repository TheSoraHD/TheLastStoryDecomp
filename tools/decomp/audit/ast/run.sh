#!/bin/bash
# run.sh [facts|order|intdiv]: runs the dumper over src/**/*.cpp (32-bit PowerPC, needs clang 18 and the port tree in $PORT) into $ASTWORK/<name>/
set -e
cd "$(dirname "$0")/../../../.."; R=$PWD; T=${1:-facts}
export ASTWORK=${ASTWORK:-/home/claude/scratch/ast} ASTROOT=$R/; PORT=${PORT:-/home/claude/thelaststory-porttest}; L=/usr/lib/llvm-18/lib
mkdir -p $ASTWORK/$T
sed 's/^#define TARGET_PC 1/#define powerpc 1/' $PORT/port/tools/views32.h > $ASTWORK/v32.h
printf '%s\n' '-DBOOST_COMPILER_CONFIG="port/boost_clang.hpp"' -DBOOST_NO_PLATFORM_CONFIG '-DBOOST_STDLIB_CONFIG="boost/config/stdlib/msl.hpp"' -DNONMATCHING=1 \
  -I$R/include -I$R/libs/boost/msl_shim -I$R/libs/boost/include -I$PORT/port/include -include $ASTWORK/v32.h -fshort-wchar -fms-extensions \
  -fno-aligned-new -fno-sized-deallocation -w -nostdinc++ -std=gnu++17 -ferror-limit=0 -idirafter$R/libs/PowerPC_EABI_Support/include/stl \
  --target=powerpc-unknown-eabi -I$R/libs/PowerPC_EABI_Support/include > $ASTWORK/args.txt
clang++ -O1 -w $R/tools/decomp/audit/ast/$T.cpp -o $ASTWORK/$T.bin $L/libclang.so.1 -Wl,-rpath,$L
cd src; find . -name '*.cpp' | sed 's|^\./||' | xargs -P ${JOBS:-2} -I{} sh -c "$ASTWORK/$T.bin $ASTWORK/args.txt $R/src/{} > $ASTWORK/$T/\$(echo {} | tr / +).t 2>/dev/null"
