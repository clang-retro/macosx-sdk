# The export files

`exports/RELEASE/ARCH.exports` holds the interface of each library of
one release for one processor. `exports/RELEASE/links` holds the
symbolic links of `usr/lib` and of the frameworks.

## Format

Each library has one block:

    library /usr/lib/libSystem.B.dylib
    current-version 88.0.0
    compatibility-version 1.0.0
    twolevel yes
    sub-library libmathCommon
    reexport /usr/lib/system/libmathCommon.A.dylib
    T _printf
    D _environ
    end

| Line | Meaning |
|------|---------|
| `library` | The install name of the library. |
| `note` | How the block was made, when it was not read from the release. |
| `current-version`, `compatibility-version` | The versions of the library. |
| `twolevel` | `yes` when the library uses the two-level namespace. |
| `umbrella` | The umbrella framework of the library (LC_SUB_FRAMEWORK). |
| `sub-umbrella`, `sub-library` | The libraries that this umbrella exports (LC_SUB_UMBRELLA, LC_SUB_LIBRARY). |
| `client` | A library that can link with this library (LC_SUB_CLIENT). |
| `reexport` | A library whose symbols this library exports through the umbrella rules. |
| `reexport-command` | A library that this library exports with LC_REEXPORT_DYLIB (10.5). |
| `T`, `D`, `A`, `W` | An exported symbol: code, data, absolute, or weak definition. |

The files hold only names and version numbers. They hold no code and
no data from the libraries.

## Where the data comes from

`tools/extract-exports.py ROOT OUTDIR` reads the libraries of an
installed system or of install media and writes the files. The data of
the releases came from these sources:

| Release | Source |
|---------|--------|
| 10.0 | An installed system (10.0, build 4K78). |
| 10.1 to 10.3 | The install CDs: the base system at the root of the CD and the Essentials and BSD packages. |
| 10.4 | An installed system (10.4, PowerPC). |
| 10.5 | An installed system (10.5.4, PowerPC and Intel). |
| 10.6 | The install DVD (10.6, build 10A432): the BaseSystem, Essentials, BSD and Automator packages. Only the Intel files (i386 and x86_64) are kept, because 10.6 does not run on PowerPC. |
| 10.7 | The install image (10.7, build 11A511): the BaseSystemBinaries, Essentials, BSD and Automator packages (i386 and x86_64). |
| 10.8 | The install image (10.8.5, build 12F45): the BaseSystemBinaries, Essentials, AdditionalEssentials and BSD packages (i386 and x86_64). The private frameworks IMCore, IMAP and CoreMessage, which InstantMessage and Message re-export, came from the same packages. |
| 10.9 | The install image (10.9.5, build 13F34): the Essentials, BaseSystemBinaries, AdditionalEssentials and BSD packages (i386 and x86_64), and IMCore, which InstantMessage re-exports. |
| 10.10 | The install image (10.10.5, build 14F27): the same packages, and the private frameworks GameCenterFoundation, GameCenterUI, IMCore and UIFoundation, which public frameworks re-export. |
| 10.11 | The install image (10.11.6, build 15G31): the Essentials package, and ContactsPersistence, GameCenter, Network and UIFoundation. |
| 10.12 | The install image (10.12.6, build 16G29): the Essentials package, and the same four private frameworks. |
| 10.13 | The install image (10.13.6, build 17G66): the Core package, and the same four private frameworks and ktrace. |
| 10.14 | The install image (10.14, `InstallESD.dmg` of the Mojave installer): the Core package. Only `x86_64.exports` and `links` are kept (10.14 has no i386 libraries), with AddressBookCore, ContactsPersistence, UIFoundation, GameCenter, GameCenterFoundation, GameCenterUI and ktrace, which public frameworks re-export. The 10.14 and macOS 11 sysroots use them (refer to [macOS 11](macos11.md)). |
| 10.15 | The install image (10.15.7, `InstallESD.dmg` of the Catalina installer): the Core package, read as for 10.14. Only `x86_64.exports` and `links` are kept, with the private libraries that public frameworks re-export. SafariServices is not in the Core package; its block comes from the text stub of the 10.15.6 SDK. Refer to [macOS 10.15](release-10.15.md). |

Later, the libraries that public frameworks re-export were added from
the same packages: `libAVFAudio.dylib` of AVFoundation (10.9 to 10.11),
IMFoundation (10.9 and 10.10), and GameCenterFoundation and
GameCenterUI (10.11 to 10.13), which GameKit re-exports through
GameCenter.

## Reading the install image of 10.14

The install image of 10.14 is a UDIF disk image with an HFS+ volume.
The packages in it are xar files with a pbzx payload. Two scripts read
them with Python 3 only. They do not need `hdiutil`, `7z` or `xar`:

- `tools/dmgfs.py IMAGE ls PATH` lists a folder of the image.
- `tools/pkgstep.py IMAGE PKGPATH OUT SECONDS PREFIX...` unpacks the
  Mach-O files, links and folders of the payload whose paths start with
  a PREFIX. It stops after SECONDS and saves its state in `OUT.state`
  and `OUT.buf`. Run it again until it prints `done`. Use it on a host
  that stops long processes.

Do these steps:

    I=".../Install macOS Mojave.app/Contents/SharedSupport/InstallESD.dmg"
    tools/pkgstep.py "$I" /Packages/Core.pkg root-10.14 600 System/Library/Frameworks/ usr/lib/
    tools/extract-exports.py root-10.14 out
    mkdir -p exports/10.14
    cp out/x86_64.exports out/links exports/10.14/

The Core package of 10.14 has 1239 Mach-O files in these folders.

The extraction did not find the libraries that vecLib.framework of
10.3 and 10.4 loads. The load commands were read on a 10.4 system, and
the `reexport` lines of vecLib were added by hand. The `note` line of
the block says so.

`tools/derive-exports.py` completes the files:

- `fill PREV CUR NEXT` adds to a release a library that the previous
  and the next release have, when the install media of the release do
  not have it. The library gets the interface of the previous release.
- `intersect` makes `10.4/i386.exports`. We have no Intel 10.4 system,
  so a library gets the versions and the symbols of 10.4 for PowerPC,
  but only the symbols that 10.5 for Intel also has. This can leave out
  a symbol that only Intel 10.4 had. It does not add a symbol that 10.4
  did not have. `INTEL_ONLY_10_4` in the script lists the Intel-only
  symbols that the Darwin source of 10.4 shows (for example
  `objc_msgSend_fpret` in objc4-274, and the C99 complex helpers
  `__mulsc3` to `__divxc3` and the x87 `long double` conversions of
  `libgcc_s.1.dylib`, from GCC 4.0.1 on Intel 10.4). The script adds them. Some symbols moved to another library in 10.5 (for
  example from Foundation to CoreFoundation). The 10.5 library that had
  the symbol on 10.4 marks it with `$ld$add$os10.4$`, so the 10.4 library
  keeps it. Core Video moved from QuartzCore to a framework of its own in
10.5, and 10.5 does not mark its symbols. `MOVED_IN_10_5` in the script
names the 10.5 library of these symbols, so QuartzCore of 10.4 keeps
them. 10.5 put the symbols of DiscRecordingEngine and
DiscRecordingContent into DiscRecording. `MERGED_IN_10_5` names the
10.5 library of these frameworks, so that 10.4 keeps them. Some libraries moved or got a new name in 10.5 (AE and
  LaunchServices moved from ApplicationServices to CoreServices, and
  `libcurl.3` became `libcurl.4`). When the install name of a 10.4
  library is not in 10.5, the script uses the 10.5 library with the same
  framework name or library base name, if there is only one.

- `private PREV CUR` adds the private libraries that a library of CUR
  re-exports. The extraction reads only the public libraries. In 10.7,
  InstantMessage re-exports IMCore, which moved from `Frameworks` to
  `PrivateFrameworks`. The IMCore block gets the symbols that
  InstantMessage marks with `$ld$add$os10.N$` (IMService and the
  IMPerson keys) and that IMCore of 10.6 exports, with the versions of
  10.6. The `note` line of the block says so.

To make the files again:

    for v in 10.0 10.1 10.2 10.3 10.4 10.5 10.6 10.7 10.8; do
      tools/extract-exports.py /path/to/root-$v exports/$v
    done
    cd exports
    for t in "10.0 10.1 10.2" "10.1 10.2 10.3" "10.2 10.3 10.4" "10.3 10.4 10.5"; do
      set -- $t
      ../tools/derive-exports.py fill $1/ppc.exports $2/ppc.exports $3/ppc.exports
    done
    ../tools/derive-exports.py intersect 10.4/ppc.exports 10.5/i386.exports 10.4/i386.exports
    for a in i386 x86_64; do
      ../tools/derive-exports.py private 10.6/$a.exports 10.7/$a.exports
    done
    rm 10.6/ppc.exports

The script leaves out the libraries of Java, PHP and Apache.
