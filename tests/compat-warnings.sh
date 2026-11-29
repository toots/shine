#!/bin/sh
# Every 3.x name that tests/compat.c uses draws a deprecation warning naming it.
#
# Skipped (77) with compilers other than GCC and clang, where layer3.h does not warn.

set -u
CC=${CC:-cc}
srcdir=${srcdir:-.}

if ! $CC -dM -E - </dev/null 2>/dev/null | grep -q '__GNUC__'; then
  echo "SKIP $CC is neither GCC nor clang"
  exit 77
fi

log=$(mktemp)
trap 'rm -f "$log"' EXIT
if ! $CC -Wall -fsyntax-only -I"$srcdir/src/lib" "$srcdir/tests/compat.c" \
     2>"$log"; then
  cat "$log"
  echo "FAIL tests/compat.c does not compile"
  exit 1
fi

failed=0
checked=0
for name in STEREO JOINT_STEREO DUAL_CHANNEL MONO NONE MU50_15 CITT \
            MPEG_I MPEG_II MPEG_25 PCM_MONO PCM_STEREO LAYER_III bitr emph; do
  checked=$((checked + 1))
  if ! grep -E "(^|[^A-Za-z0-9_])$name('|’)? is deprecated" "$log" >/dev/null; then
    echo "FAIL no deprecation warning for $name"
    failed=1
  fi
done

[ $failed -eq 0 ] || { cat "$log"; exit 1; }
echo "PASS $checked names warned about"
