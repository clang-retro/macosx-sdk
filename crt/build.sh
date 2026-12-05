#!/bin/sh
# Build the start files of one release into SYSROOT/usr/lib.
#
#   build.sh RELEASE SYSROOT
#
# RELEASE is 10.0 to 10.8. CLANG (default clang) compiles the files and
# LD (default powerpc-apple-darwin8-ld) and LIPO (default
# powerpc-apple-darwin8-lipo) join them. 10.4 and 10.5 get files for
# PowerPC and Intel. 10.6 to 10.8 get files for 32-bit and 64-bit
# Intel: the 32-bit files for every deployment target from 10.4, and
# crt1.10.6.o for both.
set -e
release=${1:?usage: build.sh RELEASE SYSROOT}
sysroot=${2:?usage: build.sh RELEASE SYSROOT}
CLANG=${CLANG:-clang}
LD=${LD:-powerpc-apple-darwin8-ld}
LIPO=${LIPO:-powerpc-apple-darwin8-lipo}
here=$(cd "$(dirname "$0")" && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT

case $release in
10.4|10.5) archs="ppc i386" ;;
10.6|10.7|10.8) archs="i386 x86_64" ;;
*) archs=ppc ;;
esac
defs=
[ "$release" = 10.0 ] && defs=-DOSX_10_0
[ "$release" = 10.5 ] && defs=-DOSX_10_5

# obj ARCH NAME FLAGS...: assemble the glue of ARCH into $tmp/ARCH/NAME.
obj() {
  arch=$1 name=$2; shift 2
  case $arch in ppc) t=powerpc ;; *) t=$arch ;; esac
  mkdir -p "$tmp/$arch"
  "$CLANG" -target $t-apple-macosx$release -c $defs "$@" \
    "$here/$arch.S" -o "$tmp/$arch/$name"
}

for arch in $archs; do
  case $arch in ppc) t=powerpc ;; *) t=$arch ;; esac
  if [ "$release" = 10.6 ] || [ "$release" = 10.7 ] || [ "$release" = 10.8 ]; then
    obj $arch crt1.10.6.o -DCRT1_106
    [ $arch = x86_64 ] && continue
  fi
  # crt1.o: the glue and __start, joined into one object.
  obj $arch glue.o -DCRT1
  "$CLANG" -target $t-apple-macosx$release $defs -Os -fno-stack-protector \
    -fno-builtin -fcommon -mdynamic-no-pic -c "$here/crt1.c" -o "$tmp/$arch/start.o"
  "$LD" -r -keep_private_externs -arch $arch "$tmp/$arch/glue.o" "$tmp/$arch/start.o" -o "$tmp/$arch/crt1.o"
  obj $arch dylib1.o -DDYLIB
  obj $arch bundle1.o -DBUNDLE
  if [ "$release" = 10.5 ] || [ "$release" = 10.6 ] || [ "$release" = 10.7 ] || [ "$release" = 10.8 ]; then
    obj $arch crt1.10.5.o -DCRT1_105
    cp "$tmp/$arch/dylib1.o" "$tmp/$arch/dylib1.10.5.o"
  fi
done

mkdir -p "$sysroot/usr/lib"
for f in crt1.o dylib1.o bundle1.o crt1.10.5.o dylib1.10.5.o crt1.10.6.o; do
  set --
  for arch in $archs; do
    [ -f "$tmp/$arch/$f" ] && set -- "$@" "$tmp/$arch/$f"
  done
  [ $# -gt 0 ] || continue
  if [ $# = 1 ]; then cp "$1" "$sysroot/usr/lib/$f"
  else "$LIPO" -create "$@" -output "$sysroot/usr/lib/$f"; fi
done
