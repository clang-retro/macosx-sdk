# Parity with the Mac OS X 10.4 Universal SDK

The goal of this SDK is to replace Apple's `MacOSX10.4u.sdk` and the
SDKs of 10.0 to 10.5. A program that builds with Apple's SDK must build
with this SDK without changes.

The stub libraries already have the full interface of each public
framework and library of the system (`exports/`). Thus the work that
remains is the headers.

## How we measure parity

`tools/parity.py` reads the export file of a release. For each public
framework and library, it counts the C functions, the variables and the
Objective-C classes that the library exports. Then it preprocesses the
headers of the framework with clang and counts the exported names that
the headers declare.

    CLANG=path/to/clang python3 tools/parity.py
    CLANG=path/to/clang python3 tools/parity.py --missing Carbon
    CLANG=path/to/clang python3 tools/parity.py --update docs/parity.md

The libraries also export private names that Apple's SDK does not
declare. Thus 100% is not the target for each framework. The target is
that the headers declare all of the documented interface. The CI job
writes the table to the summary of each run.

## Where the headers come from

Every header must be free to pass on. We use these sources, in this
order:

1. The Darwin open source projects of the release (Apple Public Source
   License, BSD and other free licenses), from
   <https://github.com/apple-oss-distributions>.
2. Other free projects that Apple used: zlib, OpenSSL, libxml2, curl,
   ncurses, SQLite, Tcl and others, at the version of the release.
3. The Toolbox definitions of clang-retro/mac-sdk (MIT and
   Apache-2.0 WITH LLVM-exception), for the parts of Carbon that come
   from the classic Mac OS.
4. Headers that we write from the public documentation of Apple
   (Apache-2.0 WITH LLVM-exception).

We do not copy or adapt text from the headers of Apple's SDKs.

## Plan

| Framework or group | Source | State |
| --- | --- | --- |
| C library, kernel, Mach, Objective-C | Darwin | Done |
| CoreFoundation | Darwin (CF-368.28), written | Done |
| Foundation, AppKit, Cocoa | Written | Part: most AppKit classes and the Display PostScript functions, sizes checked on 10.4 and 10.5 |
| CoreGraphics, HIServices | Written | Part |
| OpenGL, GLUT | Khronos registry, written | Done for the exported calls |
| IOKit | Darwin (IOKitUser, IOKit families) | Done |
| DiskArbitration, SystemConfiguration | Darwin | Done |
| Security | Darwin (libsecurity projects) | Done |
| SecurityFoundation, SecurityInterface | Written | To do |
| CFNetwork | Darwin (CFNetwork-129) | Done |
| DirectoryService | Darwin | Done |
| LDAP, PCSC | Darwin | Done |
| Kerberos | Darwin | Done |
| OpenAL | Written (OpenAL 1.1 specification) | Done |
| Tcl, Tk | Tcl and Tk 8.4.7 (BSD-style license) | Done |
| Python | Python 2.3.5 and 2.5 (PSF license) | To do |
| `/usr/include` libraries (zlib, bzip2, iconv, libxml2, libxslt, OpenSSL, curl, ncurses, libedit, PAM, pcap, SQLite, tidy, iODBC, CUPS, BSM) | Darwin and free projects | Done |
| SASL, libresolv | Darwin and free projects | Done |
| CoreServices: CarbonCore, OSServices | mac-sdk definitions, written (`tools/gen-carbon.py`) | Part: CarbonCore done, OSServices part |
| CoreServices: Metadata, SearchKit, WebServicesCore, DictionaryServices | Written | Done (no LSSharedFileList or CSIdentity of 10.5) |
| ApplicationServices (AE, LaunchServices, ATS, ColorSync, QD, PrintCore, SpeechSynthesis, LangAnalysis, FindByContent) | mac-sdk definitions, written | Public interfaces mostly done; PMTemplate and some ticket functions to do |
| Carbon (HIToolbox, CommonPanels, Help, ImageCapture, Ink, NavigationServices, OpenScripting, Print, SecurityHI, SpeechRecognition, CarbonSound, HTMLRendering) | mac-sdk definitions, written | To do |
| CoreMIDI | Written | Done (no driver interface) |
| CoreAudio | Written | Done (no HAL plug-in interface) |
| AudioUnit | Written | Done (no Carbon view or v1 interface) |
| AudioToolbox | Written | Done (no audio file plug-in interface) |
| CoreMIDIServer | Written | Done (no driver UUIDs) |
| AGL | Written | Done |
| ScreenSaver, DrawSprocket, ForceFeedback | Written | To do |
| QuickTime, QTKit | mac-sdk definitions, written | Movie Toolbox, Image Compression Manager and components done; VR, media handlers, music and streaming done; QTKit done (10.4 and 10.5, with QTCapture) |
| QuartzCore, Quartz (PDFKit, QuartzComposer), CoreData | Written | Core Video, Core Image and Core Animation done; Quartz and CoreData to do |
| Accelerate, vecLib, vImage | Written (BLAS from the CBLAS standard); LAPACK made from CLAPACK | Yes (the other exports are Fortran aliases and private names) |
| WebKit | WebKit open source (BSD) | To do |
| The other Cocoa frameworks (AddressBook, Automator, DiscRecording, DVDPlayback, ExceptionHandling, IOBluetooth, InstantMessage, Message, OSAKit, PreferencePanes, SyncServices, XgridFoundation and others) | Written | AddressBook, DiscRecording, DVDPlayback, IOBluetooth and PreferencePanes done; the others to do |
| Kernel.framework | Darwin (xnu, IOKit families) | To do |

## Coverage of 10.4 (PowerPC)

<!-- parity table start -->
| Framework or library | Headers | Exported | Declared | Parity |
| --- | --- | ---: | ---: | ---: |
| Accelerate.framework | yes | 7075 | 2566 | 36% |
| AddressBook.framework | yes | 363 | 185 | 50% |
| AGL.framework | yes | 71 | 42 | 59% |
| AppKit.framework | yes | 2477 | 1475 | 59% |
| AppKitScripting.framework | no | 2 | 0 | 0% |
| AppleScriptKit.framework | no | 120 | 0 | 0% |
| AppleShareClient.framework | no | 14 | 0 | 0% |
| AppleShareClientCore.framework | no | 44 | 0 | 0% |
| AppleTalk.framework | no | 104 | 0 | 0% |
| ApplicationServices.framework | yes | 7247 | 2774 | 38% |
| AudioToolbox.framework | yes | 259 | 195 | 75% |
| AudioUnit.framework | yes | 35 | 30 | 85% |
| Automator.framework | no | 83 | 0 | 0% |
| Carbon.framework | yes | 3516 | 2467 | 70% |
| Cocoa.framework | yes | 2 | 0 | 0% |
| CoreAudio.framework | yes | 54 | 40 | 74% |
| CoreAudioKit.framework | no | 1 | 0 | 0% |
| CoreData.framework | no | 46 | 0 | 0% |
| CoreFoundation.framework | yes | 1046 | 865 | 82% |
| CoreMIDI.framework | yes | 127 | 113 | 88% |
| CoreMIDIServer.framework | yes | 128 | 124 | 96% |
| CoreServices.framework | yes | 3064 | 2033 | 66% |
| DirectoryService.framework | yes | 95 | 95 | 100% |
| DiscRecording.framework | yes | 867 | 694 | 80% |
| DiscRecordingUI.framework | yes | 28 | 25 | 89% |
| DiskArbitration.framework | yes | 131 | 78 | 59% |
| DrawSprocket.framework | no | 36 | 0 | 0% |
| DVComponentGlue.framework | no | 25 | 0 | 0% |
| DVDPlayback.framework | yes | 200 | 113 | 56% |
| ExceptionHandling.framework | no | 5 | 0 | 0% |
| ForceFeedback.framework | no | 20 | 0 | 0% |
| Foundation.framework | yes | 984 | 581 | 59% |
| FWAUserLib.framework | no | 83 | 0 | 0% |
| GLUT.framework | yes | 189 | 126 | 66% |
| ICADevices.framework | no | 176 | 0 | 0% |
| InstallerPlugins.framework | no | 9 | 0 | 0% |
| InstantMessage.framework | no | 150 | 0 | 0% |
| IOBluetooth.framework | yes | 1056 | 259 | 24% |
| IOBluetoothUI.framework | yes | 29 | 14 | 48% |
| IOKit.framework | yes | 601 | 205 | 34% |
| JavaEmbedding.framework | no | 26 | 0 | 0% |
| Kerberos.framework | yes | 588 | 513 | 87% |
| LDAP.framework | yes | 217 | 217 | 100% |
| Message.framework | no | 406 | 0 | 0% |
| OpenAL.framework | yes | 77 | 75 | 97% |
| OpenGL.framework | yes | 1471 | 963 | 65% |
| OSAKit.framework | no | 111 | 0 | 0% |
| PCSC.framework | yes | 149 | 60 | 40% |
| PreferencePanes.framework | yes | 86 | 3 | 3% |
| Python.framework | no | 909 | 0 | 0% |
| QTKit.framework | yes | 355 | 169 | 47% |
| Quartz.framework | no | 353 | 0 | 0% |
| QuartzCore.framework | yes | 531 | 243 | 45% |
| QuickTime.framework | yes | 4457 | 2342 | 52% |
| ScreenSaver.framework | no | 31 | 0 | 0% |
| Scripting.framework | no | 2 | 0 | 0% |
| Security.framework | yes | 1073 | 691 | 64% |
| SecurityFoundation.framework | no | 16 | 0 | 0% |
| SecurityInterface.framework | no | 22 | 0 | 0% |
| SyncServices.framework | no | 440 | 0 | 0% |
| SystemConfiguration.framework | yes | 486 | 393 | 80% |
| Tcl.framework | yes | 970 | 499 | 51% |
| Tk.framework | yes | 924 | 364 | 39% |
| TWAIN.framework | no | 1 | 0 | 0% |
| vecLib.framework | yes | 1 | 0 | 0% |
| WebKit.framework | no | 238 | 0 | 0% |
| XgridFoundation.framework | no | 248 | 0 | 0% |
| libbsm | yes | 97 | 90 | 92% |
| libbz2 | yes | 35 | 24 | 68% |
| libcharset | yes | 3 | 2 | 66% |
| libcrypto | yes | 2681 | 2423 | 90% |
| libcups | yes | 147 | 146 | 99% |
| libcupsimage | yes | 48 | 6 | 12% |
| libcurl | yes | 213 | 46 | 21% |
| libedit | yes | 111 | 100 | 90% |
| libexslt | yes | 13 | 13 | 100% |
| libform | yes | 80 | 80 | 100% |
| libiconv | yes | 16 | 6 | 37% |
| libiodbc | yes | 150 | 149 | 99% |
| libiodbcinst | yes | 29 | 28 | 96% |
| libipsec | yes | 4 | 4 | 100% |
| libmenu | yes | 64 | 64 | 100% |
| libncurses | yes | 422 | 322 | 76% |
| libobjc | yes | 128 | 82 | 64% |
| libpam | yes | 39 | 35 | 89% |
| libpanel | yes | 15 | 15 | 100% |
| libpcap | yes | 140 | 54 | 38% |
| libresolv | yes | 176 | 110 | 62% |
| libsasl2 | yes | 60 | 44 | 73% |
| libsqlite3 | yes | 469 | 94 | 20% |
| libssl | yes | 326 | 195 | 59% |
| libSystem | yes | 2753 | 2122 | 77% |
| libtcl8 | no | 795 | 0 | 0% |
| libtidy | yes | 312 | 291 | 93% |
| libxml2 | yes | 1564 | 1541 | 98% |
| libxslt | yes | 228 | 225 | 98% |
| libz | yes | 51 | 51 | 100% |
| **All** | | 55919 | 29993 | 53% |
<!-- parity table end -->
