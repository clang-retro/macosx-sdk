#!/bin/sh
# Build the Mac OS X sysroots: the stub libraries, the start files and
# the headers of each release.
#
#   build-sysroot.sh [RELEASE...]
#
# RELEASE is 10.0 to 10.15 (default: all). The sysroot of a release goes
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
[ $# -gt 0 ] || set -- 10.0 10.1 10.2 10.3 10.4 10.5 10.6 10.7 10.8 10.9 10.10 10.11 10.12 10.13 10.14 10.15
for release in "$@"; do
  root=$OUT/macosx$release
  rm -rf "$root"
  mkdir -p "$root"
  python3 "$here/tools/make-stubs.py" "$release" "$here/exports/$release" "$root"
  sh "$here/crt/build.sh" "$release" "$root"
  mkdir -p "$root/usr"
  cp -R "$here/include" "$root/usr/include"
  # Each SDK of Apple sets the default of MAC_OS_X_VERSION_MAX_ALLOWED to
  # its own release. The headers of 10.0 to 10.4 are the same, thus the
  # sysroots of 10.0 to 10.3 change the default from 10.4 to their release.
  case $release in
  10.[0-3])
    v=$(echo "$release" | tr . _)
    sed -i.bak "s/#define MAC_OS_X_VERSION_MAX_ALLOWED MAC_OS_X_VERSION_10_4$/#define MAC_OS_X_VERSION_MAX_ALLOWED MAC_OS_X_VERSION_$v/" \
      "$root/usr/include/AvailabilityMacros.h"
    rm -f "$root/usr/include/AvailabilityMacros.h.bak"
    ;;
  esac
  # Mac OS X 10.0 to 10.2 have OpenSSL 0.9.6 in place of OpenSSL 0.9.7
  # (include-10.2/), and 10.3 has OpenSSL 0.9.7b in place of 0.9.7i
  # (include-10.3/). Mac OS X 10.0 and 10.1 also have the BSD curses.h
  # of Libcurses-24 in place of the curses.h of ncurses (include-10.1/).
  case $release in
  10.[012]) cp -R "$here/include-10.2/." "$root/usr/include/" ;;
  10.3) cp -R "$here/include-10.3/." "$root/usr/include/" ;;
  esac
  case $release in
  10.[01]) cp -R "$here/include-10.1/." "$root/usr/include/" ;;
  esac
  # The C library, kernel, Mach and dispatch headers of Mac OS X 10.6
  # (Libc-594, xnu-1456, libdispatch-84.5) replace those of 10.4 and 10.5.
  # The headers of headers/darwin-10.6.removed are not in 10.6 and later.
  case $release in
  10.[0-5]) ;;
  *)
    cp -R "$here/include-10.6/." "$root/usr/include/"
    grep -v '^#' "$here/headers/darwin-10.6.removed" | while read -r h; do
      rm -rf "${root:?}/usr/include/$h"
    done
    ;;
  esac
  # The headers of Mac OS X 10.7 (Libc-763, xnu-1699, libdispatch-187.5)
  # replace those of 10.6. The headers of headers/darwin-10.7.removed
  # are not in 10.7.
  case $release in
  10.[0-6]) ;;
  *)
    cp -R "$here/include-10.7/." "$root/usr/include/"
    grep -v '^#' "$here/headers/darwin-10.7.removed" | while read -r h; do
      rm -rf "${root:?}/usr/include/$h"
    done
    ;;
  esac
  # The libraries that are newer in Mac OS X 10.6 and 10.7 (for example
  # SQLite 3.6.12 and 3.7.5): tools/install-libheaders.py writes their
  # headers into include-libs-10.6/ and include-libs-10.7/.
  case $release in
  10.[0-5]) ;;
  *) cp -R "$here/include-libs-10.6/." "$root/usr/include/" ;;
  esac
  case $release in
  10.[0-6]) ;;
  *) cp -R "$here/include-libs-10.7/." "$root/usr/include/" ;;
  esac
  # The headers of Mac OS X 10.8 (Libc-825, xnu-2050, libdispatch-228)
  # replace those of 10.7 and of the libraries above. The headers of
  # headers/darwin-10.8.removed are not in 10.8.
  case $release in
  10.[0-7]) ;;
  *)
    cp -R "$here/include-10.8/." "$root/usr/include/"
    grep -v '^#' "$here/headers/darwin-10.8.removed" | while read -r h; do
      rm -rf "${root:?}/usr/include/$h"
    done
    ;;
  esac
  # From 10.9, the Darwin headers of each release (include-10.N/, from
  # Libc, xnu, libpthread, libdispatch and others of the release) replace
  # those of the release before it, and the headers of
  # headers/darwin-10.N.removed are not in the release and later.
  minor=${release#10.}
  for n in 9 10 11 12 13 14 15; do
    [ "$minor" -ge "$n" ] || continue
    cp -R "$here/include-10.$n/." "$root/usr/include/"
    grep -v '^#' "$here/headers/darwin-10.$n.removed" | while read -r h; do
      rm -rf "${root:?}/usr/include/$h"
    done
  done
  # From 10.15, the libxml2 headers are in usr/include/libxml, and
  # usr/include/libxml2/libxml is a link to it, as in Apple's SDK.
  if [ "$minor" -ge 15 ] && [ -d "$root/usr/include/libxml2/libxml" ] && [ ! -L "$root/usr/include/libxml2/libxml" ]; then
    rm -rf "$root/usr/include/libxml"
    mv "$root/usr/include/libxml2/libxml" "$root/usr/include/libxml"
    ln -s ../libxml "$root/usr/include/libxml2/libxml"
  fi
  # The libraries of headers/darwin-10.5.manifest (APR, Subversion, neon,
  # expat and others) are only in Mac OS X 10.5. The older sysroots do
  # not get their headers, and not the folders that only they use.
  case $release in
  10.[0-4])
    grep -v '^#' "$here/headers/darwin-10.5.manifest" | cut -f1 | while read -r h; do
      rm -f "$root/usr/include/$h"
      d=${h%/*}
      [ "$d" = "$h" ] || rmdir -p "$root/usr/include/$d" 2>/dev/null || true
    done
    # These headers are new in 10.5. Configure checks and libc++ use a
    # function when its header exists (for example fcopyfile when
    # <copyfile.h> exists), thus the older sysroots must not have them.
    for h in copyfile.h execinfo.h libproc.h removefile.h sandbox.h spawn.h; do
      rm -f "$root/usr/include/$h"
    done
    ;;
  esac
  # Kernel.framework has headers only (for kernel extensions). It has no
  # library, thus make-stubs.py leaves only an empty Versions folder (the
  # Versions/Current link has no target). Its headers come from
  # xnu-792.25.20 (Mac OS X 10.4), thus only the 10.4 sysroot gets them.
  kf=$root/System/Library/Frameworks/Kernel.framework
  case $release in
  10.4)
    mkdir -p "$kf/Versions/A"
    ln -sfn A "$kf/Versions/Current"
    ;;
  esac
  # The headers of each framework go to Versions/Current/Headers, with a
  # Headers link at the top of the framework, as on Mac OS X. The
  # frameworks in an umbrella framework (frameworks/A.framework/
  # Frameworks/B.framework) go in its Frameworks folder. A Headers
  # link shares the headers of another framework (vecLib in Accelerate).
  (cd "$here/frameworks" && find . -name Headers \( -type d -o -type l \) | sort) | while read -r h; do
    fw=${h#./}
    fw=${fw%/Headers}
    dest=$root/System/Library/Frameworks/$fw
    # Core Text is public from 10.5. Mac OS X 10.4 has a private
    # framework of the same name, and its SDK has no Core Text headers.
    case $release:$fw in
    10.[0-4]:*/CoreText.framework) continue ;;
    esac
    # Some frameworks moved to another umbrella framework (AE and
    # LaunchServices moved from ApplicationServices to CoreServices in
    # 10.5), or out of their umbrella framework (CFNetwork moved from
    # CoreServices to /System/Library/Frameworks in 10.8). Their headers
    # go where the release has the framework.
    # From 10.10, vecLib.framework at the top level has only
    # Versions/A/vecLib, a link to the vecLib of Accelerate (10.11 also
    # has Versions/Current). It gets the Versions/Current and vecLib
    # links, so that <vecLib/vecLib.h> and -framework vecLib are found.
    if [ -d "$dest/Versions/A" ] && [ ! -L "$dest" ]; then
      [ -e "$dest/Versions/Current" ] || ln -s A "$dest/Versions/Current"
      name=${fw##*/}
      name=${name%.framework}
      [ -e "$dest/$name" ] || ln -s "Versions/Current/$name" "$dest/$name"
    fi
    if [ ! -d "$dest/Versions/Current/" ]; then
      case $fw in
      */Frameworks/*)
        dest=$(ls -d "$root"/System/Library/Frameworks/*.framework/Frameworks/"${fw##*/}" 2>/dev/null | head -1)
        # A framework that also has headers of its own at the top level
        # of frameworks/ (vecLib) keeps those.
        [ -n "$dest" ] || [ -d "$here/frameworks/${fw##*/}" ] || dest=$root/System/Library/Frameworks/${fw##*/}
        ;;
      *) dest= ;;
      esac
      [ -n "$dest" ] && [ -d "$dest/Versions/Current/" ] || continue
    fi
    # From 10.9, a framework can be a link: CoreGraphics, CoreText and
    # ImageIO of ApplicationServices link to frameworks at the top level,
    # and vecLib.framework links to the vecLib of Accelerate. The
    # headers go to the target of the link, once.
    if [ -L "$dest" ]; then
      dest=$(cd "$dest" && pwd -P)
      [ -e "$dest/Versions/Current/Headers" ] && continue
    fi
    cp -RL "$here/frameworks/$fw/Headers" "$dest/Versions/Current/Headers"
    ln -sf Versions/Current/Headers "$dest/Headers"
  done
  # From 10.9, the frameworks that are new in 10.9 and later (SpriteKit,
  # MapKit, Metal and others) get the clean-room headers of
  # frameworks-11/ (docs/frameworks-11.md), when the release has the
  # framework and frameworks/ does not give its headers. From 10.10,
  # usr/include gets the simd headers of include-11/.
  # From 10.12, the SDK declares only QTMovieModernizer of QTKit. The
  # headers of frameworks-11/QTKit.framework replace those of frameworks/.
  case $release in
  10.[0-9]|10.1[01]) ;;
  *) rm -rf "$root/System/Library/Frameworks/QTKit.framework/Versions/Current/Headers" ;;
  esac
  case $release in
  10.[0-8]) ;;
  *)
    for src in "$here"/frameworks-11/*.framework; do
      dest=$root/System/Library/Frameworks/${src##*/}
      [ -d "$src/Headers" ] && [ -d "$dest/Versions/Current/" ] || continue
      [ -e "$dest/Versions/Current/Headers" ] && continue
      cp -RL "$src/Headers" "$dest/Versions/Current/Headers"
      ln -sfn Versions/Current/Headers "$dest/Headers"
    done
    ;;
  esac
  case $release in
  10.[0-9]) ;;
  *) cp -R "$here/include-11/." "$root/usr/include/" ;;
  esac
  # A framework with several versions (Python.framework) has headers for
  # each version (frameworks/NAME.framework/Versions/V/Headers). They go
  # to the versions that the release has. The Headers link at the top of
  # the framework selects the headers of Versions/Current. A version can
  # also have Headers.R folders: Headers.R has the headers of the
  # releases up to R (Ruby 1.8.6 of 10.5 in Ruby.framework/Versions/1.8/
  # Headers.10.5). A release takes the first Headers.R that is not older
  # than it, and else Headers.
  (cd "$here/frameworks" && find . -path './*.framework/Versions/*/Headers' -type d | sort) | while read -r h; do
    v=${h#./}
    v=${v%/Headers}
    dest=$root/System/Library/Frameworks/$v
    [ -d "$dest" ] || continue
    pick=Headers
    for r in $(cd "$here/frameworks/$v" && ls -d Headers.* 2>/dev/null | sed 's/^Headers\.//' | sort -t. -k1,1n -k2,2n); do
      if [ "$(printf '%s\n%s\n' "$release" "$r" | sort -t. -k1,1n -k2,2n | head -1)" = "$release" ]; then
        pick=Headers.$r
        break
      fi
    done
    rm -rf "$dest/Headers"
    cp -RL "$here/frameworks/$v/$pick" "$dest/Headers"
    ln -sfn Versions/Current/Headers "$root/System/Library/Frameworks/${v%/Versions/*}/Headers"
  done
  # Mac OS X 10.0 and 10.1 have no HIServices framework: HIToolbox has
  # the Process Manager, the Icon Services and the other HIServices
  # interfaces. Then the HIServices headers go into HIToolbox, and their
  # includes name HIToolbox. A header of HIToolbox cannot find a framework
  # of ApplicationServices (such as QD), so it includes the umbrella
  # header of ApplicationServices.
  his=$here/frameworks/ApplicationServices.framework/Frameworks/HIServices.framework/Headers
  hit=$root/System/Library/Frameworks/Carbon.framework/Frameworks/HIToolbox.framework
  if [ ! -d "$root/System/Library/Frameworks/ApplicationServices.framework/Frameworks/HIServices.framework" ] &&
     [ -d "$hit/Versions/Current/Headers" ]; then
    for f in "$his"/*.h; do
      sed -e 's|<HIServices/|<HIToolbox/|g' \
        -e 's|^#include <QD/[^>]*>|#include <ApplicationServices/ApplicationServices.h>|' \
        "$f" > "$hit/Versions/Current/Headers/${f##*/}"
    done
  fi
  # The Tcl and Tk projects put links to their public headers in
  # /usr/include. Only a release that has the framework gets them.
  for item in Tcl:tcl.h Tcl:tclDecls.h Tcl:tclPlatDecls.h Tk:tk.h Tk:tkDecls.h \
      Tk:tkPlatDecls.h Tk:tkIntXlibDecls.h; do
    fw=${item%%:*} h=${item#*:}
    if [ -f "$root/System/Library/Frameworks/$fw.framework/Versions/Current/Headers/$h" ]; then
      ln -sf "../../System/Library/Frameworks/$fw.framework/Headers/$h" "$root/usr/include/$h"
    fi
  done
  # The framework headers of 10.7 and 10.8 are those of 10.6. The APIs
  # that a release removed (for example the NSL Manager in 10.7) are not
  # declared in that release and later (10.7 to 10.15).
  for n in 7 8 9 10 11 12 13 14 15; do
    [ "$minor" -ge "$n" ] || break
    python3 "$here/tools/removed-apis.py" "$root" "10.$n" "10.$((n - 1))"
  done
  # From 10.5 the Foundation headers use NSInteger, NSUInteger and
  # CGFloat, and their enumeration types are NSInteger or NSUInteger.
  case $release in
  10.[0-4]) ;;
  *) python3 "$here/tools/foundation-types.py" "$root" ;;
  esac
  # Mac OS X 10.6 and later have x86_64 libraries for all frameworks.
  # Their headers get the LP64 types (NSInteger is long, CGFloat is
  # double, and others). The i386 types do not change.
  case $release in
  10.[0-5]) ;;
  *) python3 "$here/tools/lp64-headers.py" "$root" "$release" ;;
  esac
  # The licenses go with the sysroot.
  lic=$root/usr/share/licenses/macosx-sdk
  mkdir -p "$lic"
  cp "$here/LICENSE" "$here/NOTICE.md" "$here"/LICENSES/*.txt "$lic/"
  cp -R "$here/LICENSES/libraries" "$lic/"
  echo "built $root"
done
