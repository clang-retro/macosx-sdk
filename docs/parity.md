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
    CLANG=path/to/clang python3 tools/parity.py --private libsqlite3
    CLANG=path/to/clang python3 tools/parity.py --update docs/parity.md

The libraries also export private names that Apple's SDK does not
declare. Thus the "Parity" column (all exported names) cannot get to
100% for each framework. The script removes the known private names
(see [Private names](#private-names)) and gives the result in the
"Public parity" column. The "Private" column gives the number of names
that it removed. `--missing` prints only the public names that no
header declares. `--private` prints the names that it removed, with the
reason for each. Without a framework name, `--private` prints the names
of all frameworks and libraries.

The target is that the headers declare all of the documented interface.
The CI job writes the table to the summary of each run.

## Private names

`PRIVATE` in `tools/parity.py` is a table of name patterns. Each pattern
applies to some frameworks or libraries and to C names or to
Objective-C classes. These rules apply to all patterns:

- A name that a header declares is never private. The patterns remove
  only exported names that no header declares. `--private` also lists
  the declared names that match a pattern ("kept").
- We add a pattern only after we examine the exported names that it
  matches in `exports/` for all releases. The pattern must match only
  private names. If a pattern also matches a public name, make it
  narrower or limit it to fewer frameworks.
- C names with a leading underscore (symbols that start with `__`) are
  not counted at all.

| Framework or library | Pattern | Kind | Reason |
| --- | --- | --- | --- |
| All | `^_` | class | A leading underscore marks a private class. |
| All | `^NSCF` | class | Toll-free bridged CoreFoundation classes (`NSCFString`). Programs use the public `NS` classes. |
| All | `Private$` | class | Classes that hold the private state of a public class (`OSAScriptPrivate`). |
| ApplicationServices | `^CGS[A-Z]` | C | Private interface of the window server (CoreGraphics Services). The capital letter after `CGS` keeps public names such as `CGShadingCreateAxial` and `CGSizeZero`. |
| ApplicationServices | `^CPS[A-Z]` | C | Private interface of the process manager (CoreProcesses). |
| ApplicationServices | `^(FO\|LLC\|OFA)[A-Z]` | C | Private font object, line layout and font access layers of ATS. |
| Accelerate, vecLib | alias | C | Other spellings of a declared BLAS, LAPACK or vForce name, for Fortran programs: `DGESV`, `DGESV_` and `dgesv` for `dgesv_`, and `vvsqrtf_` for `vvsqrtf`. A name is an alias when no header declares it, and when it is the same as a declared name in lower case without trailing underscores. |
| QuickTime | `^(WF\|Warhol\|QTVU\|Dbg)[A-Z]` | C | Private file, alias, visual unit and debug layers of QuickTime. |
| QuickTime | `_priv$` | C | Private variants of other QuickTime functions. Only QuickTime, because Kerberos has the public `krb5_mk_priv`. |
| Tcl, libtcl8 | `^Tcl[A-Za-z]` | C | Internal functions of Tcl (`tclInt.h`, `tclIntDecls.h`, `tclIntPlatDecls.h`). The public names start with `Tcl_`. |
| Tcl, libtcl8 | `^Tcl_\w+ObjCmd$` | C | Procedures of the built-in Tcl commands (`tclInt.h`). |
| Tcl, libtcl8 | `^tclp?[A-Z]`, but not `tclStubsPtr` and `tclPlatStubsPtr` | C | Internal variables of Tcl: object types, stub tables and others. |
| Tk | `^Tk[A-Za-z]` | C | Internal functions of Tk (`tkInt.h`, `tkIntDecls.h`, `tkIntPlatDecls.h`). The public names start with `Tk_`. |
| Tk | `^Tk_\w+Cmd$` | C | Procedures of the built-in Tk commands (`tkInt.h`). |
| Tk | `^tkp?[A-Z]`, but not `tkStubsPtr`, `tkPlatStubsPtr` and `tkIntXlibStubsPtr` | C | Internal variables of Tk: object types, stub tables and others. |
| Tk | `ToAscii$`, `printPoint`, `printRect`, `printRegion`, `printWindowTitle`, `classicEventNames`, `msgNames` | C | Debug helpers of Tk for Mac OS X. |
| libcurl | `^(Curl_\|curlx_)` | C | Internal functions of curl. The public names start with `curl_`. |
| libcurl | `curl_jmpenv`, `curl_memdebug` | C | Internal state of the name resolver and of the memory debugger. |
| libpcap | `^gen_` | C | Code generator of the filter compiler (`gencode.h`). |
| libpcap | `^pcap__`, `pcap_lex`, `pcap_parse` and the other lex and yacc names | C | Scanner and parser of the filter compiler. lex and yacc make them with the prefix `pcap_`. |
| libpcap | `bpf_error`, `bpf_optimize`, `blocks`, `edges` and 15 other names | C | Internal functions and variables of the filter compiler and optimizer. |
| libpcap | `pcap_read`, `pcap_add_if` and 9 other names | C | Internal functions of libpcap (`pcap-int.h`). |
| libsqlite3 | names that do not start with `sqlite3_` | C | Internal functions of SQLite (`sqlite3Btree...`, `sqlite3Vdbe...`, `sqlite3pager_...`). The public names start with `sqlite3_`. |
| libsqlite3 | `sqlite3_btree_trace`, `sqlite3_malloc_failed` and 4 other counters | C | Test and trace counters of SQLite (`sqliteInt.h`). |
| libssl | `^(ssl\|ssl2\|ssl3\|ssl23\|tls1\|sslv2\|sslv3\|sslv23\|tlsv1)_` | C | Internal functions of OpenSSL (`ssl_locl.h`). The public names start with `SSL_`. |
| libssl | `SSL_version_str`, `SSL23_version_str` | C | Version strings of the protocol modules (`ssl_locl.h`). |

`libtcl8` (`/usr/lib/libtcl8.3.dylib`, Mac OS X 10.0 to 10.4) is Tcl
8.3. It is not the same library as Tcl.framework (Tcl 8.4), but its
public interface is a part of the Tcl 8.4 interface. Thus the script
measures it with the headers of Tcl.framework. The two libraries have
760 names in common. The 36 names that only Tcl 8.3 exports are
internal. Mac OS X 10.0 to 10.2 have `libtcl8.3` but no Tcl.framework.
Thus the sysroots of these releases have no Tcl headers.

The script measures Tcl with `MAC_OSX_TCL` and Tk with `MAC_OSX_TCL`
and `MAC_OSX_TK`, as the Tcl and Tk builds for Mac OS X do. For Tk, it
also includes `tkIntXlibDecls.h` and `tkMacOSX.h`.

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
| Tcl, Tk | Tcl and Tk 8.4.7 (BSD-style license); `tkMacOSX.h` written | Done |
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
| QuartzCore, Quartz (PDFKit, QuartzComposer), CoreData | Written | Done (no ImageKit, QuartzFilters or QCCompositionLayer) |
| Accelerate, vecLib, vImage | Written (BLAS from the CBLAS standard); LAPACK made from CLAPACK | Yes (the other exports are Fortran aliases and private names) |
| WebKit | Written | Done (no npapi or npruntime) |
| The other Cocoa frameworks (AddressBook, Automator, DiscRecording, DVDPlayback, ExceptionHandling, IOBluetooth, InstantMessage, Message, OSAKit, PreferencePanes, SyncServices, XgridFoundation and others) | Written | Done |
| Kernel.framework | Darwin (xnu, IOKit families) | Done for 10.4 (xnu-792.25.20); no 10.5 headers |

## Coverage of 10.4 (PowerPC)

<!-- parity table start -->
| Framework or library | Headers | Exported | Declared | Parity | Private | Public parity |
| --- | --- | ---: | ---: | ---: | ---: | ---: |
| Accelerate.framework | yes | 7075 | 2566 | 36% | 4500 | 99% |
| AddressBook.framework | yes | 363 | 185 | 50% | 0 | 50% |
| AGL.framework | yes | 71 | 42 | 59% | 0 | 59% |
| AppKit.framework | yes | 2477 | 1475 | 59% | 126 | 62% |
| AppKitScripting.framework | no | 2 | 0 | 0% | 0 | 0% |
| AppleScriptKit.framework | yes | 120 | 2 | 1% | 0 | 1% |
| AppleShareClient.framework | no | 14 | 0 | 0% | 0 | 0% |
| AppleShareClientCore.framework | no | 44 | 0 | 0% | 0 | 0% |
| AppleTalk.framework | no | 104 | 0 | 0% | 0 | 0% |
| ApplicationServices.framework | yes | 7247 | 2774 | 38% | 1155 | 45% |
| AudioToolbox.framework | yes | 259 | 195 | 75% | 0 | 75% |
| AudioUnit.framework | yes | 35 | 30 | 85% | 0 | 85% |
| Automator.framework | yes | 83 | 3 | 3% | 0 | 3% |
| Carbon.framework | yes | 3516 | 2606 | 74% | 0 | 74% |
| Cocoa.framework | yes | 2 | 0 | 0% | 0 | 0% |
| CoreAudio.framework | yes | 54 | 40 | 74% | 0 | 74% |
| CoreAudioKit.framework | no | 1 | 0 | 0% | 0 | 0% |
| CoreData.framework | yes | 46 | 44 | 95% | 1 | 97% |
| CoreFoundation.framework | yes | 1046 | 865 | 82% | 0 | 82% |
| CoreMIDI.framework | yes | 127 | 113 | 88% | 0 | 88% |
| CoreMIDIServer.framework | yes | 128 | 124 | 96% | 0 | 96% |
| CoreServices.framework | yes | 3064 | 2033 | 66% | 0 | 66% |
| DirectoryService.framework | yes | 95 | 95 | 100% | 0 | 100% |
| DiscRecording.framework | yes | 867 | 694 | 80% | 0 | 80% |
| DiscRecordingUI.framework | yes | 28 | 25 | 89% | 0 | 89% |
| DiskArbitration.framework | yes | 131 | 78 | 59% | 0 | 59% |
| DrawSprocket.framework | no | 36 | 0 | 0% | 0 | 0% |
| DVComponentGlue.framework | no | 25 | 0 | 0% | 0 | 0% |
| DVDPlayback.framework | yes | 200 | 113 | 56% | 0 | 56% |
| ExceptionHandling.framework | yes | 5 | 5 | 100% | 0 | 100% |
| ForceFeedback.framework | no | 20 | 0 | 0% | 0 | 0% |
| Foundation.framework | yes | 984 | 581 | 59% | 76 | 63% |
| FWAUserLib.framework | no | 83 | 0 | 0% | 0 | 0% |
| GLUT.framework | yes | 189 | 126 | 66% | 0 | 66% |
| ICADevices.framework | no | 176 | 0 | 0% | 29 | 0% |
| InstallerPlugins.framework | no | 9 | 0 | 0% | 0 | 0% |
| InstantMessage.framework | yes | 150 | 23 | 15% | 0 | 15% |
| IOBluetooth.framework | yes | 1056 | 259 | 24% | 0 | 24% |
| IOBluetoothUI.framework | yes | 29 | 14 | 48% | 0 | 48% |
| IOKit.framework | yes | 601 | 306 | 50% | 0 | 50% |
| JavaEmbedding.framework | no | 26 | 0 | 0% | 0 | 0% |
| Kerberos.framework | yes | 588 | 513 | 87% | 0 | 87% |
| LDAP.framework | yes | 217 | 217 | 100% | 0 | 100% |
| Message.framework | yes | 406 | 6 | 1% | 9 | 1% |
| OpenAL.framework | yes | 77 | 75 | 97% | 0 | 97% |
| OpenGL.framework | yes | 1471 | 963 | 65% | 0 | 65% |
| OSAKit.framework | yes | 111 | 14 | 12% | 7 | 13% |
| PCSC.framework | yes | 149 | 60 | 40% | 0 | 40% |
| PreferencePanes.framework | yes | 86 | 3 | 3% | 1 | 3% |
| Python.framework | no | 909 | 0 | 0% | 0 | 0% |
| QTKit.framework | yes | 355 | 169 | 47% | 0 | 47% |
| Quartz.framework | yes | 353 | 64 | 18% | 0 | 18% |
| QuartzCore.framework | yes | 531 | 243 | 45% | 0 | 45% |
| QuickTime.framework | yes | 4457 | 2367 | 53% | 57 | 53% |
| ScreenSaver.framework | yes | 31 | 3 | 9% | 0 | 9% |
| Scripting.framework | no | 2 | 0 | 0% | 0 | 0% |
| Security.framework | yes | 1073 | 856 | 79% | 0 | 79% |
| SecurityFoundation.framework | no | 16 | 0 | 0% | 0 | 0% |
| SecurityInterface.framework | no | 22 | 0 | 0% | 0 | 0% |
| SyncServices.framework | yes | 440 | 32 | 7% | 0 | 7% |
| SystemConfiguration.framework | yes | 486 | 393 | 80% | 0 | 80% |
| Tcl.framework | yes | 970 | 501 | 51% | 441 | 94% |
| Tk.framework | yes | 924 | 376 | 40% | 520 | 93% |
| TWAIN.framework | no | 1 | 0 | 0% | 0 | 0% |
| vecLib.framework | yes | 1 | 0 | 0% | 0 | 0% |
| WebKit.framework | yes | 238 | 131 | 55% | 1 | 55% |
| XgridFoundation.framework | yes | 248 | 49 | 19% | 0 | 19% |
| libbsm | yes | 97 | 90 | 92% | 0 | 92% |
| libbz2 | yes | 35 | 24 | 68% | 0 | 68% |
| libcharset | yes | 3 | 2 | 66% | 0 | 66% |
| libcrypto | yes | 2681 | 2423 | 90% | 0 | 90% |
| libcups | yes | 147 | 146 | 99% | 0 | 99% |
| libcupsimage | yes | 48 | 6 | 12% | 0 | 12% |
| libcurl | yes | 213 | 46 | 21% | 167 | 100% |
| libedit | yes | 111 | 100 | 90% | 0 | 90% |
| libexslt | yes | 13 | 13 | 100% | 0 | 100% |
| libform | yes | 80 | 80 | 100% | 0 | 100% |
| libiconv | yes | 16 | 6 | 37% | 0 | 37% |
| libiodbc | yes | 150 | 149 | 99% | 0 | 99% |
| libiodbcinst | yes | 29 | 28 | 96% | 0 | 96% |
| libipsec | yes | 4 | 4 | 100% | 0 | 100% |
| libmenu | yes | 64 | 64 | 100% | 0 | 100% |
| libncurses | yes | 422 | 322 | 76% | 0 | 76% |
| libobjc | yes | 128 | 82 | 64% | 0 | 64% |
| libpam | yes | 39 | 35 | 89% | 0 | 89% |
| libpanel | yes | 15 | 15 | 100% | 0 | 100% |
| libpcap | yes | 140 | 54 | 38% | 84 | 96% |
| libresolv | yes | 176 | 110 | 62% | 0 | 62% |
| libsasl2 | yes | 60 | 44 | 73% | 0 | 73% |
| libsqlite3 | yes | 469 | 94 | 20% | 375 | 100% |
| libssl | yes | 326 | 195 | 59% | 130 | 99% |
| libSystem | yes | 2753 | 2174 | 78% | 0 | 78% |
| libtcl8 | yes | 795 | 418 | 52% | 350 | 93% |
| libtidy | yes | 312 | 291 | 93% | 0 | 93% |
| libxml2 | yes | 1564 | 1541 | 98% | 0 | 98% |
| libxslt | yes | 228 | 225 | 98% | 0 | 98% |
| libz | yes | 51 | 51 | 100% | 0 | 100% |
| **All** | | 55919 | 31283 | 55% | 8029 | 65% |
<!-- parity table end -->
