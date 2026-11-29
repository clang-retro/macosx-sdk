# What the Mac OS X SDK is made of

Every file of the Mac OS X SDK can be passed on freely. It has no
binaries and no closed-source headers from Apple.

| Part | Where it is | From | License |
| --- | --- | --- | --- |
| Stub libraries | `usr/lib/`, `System/Library/Frameworks/*/` | Made by `tools/make-stubs.py` from the names and versions in `exports/` | AGPL-3.0-only (`LICENSE`) |
| Start files | `usr/lib/crt1.o`, `dylib1.o`, `bundle1.o` and the `.10.5.o` files | `crt/`, written for this SDK | AGPL-3.0-only (`LICENSE`) |
| Foundation headers | `System/Library/Frameworks/Foundation.framework/Headers/` | Written for this SDK from the published interface | Apache-2.0 WITH LLVM-exception (`LICENSES/LICENSE-Apache-2.0-WITH-LLVM-exception.txt`) |
| AppKit, Cocoa, ApplicationServices (`ApplicationServices.h`, CoreGraphics), Carbon (`Carbon.h`) and GLUT headers | `System/Library/Frameworks/{AppKit,Cocoa,ApplicationServices,Carbon,GLUT}.framework/` | Written for this SDK from the published interfaces | Apache-2.0 WITH LLVM-exception (`LICENSES/LICENSE-Apache-2.0-WITH-LLVM-exception.txt`) |
| OpenGL headers `OpenGL.h`, CGL headers, `glu.h`, `gliContext.h` | `System/Library/Frameworks/OpenGL.framework/Headers/` | Written for this SDK (`glu.h` from clang-retro/mac-sdk) | Apache-2.0 WITH LLVM-exception (`LICENSES/LICENSE-Apache-2.0-WITH-LLVM-exception.txt`) |
| OpenGL headers `gl.h`, `glext.h`, `gliDispatch.h` | `System/Library/Frameworks/OpenGL.framework/Headers/` | Made by `tools/gen-gl.py` from the Khronos OpenGL API registry (`gl.xml`) | Apache-2.0 (`LICENSES/Apache-2.0.txt`) |
| vecLib and Accelerate headers (other than `clapack.h`) | `System/Library/Frameworks/vecLib.framework/Headers/`, `System/Library/Frameworks/Accelerate.framework/` | Written for this SDK (`cblas.h` from the CBLAS interface of the BLAS Technical Forum standard) | Apache-2.0 WITH LLVM-exception (`LICENSES/LICENSE-Apache-2.0-WITH-LLVM-exception.txt`) |
| OpenAL, CoreMIDI, CoreAudio, AudioUnit and AudioToolbox headers | `System/Library/Frameworks/{OpenAL,CoreMIDI,CoreAudio,AudioUnit,AudioToolbox}.framework/Headers/` | Written for this SDK from the OpenAL 1.1 specification and the published CoreMIDI, Core Audio, Audio Unit and Audio Toolbox documentation | Apache-2.0 WITH LLVM-exception (`LICENSES/LICENSE-Apache-2.0-WITH-LLVM-exception.txt`) |
| Tcl and Tk headers | `System/Library/Frameworks/{Tcl,Tk}.framework/Headers/` | Tcl and Tk 8.4.7 source releases, without change | The Tcl/Tk license, BSD-style (`LICENSES/libraries/tcl.txt`, `LICENSES/libraries/tk.txt`); the `X11` headers also keep the notices of Digital Equipment Corporation and MIT in each file |
| `clapack.h` of vecLib | `System/Library/Frameworks/vecLib.framework/Headers/` | Made by `tools/gen-clapack.py` from `clapack.h` of CLAPACK 3.2.1 (netlib) | LAPACK license, modified BSD (`LICENSES/LAPACK.txt`) |
| C library, kernel, Mach and Objective-C headers | `usr/include/` | Darwin open source projects of Mac OS X 10.4 | Apple Public Source License 1.1 or 2.0 (`LICENSES/`), and BSD licenses (in each file) |
| Mach interface headers | `usr/include/mach/`, `usr/include/servers/` | Made by MIG from the `.defs` files of Darwin | Apple Public Source License 2.0 (`LICENSES/`) |
| IOKit, DiskArbitration, SystemConfiguration, Security, CFNetwork, DirectoryService and CarbonCore base headers | `System/Library/Frameworks/` | Darwin open source projects of Mac OS X 10.4 (`headers/frameworks.manifest`) | Apple Public Source License 1.1 or 2.0 (`LICENSES/`), and the BSD-style licenses in some files |
| `CoreServices.h`, `usr/include/CarbonCore/MacTypes.h` | `System/Library/Frameworks/CoreServices.framework/Headers/`, `usr/include/CarbonCore/` | Written for this SDK | Apache-2.0 WITH LLVM-exception (`LICENSES/LICENSE-Apache-2.0-WITH-LLVM-exception.txt`) |
| Headers of the `/usr/lib` libraries (zlib, bzip2, libiconv, libxml2, libxslt, OpenSSL, curl, ncurses, libedit, libpcap, PAM, tidy, iODBC, CUPS, BSM, SQLite) | `usr/include/` | The Darwin open source projects of Mac OS X 10.4 and SQLite 3.1.3, made by `tools/install-libheaders.py` | The license of each project, in each file: zlib, bzip2 and BSD licenses, LGPL-2.0 or later (libiconv, CUPS), MIT (libxml2, libxslt, curl, ncurses), OpenSSL and SSLeay, BSD or GPL (PAM), W3C (tidy), LGPL or BSD (iODBC), APSL (BSM), public domain (SQLite). The license texts that the files refer to are in `LICENSES/libraries/` |
| CarbonCore and OSServices headers (other than the Darwin ones); ATS, ColorSync, QD, AE, LaunchServices, HIServices, PrintCore and SpeechSynthesis headers; HIToolbox and NavigationServices headers | `System/Library/Frameworks/CoreServices.framework/Frameworks/{CarbonCore,OSServices}.framework/Headers/`, `System/Library/Frameworks/ApplicationServices.framework/Frameworks/{ATS,ColorSync,QD,AE,LaunchServices,HIServices,PrintCore,SpeechSynthesis}.framework/Headers/`, `System/Library/Frameworks/Carbon.framework/Frameworks/{HIToolbox,NavigationServices}.framework/Headers/` | Made by `tools/gen-carbon.py` from `headers/carbon/`: the Toolbox definitions of Multiversal Interfaces (through clang-retro/mac-sdk) and definitions written for this SDK | MIT (`LICENSES/COPYING.multiversal`) AND Apache-2.0 WITH LLVM-exception; the headers made only from our definitions are Apache-2.0 WITH LLVM-exception |
| CoreFoundation headers | `System/Library/Frameworks/CoreFoundation.framework/Headers/` | CF-368.28 of Darwin | Apple Public Source License 2.0 (`LICENSES/`) |

Each Darwin header keeps its copyright and license notice. A header that
we changed starts with a notice that gives the change and its date.

The Darwin sources are at <https://github.com/apple-oss-distributions>.
`headers/sources` gives the project and tag of each one.
