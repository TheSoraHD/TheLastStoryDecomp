#!/bin/bash
# rev.sh X: lo que hay que revisar antes de integrar
cd /home/claude/work-$1; B=$(git merge-base causas6-20261224 HEAD 2>/dev/null || true); B=$(git log --format=%H --grep="causas6: integrada la cola" -1)
git status --short | head -3; git log --oneline $B..HEAD | cat; sed -n '/[Ff]ormas raras/,/[Ff]ormas nuevas/p' docs/causas6-20261224-q$1.md | cut -c1-1200
git diff $B HEAD -- src include | grep '^+' | grep -n "template <>\|template <.*struct\|goto \|volatile\|((void)0)\|asm\|#pragma\|#if\|nobody\|not used\|dead" | cut -c1-220; git diff --stat $B HEAD | grep -v docs/
