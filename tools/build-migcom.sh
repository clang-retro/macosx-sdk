#!/bin/sh
# Build migcom, the MIG compiler of Darwin's bootstrap_cmds, for the host.
#
#   build-migcom.sh SRC XNU OUT
#
# SRC is the bootstrap_cmds checkout, XNU the xnu checkout (for the Mach
# headers that migcom uses) and OUT the migcom program to write. Needs a
# host C compiler (HOSTCC, default clang), bison and flex. The files in
# tools/migcom are small replacements for the Darwin headers that are not
# on the host.
set -e
src=${1:?usage: build-migcom.sh SRC XNU OUT}/migcom.tproj
xnu=${2:?usage: build-migcom.sh SRC XNU OUT}/osfmk
out=${3:?usage: build-migcom.sh SRC XNU OUT}
here=$(cd "$(dirname "$0")" && pwd)
HOSTCC=${HOSTCC:-clang}
mkdir -p "$(dirname "$out")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cp -R "$src"/. "$tmp/src"
# Build for the 32-bit Mach message layout of PowerPC and Intel.
echo '#include "i386/mig_machine.h"' >"$tmp/src/mig_machine.h"
# The old-style definition of WriteLogMsg does not match its prototype.
sed 's/^    int where, what;$/    boolean_t where, what;/' "$tmp/src/utils.c" >"$tmp/src/utils.c.new"
mv "$tmp/src/utils.c.new" "$tmp/src/utils.c"
# SkipVFPrintf expects that va_list is a value (as on the 32-bit hosts of
# Darwin). On x86_64 it is an array, and then the skipped arguments are
# also gone for the caller. Use a copy, so that the server code of
# upl.defs does not make migcom crash.
sed -e '/^SkipVFPrintf(file, fmt, pvar)$/,/^}$/{s/^SkipVFPrintf(file, fmt, pvar)$/SkipVFPrintf(file, fmt, pvar_in)/;s/^    va_list pvar;$/    va_list pvar_in;/;s/^{$/{\n    va_list pvar;\n    va_copy(pvar, pvar_in);/;}' \
  "$tmp/src/utils.c" >"$tmp/src/utils.c.new"
mv "$tmp/src/utils.c.new" "$tmp/src/utils.c"
mkdir -p "$tmp/inc"
cp -R "$xnu/mach" "$tmp/inc/mach"
rm -rf "$tmp/inc/mach/machine"
cp -R "$xnu/mach/i386" "$tmp/inc/mach/machine"
cp -R "$here/migcom/." "$tmp/inc/"
printf 'char *MigGenerationDate = "";\nchar *MigMoreData = "";\n' >"$tmp/vers.c"
(cd "$tmp" && bison -d -y -o parser.c src/parser.y && flex -o lexxer.c src/lexxer.l)
"$HOSTCC" -w -O1 -std=gnu89 -I"$tmp" -I"$tmp/inc" -I"$tmp/src" -D__MACH30__ -D__private_extern__= \
  -include sys/types.h -o "$out" "$tmp"/src/*.c "$tmp/parser.c" "$tmp/lexxer.c" "$tmp/vers.c"
