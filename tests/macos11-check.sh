#!/bin/sh
# Compile and link the programs of tests/macos11 for x86_64 and arm64,
# against the macOS 11 sysroot of tools/make-macos11.py, and compile the
# umbrella header of each framework. The script does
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
  build $arch apis108 "$here/macos11/apis108.m" -fobjc-arc -framework AVFoundation \
    -framework AppKit -framework CoreLocation -framework Foundation
  build $arch apis1014 "$here/macos11/apis1014.m" -fobjc-arc -framework Foundation
  build $arch appkit1014 "$here/macos11/appkit1014.m" -fobjc-arc -framework AppKit \
    -framework QuartzCore
  build $arch metal "$here/macos11/metal.m" -fobjc-arc -framework Metal -framework QuartzCore \
    -framework MetalPerformanceShaders \
    -framework Foundation
  build $arch services "$here/macos11/services.m" -fobjc-arc -framework MetalKit \
    -framework Metal -framework AppKit -framework LocalAuthentication \
    -framework UserNotifications -framework GameController -framework CoreML \
    -framework CoreBluetooth -framework Foundation
  build $arch games "$here/macos11/games.m" -fobjc-arc -framework ModelIO -framework MetalKit \
    -framework Metal -framework NaturalLanguage -framework Vision -framework CoreImage \
    -framework SpriteKit -framework GameplayKit -framework AppKit -framework Foundation
  build $arch apps "$here/macos11/apps.m" -fobjc-arc -framework Contacts \
    -framework ContactsUI -framework CoreSpotlight -framework Photos -framework PhotosUI \
    -framework MapKit -framework CloudKit -framework AVKit -framework MediaPlayer \
    -framework CoreLocation -framework AppKit -framework Foundation
  build $arch extensions "$here/macos11/extensions.m" -fobjc-arc -framework FinderSync \
    -framework AdSupport -framework AppleScriptObjC -framework MultipeerConnectivity \
    -framework SafariServices -framework NotificationCenter -framework BusinessChat \
    -framework iTunesLibrary -framework MediaLibrary -framework CryptoTokenKit \
    -framework MediaAccessibility -framework VideoSubscriberAccount \
    -framework AppKit -framework Foundation
  build $arch vpn "$here/macos11/vpn.m" -fobjc-arc -framework NetworkExtension \
    -framework Network -framework MediaToolbox -framework CoreMedia \
    -framework AudioVideoBridging -framework Intents -framework Foundation
  build $arch simd "$here/macos11/simd.cpp" --driver-mode=g++ -std=c++17
  hv=
  [ $arch = x86_64 ] && hv="-framework Hypervisor"
  build $arch netvm "$here/macos11/netvm.c" -framework Network -framework vmnet $hv
done
# Each framework with an umbrella header (Foo/Foo.h) must compile alone.
# The QuickTime, QTKit and DVComponentGlue headers are 32-bit only.
for fw in "$SYSROOT"/System/Library/Frameworks/*.framework; do
  name=${fw##*/}
  name=${name%.framework}
  [ -f "$fw/Headers/$name.h" ] || continue
  case $name in QuickTime|QTKit|DVComponentGlue) continue ;; esac
  printf '#import <%s/%s.h>\n' "$name" "$name" > "$OUT/fw-$name.m"
  for arch in x86_64 arm64; do
    if ! "$CLANG" --target="$arch-apple-macos11" -isysroot "$SYSROOT" -fsyntax-only \
        "$OUT/fw-$name.m" > "$OUT/fw-$name-$arch.log" 2>&1; then
      echo "FAIL framework $name $arch"
      head -5 "$OUT/fw-$name-$arch.log"
      fails=$((fails + 1))
    fi
  done
done
[ "$fails" = 0 ] || { echo "$fails checks failed"; exit 1; }
