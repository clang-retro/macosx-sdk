# What the Mac OS X SDK is made of

Every file of the Mac OS X SDK can be passed on freely. It has no
binaries and no closed-source headers from Apple.

| Part | Where it is | From | License |
| --- | --- | --- | --- |
| Stub libraries | `usr/lib/`, `System/Library/Frameworks/*/` | Made by `tools/make-stubs.py` from the names and versions in `exports/` | AGPL-3.0-only (`LICENSE`) |
| Start files | `usr/lib/crt1.o`, `dylib1.o`, `bundle1.o` and the `.10.5.o` files | `crt/`, written for this SDK | AGPL-3.0-only (`LICENSE`) |
| Foundation headers | `System/Library/Frameworks/Foundation.framework/Headers/` | Written for this SDK from the published interface | Apache-2.0 WITH LLVM-exception (`LICENSES/LICENSE-Apache-2.0-WITH-LLVM-exception.txt`) |
| AppKit, Cocoa, ApplicationServices (CoreGraphics, HIServices) and GLUT headers | `System/Library/Frameworks/{AppKit,Cocoa,ApplicationServices,GLUT}.framework/` | Written for this SDK from the published interfaces | Apache-2.0 WITH LLVM-exception (`LICENSES/LICENSE-Apache-2.0-WITH-LLVM-exception.txt`) |
| OpenGL headers `OpenGL.h`, CGL headers, `glu.h`, `gliContext.h` | `System/Library/Frameworks/OpenGL.framework/Headers/` | Written for this SDK (`glu.h` from clang-retro/mac-sdk) | Apache-2.0 WITH LLVM-exception (`LICENSES/LICENSE-Apache-2.0-WITH-LLVM-exception.txt`) |
| OpenGL headers `gl.h`, `glext.h`, `gliDispatch.h` | `System/Library/Frameworks/OpenGL.framework/Headers/` | Made by `tools/gen-gl.py` from the Khronos OpenGL API registry (`gl.xml`) | Apache-2.0 (`LICENSES/Apache-2.0.txt`) |
| C library, kernel, Mach and Objective-C headers | `usr/include/` | Darwin open source projects of Mac OS X 10.4 | Apple Public Source License 1.1 or 2.0 (`LICENSES/`), and BSD licenses (in each file) |
| Mach interface headers | `usr/include/mach/`, `usr/include/servers/` | Made by MIG from the `.defs` files of Darwin | Apple Public Source License 2.0 (`LICENSES/`) |
| IOKit, DiskArbitration, SystemConfiguration, Security, CFNetwork, DirectoryService and CarbonCore base headers | `System/Library/Frameworks/` | Darwin open source projects of Mac OS X 10.4 (`headers/frameworks.manifest`) | Apple Public Source License 1.1 or 2.0 (`LICENSES/`), and the BSD-style licenses in some files |
| `CoreServices.h`, `usr/include/CarbonCore/MacTypes.h` | `System/Library/Frameworks/CoreServices.framework/Headers/`, `usr/include/CarbonCore/` | Written for this SDK | Apache-2.0 WITH LLVM-exception (`LICENSES/LICENSE-Apache-2.0-WITH-LLVM-exception.txt`) |
| CoreFoundation headers | `System/Library/Frameworks/CoreFoundation.framework/Headers/` | CF-368.28 of Darwin | Apple Public Source License 2.0 (`LICENSES/`) |

Each Darwin header keeps its copyright and license notice. A header that
we changed starts with a notice that gives the change and its date.

The Darwin sources are at <https://github.com/apple-oss-distributions>.
`headers/sources` gives the project and tag of each one.
