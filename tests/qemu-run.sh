#!/bin/sh
# Run programs on Mac OS X for PowerPC in QEMU and print their output.
#
#   qemu-run.sh RELEASE IMAGE DIR
#
# RELEASE is 10.0, 10.4 or 10.5: it selects the QEMU machine. IMAGE is a
# disk image with the test runner of dos-sdk (macosx/guest or
# macosx/guest-10.0) installed. DIR holds run.sh and the files that it
# uses. The guest runs run.sh in a copy of DIR. The script prints the
# output of run.sh and exits with 1 when the guest did not finish.
#
#   QEMU     qemu-system-ppc (default: on PATH)
#   TIMEOUT  seconds QEMU may run (default: 900)
release=${1:?usage: qemu-run.sh RELEASE IMAGE DIR}
image=${2:?usage: qemu-run.sh RELEASE IMAGE DIR}
dir=${3:?usage: qemu-run.sh RELEASE IMAGE DIR}
QEMU=${QEMU:-qemu-system-ppc}
bootx='boot-device=hd:,\System\Library\CoreServices\BootX'
case $release in
10.4) set -- -M mac99,via=pmu -m 1024 ;;
10.5) set -- -M mac99,via=pmu -m 1024 -prom-env "$bootx" ;;
10.0) set -- -M mac99 -m 512 -prom-env "$bootx" ;;
*) echo "qemu-run.sh: RELEASE is 10.0, 10.4 or 10.5" >&2; exit 2 ;;
esac
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
# A whole-disk FAT volume named CDTEST, which Mac OS X mounts on its own.
img=$tmp/cdtest.img
dd if=/dev/zero of="$img" bs=1M count=64 2>/dev/null
mkfs.vfat -n CDTEST "$img" >/dev/null
mcopy -i "$img" -s "$dir"/* ::
timeout "${TIMEOUT:-900}" "$QEMU" "$@" -cpu G4 \
  -drive file="$image",media=disk,snapshot=on \
  -drive file="$img",format=raw,media=disk \
  -boot c -display none -serial none -monitor none >"$tmp/qemu.log" 2>&1
if ! mcopy -i "$img" ::DONE.TXT "$tmp/done.txt" 2>/dev/null; then
  echo "qemu-run.sh: the guest did not finish" >&2
  cat "$tmp/qemu.log" >&2
  exit 1
fi
mcopy -i "$img" ::OUT.TXT -
