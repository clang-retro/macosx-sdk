#!/bin/sh
# Build the start files of one release into SYSROOT/usr/lib.
#
#   build.sh RELEASE SYSROOT
#
# RELEASE is 10.0 to 10.5. CLANG (default clang) compiles the files and
# LD (default powerpc-apple-darwin8-ld) and LIPO (default
# powerpc-apple-darwin8-lipo) join them. Releases from 10.4 get files for
# PowerPC and Intel.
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
  # crt1.o: the glue and __start, joined into one object.
  obj $arch glue.o -DCRT1
  "$CLANG" -target $t-apple-macosx$release $defs -Os -fno-stack-protector \
    -fno-builtin -fcommon -mdynamic-no-pic -c "$here/crt1.c" -o "$tmp/$arch/start.o"
  "$LD" -r -keep_private_externs -arch $arch "$tmp/$arch/glue.o" "$tmp/$arch/start.o" -o "$tmp/$arch/crt1.o"
  obj $arch dylib1.o -DDYLIB
  obj $arch bundle1.o -DBUNDLE
  if [ "$release" = 10.5 ]; then
    obj $arch crt1.10.5.o -DCRT1_105
    cp "$tmp/$arch/dylib1.o" "$tmp/$arch/dylib1.10.5.o"
  fi
done

mkdir -p "$sysroot/usr/lib"
for f in crt1.o dylib1.o bundle1.o crt1.10.5.o dylib1.10.5.o; do
  [ -f "$tmp/ppc/$f" ] || continue
  set --
  for arch in $archs; do set -- "$@" "$tmp/$arch/$f"; done
  if [ $# = 1 ]; then cp "$1" "$sysroot/usr/lib/$f"
  else "$LIPO" -create "$@" -output "$sysroot/usr/lib/$f"; fi
done
