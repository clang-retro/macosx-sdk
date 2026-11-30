#!/bin/sh
# Compile a small kernel extension (tests/kext) against the Kernel.framework headers of
# the 10.4 sysroot, for PowerPC and Intel, and link its objects into one
# relocatable object (as the kext build of Mac OS X 10.4 does with ld -r).
# The script does not load the extension.
#
#   kext-check.sh
#
#   SYSROOTS  the folder with the sysroots (default: ./sysroots)
#   CLANG     clang from clang-retro/llvm (default: clang on PATH)
#   LD        ld64 for PowerPC Mac OS X (default: powerpc-apple-darwin8-ld
#             on PATH)
#   OUT       the folder for the objects (default: ./build/kext-check)
set -e
here=$(cd "$(dirname "$0")" && pwd)
SYSROOTS=${SYSROOTS:-$PWD/sysroots}
CLANG=${CLANG:-clang}
LD=${LD:-$(command -v powerpc-apple-darwin8-ld)}
OUT=${OUT:-$PWD/build/kext-check}
release=10.4
kf=$SYSROOTS/macosx$release/System/Library/Frameworks/Kernel.framework/Headers
mkdir -p "$OUT"
fails=0
# The flags of a kernel extension. The C++ headers of xnu and the IOKit
# families were written for GCC 4.0: with -Wall, clang warns about
# overloaded virtual functions, struct and class tags, access
# declarations and the apple_kext_compatibility attribute. These
# warnings do not come from the program, thus they are off.
common="-DKERNEL -nostdinc -fno-builtin -fno-common -I$kf -Wall -Werror"
cxxwarn="-Wno-overloaded-virtual -Wno-mismatched-tags -Wno-deprecated -Wno-unknown-attributes"

# run NAME COMMAND...: run one compile or link step and count a failure.
run() {
  name=$1
  shift
  if "$@"; then
    echo "ok   $name"
  else
    echo "FAIL $name"
    fails=$((fails + 1))
  fi
}

for arch in ppc i386; do
  target=$arch-apple-macosx$release
  [ "$arch" = ppc ] && target=powerpc-apple-macosx$release
  # Clang accepts -mkernel and -fapple-kext for C++ only on PowerPC (on
  # Intel it tells that it does not support them).
  case $arch in
  ppc) cxxkext="-mkernel -fapple-kext" ;;
  *) cxxkext= ;;
  esac
  run "kext-c $arch" "$CLANG" --target="$target" -std=gnu99 -mkernel $common \
    -c "$here/kext/start.c" -o "$OUT/start-$arch.o"
  for src in driver families; do
    run "kext-c++ $src $arch" "$CLANG" -x c++ --target="$target" -std=gnu++98 $cxxkext \
      -fno-rtti -fno-exceptions $common $cxxwarn -c "$here/kext/$src.cpp" -o "$OUT/$src-$arch.o"
  done
  run "kext-link $arch" "$CLANG" --target="$target" -fuse-ld="$LD" -nostdlib -r \
    "$OUT/start-$arch.o" "$OUT/driver-$arch.o" "$OUT/families-$arch.o" -o "$OUT/TestKext-$arch"
done
[ "$fails" = 0 ] || { echo "$fails failed"; exit 1; }
