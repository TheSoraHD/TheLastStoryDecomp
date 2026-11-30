#!/bin/bash
B=/home/claude/tls-build; T=/home/claude/tools
cd /home/claude/thelaststorydecomp && python3 configure.py --compilers $B/build/compilers --dtk $T/dtk --objdiff $T/objdiff-cli --sjiswrap $B/build/tools/sjiswrap.exe --wrapper $T/wibo
