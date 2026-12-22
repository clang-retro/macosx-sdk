#!/bin/sh
# Compile and link the programs of tests/link for each release and
# processor, against the sysroots of build-sysroot.sh. The script does not
# run the programs; tests/qemu-run.sh does that.
#
#   link-check.sh [RELEASE...]
#
#   SYSROOTS  the folder with the sysroots (default: ./sysroots)
#   CLANG     clang from clang-retro/llvm (default: clang on PATH)
#   LD        ld64 for PowerPC Mac OS X (default: powerpc-apple-darwin8-ld
#             on PATH)
#   OUT       the folder for the programs (default: ./build/link-check)
set -e
here=$(cd "$(dirname "$0")" && pwd)
SYSROOTS=${SYSROOTS:-$PWD/sysroots}
CLANG=${CLANG:-clang}
LD=${LD:-$(command -v powerpc-apple-darwin8-ld)}
OUT=${OUT:-$PWD/build/link-check}
[ $# -gt 0 ] || set -- 10.0 10.1 10.2 10.3 10.4 10.5 10.6 10.7 10.8 10.9 10.10 10.11 10.12 10.13 10.14 10.15
mkdir -p "$OUT"
fails=0

# These programs use only APIs that are not on x86_64 (Display
# PostScript, the QuickTime C API, NSMailDelivery). They are not built
# for x86_64.
X86_64_SKIP="psops quicktime message"

# build ARCH RELEASE NAME SOURCE FLAGS...: compile and link one program.
build() {
  arch=$1 release=$2 name=$3 src=$4
  shift 4
  if [ "$arch" = x86_64 ]; then
    case " $X86_64_SKIP " in
    *" $name "*) return 0 ;;
    esac
  fi
  if "$CLANG" --target="$arch-apple-macosx$release" -isysroot "$SYSROOTS/macosx$release" \
      -fuse-ld="$LD" -Werror "$src" "$@" -o "$OUT/$name-$arch-$release"; then
    echo "ok   $name $arch $release"
  else
    echo "FAIL $name $arch $release"
    fails=$((fails + 1))
  fi
}

for release in "$@"; do
  arches=ppc
  case $release in 10.4|10.5) arches="ppc i386" ;; 10.[6-9]|10.1[0-3]) arches="i386 x86_64" ;; 10.1[4-9]) arches=x86_64 ;; esac
  for arch in $arches; do
    build "$arch" "$release" hello "$here/link/hello.c"
    build "$arch" "$release" libsystem "$here/link/libsystem.c"
    build "$arch" "$release" objc "$here/link/objc.m" -framework Foundation -lobjc
    case $release in
    10.[0-4]) ;;
    *) build "$arch" "$release" foundation105 "$here/link/foundation105.m" -framework Foundation -lobjc ;;
    esac
    case $release in
    10.[0-5]) ;;
    *) build "$arch" "$release" foundation106 "$here/link/foundation106.m" -fblocks -framework Foundation -lobjc ;;
    esac
    case $release in
    10.[0-6]) ;;
    *) build "$arch" "$release" foundation107 "$here/link/foundation107.m" -fblocks -framework Foundation -lobjc ;;
    esac
    case $release in
    10.[0-6]) ;;
    *) build "$arch" "$release" libsystem107 "$here/link/libsystem107.c" -fblocks ;;
    esac
    case $release in
    10.[0-2]) ;;
    *) build "$arch" "$release" python "$here/link/python.c" -framework Python ;;
    esac
    case $release in
    # The Ruby.framework of 10.9 and later has Ruby 2.0, and this SDK does not
    # have its headers yet.
    10.[0-4]|10.9|10.1[0-9]) ;;
    *) build "$arch" "$release" ruby "$here/link/ruby.c" -framework Ruby ;;
    esac
    case $release in
    10.[0-5]) ;;
    *)
      # From 10.11, Apple's SDK has no OpenSSL headers.
      case $release in
      10.1[1-9]) ;;
      *) build "$arch" "$release" openssl098 "$here/link/openssl098.c" -lssl -lcrypto ;;
      esac
      build "$arch" "$release" opencl "$here/link/opencl.c" -framework OpenCL -framework OpenGL \
        -framework IOSurface -framework CoreFoundation
      build "$arch" "$release" opendirectory "$here/link/opendirectory.m" -framework OpenDirectory \
        -framework Foundation -framework CoreFoundation -lobjc
      build "$arch" "$release" security106 "$here/link/security106.c" -framework Security \
        -framework CoreFoundation
      build "$arch" "$release" appservices107 "$here/link/appservices107.c" \
        -framework ApplicationServices -framework CoreFoundation
      build "$arch" "$release" opengl107 "$here/link/opengl107.c" -framework OpenGL
      build "$arch" "$release" accelerate107 "$here/link/accelerate107.c" -framework Accelerate
      # From 10.12, the QTKit headers declare only QTMovieModernizer.
      case $release in
      10.[6-9]|10.1[01]) build "$arch" "$release" qtkit107 "$here/link/qtkit107.m" -framework QTKit \
           -framework Foundation -lobjc ;;
      *) build "$arch" "$release" qtkit1012 "$here/link/qtkit1012.m" -framework QTKit \
           -framework Foundation -lobjc ;;
      esac
      build "$arch" "$release" appkit107 "$here/link/appkit107.m" -framework Cocoa -lobjc
      build "$arch" "$release" coreservices107 "$here/link/coreservices107.c" -framework CoreServices
      # Mac OS X 10.9 does not have ServerNotification.
      servernotification="-framework ServerNotification"
      case $release in 10.[0-8]) ;; *) servernotification= ;; esac
      build "$arch" "$release" frameworks106 "$here/link/frameworks106.m" -framework QuartzCore \
        -framework QuickLook -framework CoreAudio -framework AudioUnit -framework CoreData \
        -framework OSAKit -framework InputMethodKit -framework PreferencePanes -framework SyncServices \
        -framework CalendarStore -framework InstantMessage $servernotification -framework QTKit \
        -framework IOBluetooth -framework Cocoa -lobjc
      build "$arch" "$release" imagecapture106 "$here/link/imagecapture106.m" \
        -framework ImageCaptureCore -framework Foundation -lobjc
      build "$arch" "$release" corewlan106 "$here/link/corewlan106.m" -framework CoreWLAN \
        -framework Foundation -lobjc
      build "$arch" "$release" location106 "$here/link/location106.m" -framework CoreLocation \
        -framework ServiceManagement -framework Foundation -framework CoreFoundation -lobjc
      build "$arch" "$release" bluetooth107 "$here/link/bluetooth107.m" -framework IOBluetooth \
        -framework Foundation -lobjc
      build "$arch" "$release" iokit107 "$here/link/iokit107.c" -framework IOKit \
        -framework CoreFoundation
      build "$arch" "$release" addressbook107 "$here/link/addressbook107.m" -framework AddressBook \
        -framework Cocoa -lobjc
      ;;
    esac
    case $release in
    10.[0-5]) ;;
    *) build "$arch" "$release" dispatch "$here/link/dispatch.c" -fblocks ;;
    esac
    case $release in
    10.[0-6]) ;;
    *) build "$arch" "$release" lion "$here/link/lion.c" -fblocks
       build "$arch" "$release" coremedia "$here/link/coremedia.c" -framework CoreMedia \
         -framework CoreFoundation
       build "$arch" "$release" frameworks107 "$here/link/frameworks107.m" -fblocks \
         -framework AVFoundation -framework StoreKit -framework IMServicePlugIn -framework GSS -framework VideoDecodeAcceleration \
         -framework CoreMediaIO -framework CoreMedia -framework Foundation -lobjc ;;
    esac
    case $release in
    10.[0-7]) ;;
    *) build "$arch" "$release" mountainlion "$here/link/mountainlion.c"
       build "$arch" "$release" frameworks108 "$here/link/frameworks108.m" -fblocks \
         -framework GameKit -framework SceneKit -framework VideoToolbox -framework CoreMedia \
         -framework CoreVideo -framework ImageIO -framework Cocoa -lobjc
       # Accounts, Social, EventKit and GLKit have no i386 library.
       if [ "$arch" = x86_64 ]; then
         build "$arch" "$release" frameworks108x "$here/link/frameworks108x.m" -fblocks \
           -framework Accounts -framework Social -framework EventKit -framework GLKit \
           -framework OpenGL -framework Foundation -lobjc
       fi ;;
    esac
    case $release in
    10.[0-5]) ;;
    *) build "$arch" "$release" instantmessage "$here/link/instantmessage.m" -framework InstantMessage \
         -framework Foundation -lobjc ;;
    esac
    build "$arch" "$release" corefoundation "$here/link/corefoundation.c" -framework CoreFoundation
    build "$arch" "$release" glut "$here/link/glut.c" -framework GLUT
    build "$arch" "$release" carbon "$here/link/carbon.c" -framework CoreServices
    build "$arch" "$release" appservices "$here/link/appservices.c" -framework ApplicationServices \
      -framework CoreFoundation
    # From 10.14 there is no QuickTime framework.
    case $release in
    10.1[4-9]) ;;
    *) build "$arch" "$release" carbonsizes "$here/link/carbonsizes.c" -framework Carbon -framework QuickTime ;;
    esac
    build "$arch" "$release" carbonui "$here/link/carbonui.c" -framework Carbon \
      -framework CoreFoundation
    build "$arch" "$release" carbonparity "$here/link/carbonparity.c" -framework Carbon \
      -framework CoreFoundation
    case $release in
    10.1[4-9]) ;;
    *) build "$arch" "$release" release105 "$here/link/release105.c" -framework Carbon \
         -framework QuickTime -framework ApplicationServices -framework CoreServices \
         -framework CoreFoundation ;;
    esac
    build "$arch" "$release" psops "$here/link/psops.c" -framework AppKit
    # From 10.13, only Accelerate can link with vecLib (its client list).
    veclib=vecLib
    case $release in 10.1[3-9]) veclib=Accelerate ;; esac
    build "$arch" "$release" veclib "$here/link/accelerate.c" -framework $veclib
    build "$arch" "$release" coremidi "$here/link/coremidi.c" -framework CoreMIDI -framework CoreFoundation
    build "$arch" "$release" coreaudio "$here/link/coreaudio.c" -framework CoreAudio
    build "$arch" "$release" audiounit "$here/link/audiounit.c" -framework AudioUnit -framework CoreServices
    build "$arch" "$release" audiotoolbox "$here/link/audiotoolbox.c" -framework AudioToolbox -framework CoreServices
    build "$arch" "$release" quicktime "$here/link/quicktime.c" -framework QuickTime -framework Carbon
    build "$arch" "$release" agl "$here/link/agl.c" -framework AGL -framework OpenGL
    # From 10.11, ICADevices exports ICASendNotification.
    icadevices=
    case $release in 10.1[1-9]) icadevices="-framework ICADevices" ;; esac
    build "$arch" "$release" imagecapture "$here/link/imagecapture.c" -framework Carbon $icadevices
    build "$arch" "$release" coremidiserver "$here/link/coremidiserver.c" -framework CoreMIDIServer \
      -framework CoreMIDI -framework CoreFoundation
    build "$arch" "$release" iokit "$here/link/iokit.c" -framework IOKit -framework CoreFoundation
    build "$arch" "$release" screensaver "$here/link/screensaver.m" -framework ScreenSaver \
      -framework ExceptionHandling -framework AppKit -framework Foundation -lobjc
    # Apple's SDK of 10.9 does not have the Message framework.
    case $release in
    10.[0-8]) build "$arch" "$release" message "$here/link/message.m" -framework Message -framework Foundation -lobjc ;;
    esac
    # The frameworks that are new in 10.10 have only x86_64 libraries.
    case $arch:$release in
    x86_64:10.1[0-9])
      build "$arch" "$release" frameworks1010 "$here/link/frameworks1010.m" -framework CloudKit \
        -framework CoreBluetooth -framework CryptoTokenKit -framework FinderSync -framework Hypervisor \
        -framework LocalAuthentication -framework MultipeerConnectivity -framework NetworkExtension \
        -framework NotificationCenter -framework vmnet -framework Foundation -lobjc ;;
    esac
    # The frameworks that are new in 10.11 (x86_64).
    case $arch:$release in
    x86_64:10.1[1-9])
      build "$arch" "$release" frameworks1011 "$here/link/frameworks1011.m" -framework Contacts \
        -framework ContactsUI -framework GameplayKit -framework Metal -framework MetalKit \
        -framework ModelIO -framework Photos -framework PhotosUI -framework Foundation -lobjc ;;
    esac
    # The frameworks that are new in 10.12 (x86_64).
    case $arch:$release in
    x86_64:10.1[2-9])
      build "$arch" "$release" frameworks1012 "$here/link/frameworks1012.m" -framework Intents \
        -framework MediaPlayer -framework SafariServices -framework Foundation -lobjc ;;
    esac
    # The frameworks that are new in 10.13 (x86_64).
    case $arch:$release in
    x86_64:10.1[3-9])
      build "$arch" "$release" frameworks1013 "$here/link/frameworks1013.m" -framework BusinessChat \
        -framework CoreML -framework CoreSpotlight -framework MetalPerformanceShaders -framework Vision \
        -framework Foundation -lobjc ;;
    esac
    case $release in
    10.4|10.5) build "$arch" "$release" probes "$here/measure/probes.c" -framework CoreFoundation ;;
    esac
    case $release in
    10.0|10.1|10.2) ;;
    *) build "$arch" "$release" webkit "$here/link/webkit.m" -framework WebKit -framework AppKit \
         -framework Foundation -lobjc
       build "$arch" "$release" applescriptkit "$here/link/applescriptkit.m" -framework AppleScriptKit \
         -framework Foundation -lobjc ;;
    esac
    case $release in
    10.5) build "$arch" "$release" coretext "$here/link/coretext.c" -framework ApplicationServices \
         -framework CoreFoundation
       build "$arch" "$release" oss105 "$here/link/oss105.c" \
         -I"$SYSROOTS/macosx$release/usr/include/apr-1" -DMACOSX -D_LONGLONG_TYPE \
         -lapr-1 -laprutil-1 -lsvn_subr-1 -lneon -lexpat -lxar -lffi -lfcgi -lwrap -ldtrace
       build "$arch" "$release" frameworks105 "$here/link/frameworks105.m" -framework CalendarStore \
         -framework QuickLook -framework ScriptingBridge -framework JavaScriptCore \
         -framework LatentSemanticMapping -framework PubSub -framework CoreVideo \
         -framework ApplicationServices -framework Foundation -lobjc
       build "$arch" "$release" probes105 "$here/measure/probes105.c" -framework CoreFoundation \
         -framework CoreServices -framework QuickLook -framework Security ;;
    esac
    case $release in
    10.[4-7])
      build "$arch" "$release" quartz "$here/link/quartz.m" -framework Quartz -framework AppKit \
        -framework Foundation -lobjc
    esac
    case $release in
    10.4|10.5)
      build "$arch" "$release" coredata "$here/link/coredata.m" -framework CoreData -framework Foundation -lobjc
      build "$arch" "$release" installer "$here/link/installer.m" -framework InstallerPlugins \
        -framework AppKit -framework Foundation -lobjc
      ;;
    esac
    case $release in
    10.[0-3]) ;;
    *)
       # Mac OS X 10.8 does not have XgridFoundation.
       xgrid=-framework\ XgridFoundation
       case $release in 10.[0-7]) ;; *) xgrid= ;; esac
       build "$arch" "$release" scripting "$here/link/scripting.m" -framework OSAKit -framework Automator \
         -framework InstantMessage $xgrid -framework SyncServices -framework AppKit \
         -framework Foundation -lobjc ;;
    esac
    case $release in
    10.0) ;;
    *) build "$arch" "$release" prefpane "$here/link/prefpane.m" -framework PreferencePanes \
         -framework AppKit -framework Foundation -lobjc ;;
    esac
    case $release in
    10.0|10.1) ;;
    *) build "$arch" "$release" sasl "$here/link/sasl.c" -lsasl2
       build "$arch" "$release" pcsc "$here/link/pcsc.c" -framework PCSC
       build "$arch" "$release" ldap "$here/link/ldap.c" -framework LDAP
       build "$arch" "$release" kerberos "$here/link/kerberos.c" -framework Kerberos
       build "$arch" "$release" addressbook "$here/link/addressbook.c" -framework AddressBook \
         -framework CoreFoundation
       build "$arch" "$release" addressbook-objc "$here/link/addressbook.m" -framework AddressBook \
         -framework AppKit -framework Foundation -lobjc
       build "$arch" "$release" bluetooth "$here/link/bluetooth.m" -framework IOBluetooth \
         -framework IOBluetoothUI -framework Foundation -framework CoreFoundation -lobjc
       build "$arch" "$release" discrecording "$here/link/discrecording.m" -framework DiscRecording \
         -framework DiscRecordingUI -framework Foundation -framework CoreFoundation -lobjc
       build "$arch" "$release" coreservices "$here/link/coreservices.c" -framework CoreServices \
         -framework CoreFoundation ;;
    esac
    case $release in
    10.0|10.1|10.2) ;;
    *) build "$arch" "$release" dvdplayback "$here/link/dvdplayback.c" -framework DVDPlayback
       build "$arch" "$release" securityui "$here/link/securityui.m" -framework SecurityInterface \
         -framework SecurityFoundation -framework AppKit -framework Foundation -lobjc ;;
    esac
    # Mac OS X 10.0 has no two-level namespace: the OpenGL framework does
    # not re-export libGL and libGLU, so the program links them itself.
    case $release in
    10.0) build "$arch" "$release" opengl "$here/link/opengl.c" -framework OpenGL \
         -L"$SYSROOTS/macosx$release/System/Library/Frameworks/OpenGL.framework/Libraries" -lGL -lGLU ;;
    *) build "$arch" "$release" opengl "$here/link/opengl.c" -framework OpenGL ;;
    esac
    case $release in
    10.4|10.5) build "$arch" "$release" corevideo "$here/link/corevideo.c" -framework QuartzCore \
         -framework CoreFoundation -framework ApplicationServices
       build "$arch" "$release" quartzcore "$here/link/quartzcore.m" -framework QuartzCore \
         -framework Foundation -framework ApplicationServices -lobjc
       build "$arch" "$release" qtkit "$here/link/qtkit.m" -framework QTKit -framework Cocoa \
         -framework QuickTime -lobjc ;;
    esac
    case $release in
    10.0|10.1|10.2) ;;
    *) build "$arch" "$release" resolv "$here/link/resolv.c" -lresolv
       build "$arch" "$release" accelerate "$here/link/accelerate.c" -framework Accelerate
       build "$arch" "$release" vimage "$here/link/vimage.c" -framework Accelerate ;;
    esac
    case $release in
    10.4|10.5) build "$arch" "$release" openal "$here/link/openal.c" -framework OpenAL ;;
    esac
    case $release in
    10.[0-3]) ;;
    *) build "$arch" "$release" tk "$here/link/tcltk.c" -DHAVE_TK -DMAC_OSX_TK \
         -I"$SYSROOTS/macosx$release/System/Library/Frameworks/Tcl.framework/Headers" \
         -I"$SYSROOTS/macosx$release/System/Library/Frameworks/Tk.framework/Headers" \
         -framework Tk -framework Tcl ;;
    esac
    case $release in
    10.[0-2]) ;;
    *) build "$arch" "$release" tcl "$here/link/tcltk.c" \
         -I"$SYSROOTS/macosx$release/System/Library/Frameworks/Tcl.framework/Headers" -framework Tcl ;;
    esac
    case $release in
    10.4|10.5)
      build "$arch" "$release" cocoa "$here/link/cocoa.m" -framework Cocoa -framework ApplicationServices \
        -framework OpenGL -framework GLUT -lobjc
      build "$arch" "$release" frameworks "$here/link/frameworks.c" -framework CoreServices \
        -framework IOKit -framework DiskArbitration -framework SystemConfiguration \
        -framework Security -framework DirectoryService
      build "$arch" "$release" security "$here/link/security.c" -framework Security
      build "$arch" "$release" seccms "$here/link/seccms.c" -framework Security -framework CoreFoundation
      build "$arch" "$release" secnew "$here/link/secnew.c" -framework Security -framework CoreFoundation
      build "$arch" "$release" libs "$here/link/libs.c" -I"$SYSROOTS/macosx$release/usr/include/libxml2" \
        -lz -lbz2 -liconv -lxml2 -lxslt -lexslt -lssl -lcrypto -lcurl -lncurses -lform -lmenu \
        -lpanel -ledit -lpcap -lpam -ltidy -liodbc -lcups -lbsm -lsqlite3 ;;
    esac
    hw=
    case $release in
    10.0|10.1) ;;
    10.2) hw=-DHAVE_TWAIN ;;
    *) hw="-DHAVE_TWAIN -DHAVE_FF -framework ForceFeedback -framework IOKit" ;;
    esac
    case $release in
    10.0|10.1) build "$arch" "$release" hardware "$here/link/hardware.c" -framework AppleTalk \
         -framework DrawSprocket -framework Carbon ;;
    10.[2-8]) build "$arch" "$release" hardware "$here/link/hardware.c" -framework AppleTalk \
         -framework DrawSprocket -framework TWAIN -framework Carbon $hw ;;
    # Mac OS X 10.9 does not have AppleTalk, and 10.14 has no DrawSprocket.
    10.9|10.1[0-3]) build "$arch" "$release" hardware "$here/link/hardware.c" -DNO_APPLETALK \
         -framework DrawSprocket -framework TWAIN -framework Carbon $hw ;;
    *) build "$arch" "$release" hardware "$here/link/hardware.c" -DNO_APPLETALK -DNO_DRAWSPROCKET \
         -framework TWAIN -framework Carbon $hw ;;
    esac
    case $release in
    10.0|10.1|10.2|10.3) build "$arch" "$release" early "$here/link/early.c" -framework IOKit ;;
    esac
    case $release in
    10.0|10.1|10.2) build "$arch" "$release" openssl096 "$here/link/openssl096.c" -lssl -lcrypto ;;
    10.3) build "$arch" "$release" openssl097b "$here/link/openssl097b.c" -lssl -lcrypto ;;
    esac
    case $release in
    10.0) build "$arch" "$release" earlyfw "$here/link/earlyfw.c" -framework Carbon -framework OpenGL \
        -framework GLUT -framework vecLib -framework CoreAudio -framework AudioUnit \
        -framework AudioToolbox -framework QuickTime -framework AppleShareClient \
        -framework AppleShareClientCore -framework CoreMIDI -framework IOKit -framework CoreFoundation \
        "$SYSROOTS/macosx10.0/System/Library/Frameworks/OpenGL.framework/Versions/A/Libraries/libGLU.dylib" ;;
    10.1|10.2|10.3) build "$arch" "$release" earlyfw "$here/link/earlyfw.c" -framework Carbon \
        -framework OpenGL -framework GLUT -framework vecLib -framework CoreAudio -framework AudioUnit \
        -framework AudioToolbox -framework QuickTime -framework AppleShareClient \
        -framework AppleShareClientCore -framework CoreMIDI -framework IOKit -framework JavaEmbedding ;;
    esac
    case $release in
    10.1) build "$arch" "$release" early101 "$here/link/early101.c" -framework Kerberos -framework PCSC ;;
    esac
    case $release in
    10.[4-7]) build "$arch" "$release" gaps104 "$here/link/gaps104.c" -framework CoreServices \
        -framework DVDPlayback -framework Carbon -framework vecLib ;;
    esac
    case $release in
    10.[5-7])
      netfs=; case $release in 10.[67]) netfs="-framework NetFS" ;; esac
      opencl=; case $release in 10.7|10.8) opencl="-framework OpenCL" ;; esac
      build "$arch" "$release" gaps105 "$here/link/gaps105.c" -framework FWAUserLib \
        -framework IOKit -framework Kerberos -framework CoreMIDI -framework Accelerate \
        -framework CoreVideo -framework ICADevices -framework JavaScriptCore -framework DirectoryService \
        -framework AudioToolbox $netfs -framework SystemConfiguration -framework PCSC -framework DVDPlayback \
        -framework OpenGL -framework AppleShareClientCore -framework DiskArbitration -framework QuickLook \
        -framework Security $opencl -framework Carbon -framework CoreFoundation
      jfe=; case $release in 10.5) jfe="-framework JavaFrameEmbedding" ;; esac
      build "$arch" "$release" gaps105objc "$here/link/gaps105objc.m" -framework RubyCocoa \
        -framework IOBluetoothUI -framework IOBluetooth -framework QuartzCore $jfe -framework Cocoa -lobjc
      build "$arch" "$release" carbon105 "$here/link/carbon105.c" -framework Carbon -framework QuickTime \
        -framework ApplicationServices -framework CoreServices -framework CoreFoundation ;;
    esac
    case $release in
    10.4|10.5)
      build "$arch" "$release" devicemodules "$here/link/devicemodules.c" -framework FWAUserLib \
        -framework ICADevices -framework DVComponentGlue -framework AGL -framework OpenGL \
        -framework QuickTime -framework Carbon ;;
    esac
    case $release in
    10.4|10.5)
      ak="-framework CoreAudioKit -framework AudioUnit -framework Cocoa -lobjc"
      [ "$release" = 10.5 ] && ak="$ak -framework Collaboration -framework InputMethodKit"
      build "$arch" "$release" audiokit "$here/link/audiokit.m" $ak ;;
    esac
    case $release in
    10.5)
      build "$arch" "$release" libsystem105 "$here/link/libsystem105.c" -ledit -lcups -lcurl \
        -lsqlite3 -liodbcinst
      build "$arch" "$release" objc2 "$here/link/objc2.m" -lobjc ;;
    esac
  done
  # The class size program of tools/gen-measure.py (PowerPC only: the
  # program reads the structures of the old Objective-C runtime).
  case $release in
  10.4|10.5)
    if flags=$(CLANG=$CLANG python3 "$here/../tools/gen-measure.py" "$SYSROOTS/macosx$release" \
        "$release" "$OUT/measure-$release.m"); then
      # shellcheck disable=SC2086
      build ppc "$release" measure "$OUT/measure-$release.m" $flags -lobjc
    else
      echo "FAIL measure ppc $release"
      fails=$((fails + 1))
    fi ;;
  esac
done
[ "$fails" = 0 ] || { echo "$fails failed"; exit 1; }
