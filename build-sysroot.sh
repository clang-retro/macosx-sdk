#!/bin/sh
# Build the Mac OS X sysroots: the stub libraries, the start files and
# the headers of each release.
#
#   build-sysroot.sh [RELEASE...]
#
# RELEASE is 10.0 to 10.5 (default: all). The sysroot of a release goes
# to OUT/macosx<RELEASE> (OUT default: ./sysroots). Give it to clang with
# -isysroot.
#
#   CLANG  clang from clang-retro/llvm (default: clang on PATH)
#   LD, LIPO  ld64 and lipo for PowerPC Mac OS X (default:
#          powerpc-apple-darwin8-ld and -lipo on PATH, from dos-sdk's
#          scripts/build-cctools-ppc.sh)
set -e
here=$(cd "$(dirname "$0")" && pwd)
OUT=${OUT:-$PWD/sysroots}
[ $# -gt 0 ] || set -- 10.0 10.1 10.2 10.3 10.4 10.5
for release in "$@"; do
  root=$OUT/macosx$release
  rm -rf "$root"
  mkdir -p "$root"
  python3 "$here/tools/make-stubs.py" "$release" "$here/exports/$release" "$root"
  sh "$here/crt/build.sh" "$release" "$root"
  if [ -d "$here/include" ]; then
    mkdir -p "$root/usr"
    cp -R "$here/include" "$root/usr/include"
  fi
  echo "built $root"
done
