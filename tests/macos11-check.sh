#!/bin/sh
# Compile and link the programs of tests/macos11 for x86_64 and arm64,
# against the macOS 11 sysroot of tools/make-macos11.py. The script does
# not run the programs.
#
#   SYSROOT  the macOS 11 sysroot (default: ./sysroots/macos11)
#   CLANG    clang 18 or later (default: clang-18 on PATH); it must find
#            ld64.lld next to it or on PATH
#   OUT      the folder for the programs (default: ./build/macos11-check)
set -e
here=$(cd "$(dirname "$0")" && pwd)
SYSROOT=${SYSROOT:-$PWD/sysroots/macos11}
CLANG=${CLANG:-clang-18}
OUT=${OUT:-$PWD/build/macos11-check}
mkdir -p "$OUT"
fails=0

# build ARCH NAME SOURCE FLAGS...: compile and link one program.
build() {
  arch=$1 name=$2 src=$3
  shift 3
  if "$CLANG" --target="$arch-apple-macos11" -isysroot "$SYSROOT" -fuse-ld=lld \
      -Wall -Werror "$src" "$@" -o "$OUT/$name-$arch"; then
    echo "ok   $name $arch"
  else
    echo "FAIL $name $arch"
    fails=$((fails + 1))
  fi
}

for arch in x86_64 arm64; do
  build $arch hello-c "$here/macos11/hello.c"
  build $arch hello-cxx "$here/macos11/hello.cpp" --driver-mode=g++ -std=c++17
  build $arch dispatch "$here/macos11/dispatch.c" -framework AudioToolbox
  build $arch cocoa "$here/macos11/cocoa.m" -framework Cocoa -framework OpenGL -lobjc
  build $arch literals "$here/macos11/literals.m" -fobjc-arc -framework Foundation
done
[ "$fails" = 0 ] || { echo "$fails programs did not link"; exit 1; }
