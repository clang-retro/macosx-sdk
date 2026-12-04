# The Carbon headers

The Carbon interface of Mac OS X comes from the Toolbox of the classic
Mac OS. This SDK makes its Carbon headers from definition files, not
from Apple's headers. This page tells how.

## Where the definitions come from

The definitions are in `headers/carbon/FRAMEWORK/HEADER*.yaml`. Each
header can have two files:

- `HEADER.yaml` comes from the Toolbox definitions of clang-retro/mac-sdk
  (`defs/*.yaml`). Those definitions come from Multiversal Interfaces
  (MIT license, `LICENSES/COPYING.multiversal`).
  `tools/import-carbon-defs.py` made these files one time. Then we
  changed them by hand for Mac OS X. The git log has the changes.
- `HEADER.own.yaml` holds the definitions that we wrote from the
  published documentation of the interface (Apache-2.0 WITH
  LLVM-exception). We do not copy text from Apple's headers.

The import does these steps:

1. It removes the items for the classic Mac OS only: low-memory globals,
   trap dispatchers, verbatim text and the items for Executor.
2. It removes the 68k data of each function: the traps, the registers
   and the trap bits (a trap bit is not an argument).
3. It keeps a function only if a framework exports it in a release from
   10.0 to 10.5 (`exports/`).
4. It removes the names that the Darwin headers of CarbonCore
   (`MacTypes.h`, `MacErrors.h` and the others) declare.

The import does not write over a file that is there. Remove a file to
import it again.

## The format

The format is the format of the mac-sdk definitions. Each item is one
of these:

| Item | Result |
| --- | --- |
| `typedef: {name, type}` | `typedef type name;` |
| `enum: {name?, values: [{name, value?}]}` | An enum. |
| `struct: {name, members, size?, align?}` | A struct. `size` is the size in bytes. `align: power` gives the PowerPC alignment, else the alignment is mac68k. |
| `union: {name, members, size?}` | A union. |
| `define: {name, value}` | A macro. |
| `function: {name, return, args: [{name, type}]}` | A function. |
| `funptr: {name, return, args}` | A callback type. |

The files that we write can also use these short forms:

| Item | Result |
| --- | --- |
| `proto: "OSErr F(const FSRef *ref)"` | A function. |
| `callback: "void XProcPtr(Handle h)"` | A callback type. |
| `variable: "const CFStringRef kName"` | An exported variable. |
| `include: "CoreFoundation/CFString.h"` | An include that the header needs. |
| `include: {file: F, else: [LINES]}` | An include of a header that some releases do not have. The header writes the C LINES when the release does not have F. |

An item can also have the key `if: CONDITION`. Then the header writes
the item between `#if CONDITION` and `#endif`. `MachineExceptions.h`
uses it for the types of each processor (`TARGET_CPU_PPC`). A short
form can have it too: `{proto: "...", if: CONDITION}`. The items of
10.5 that use `CFErrorRef` or `CTFontRef` use
`MAC_OS_X_VERSION_MAX_ALLOWED >= 1050`, because these types are only in
the 10.5 headers.

If a forward header (see below) has the name of a header of another
framework, its include guard gets the name of its framework. Thus
`OSServices/IconsCore.h` does not hide `LaunchServices/IconsCore.h`.

## How the headers are made

`tools/gen-carbon.py` makes the headers into
`frameworks/UMBRELLA.framework/Frameworks/FRAMEWORK.framework/Headers`.
UMBRELLA is CoreServices for CarbonCore and OSServices,
ApplicationServices for ATS, ColorSync, QD, AE, LaunchServices,
HIServices, PrintCore, SpeechSynthesis, LangAnalysis and FindByContent, and Carbon for HIToolbox,
CarbonSound, OpenScripting, Print, NavigationServices, HTMLRendering,
SpeechRecognition, Ink, CommonPanels, SecurityHI and Help.
QuickTime is not in an umbrella framework: its headers go into
`frameworks/QuickTime.framework/Headers`. `tools/import-carbon-defs.py`
puts the items of `defs/QuickTime.yaml` into five headers by their
place in the file (its `SECTIONS` table).
`tools/install-headers.py` runs it as its last step. For each header,
the script does these steps:

1. It writes the include guard that Apple's header uses (`__FILES__`
   for `Files.h`). Programs test these guards.
2. It includes the headers that hold the names that the header uses.
   A header finds a framework only in its own umbrella framework. Thus
   a header of ApplicationServices gets the names of Core Services from
   `CoreServices.h`. AE and LaunchServices are in Core Services from
   10.5. The other headers of ApplicationServices include them with a
   `__has_include` test, and use `CoreServices.h` if the test fails.
   A header of Carbon uses `ApplicationServices.h` if the test fails.
   The headers of AE and LaunchServices include `CarbonCore.h` when
   it is a sibling framework (10.5), and `CoreServices.h` if it is
   not. From 10.5, `CoreServices.h` includes these frameworks, so a
   header of them that included `CoreServices.h` would make a cycle.
   For HIServices, it first tries `<HIToolbox/HIServices.h>`: in 10.0
   and 10.1, `build-sysroot.sh` puts the HIServices headers into
   HIToolbox, because those releases have no HIServices framework.
3. It declares each struct first. Then it writes the items, each after
   the items that it needs. A function that returns a struct comes after
   the struct.
4. It changes the classic C types to the Mac OS X types: `int32_t` and
   `LONGINT` become `SInt32`, `uint32_t` becomes `UInt32`, and so on. A
   `long *` does not convert to an `int *`, so the 32-bit types must be
   the `long` types of `MacTypes.h`.
5. For a callback `XProcPtr`, it writes the UPP type `XUPP`. On Mac OS X
   a UPP is the function pointer. If the framework exports `NewXUPP`,
   `DisposeXUPP` and `InvokeXUPP`, the script declares them.
6. It gives each function the availability macro of the first release
   whose exports have it (`AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER`).
   For a name that only 10.6 or 10.7 exports, it uses the i386 exports
   of that release. Put such a name in an `if:` condition, for example
   `if: "MAC_OS_X_VERSION_MAX_ALLOWED >= 1060"`, so that the earlier
   releases do not declare it.
7. ISO C permits only `int` values in an enum. The script writes a
   larger constant (such as `0xFFFFFFFF`) as a macro after the enum.

The script stops with an error if no release exports a function of the
definitions. This finds wrong names.

Some headers of a framework are written by hand, not from definition
files (`HANDWRITTEN` in `tools/gen-carbon.py`, for example the ColorSync
headers of 10.6 and `HICocoaView.h`). The script does not change them, and the umbrella
header includes them after the headers that it makes.

The script also writes:

- the umbrella header of each framework (`CarbonCore.h`), which
  includes all of the headers of the framework;
- a short header for each other header name of the framework in
  Apple's SDK. It includes the umbrella header;
- `tests/link/carbonsizes.c`, which checks the size of each struct
  whose definition gives one. It checks the structs of a header only if
  the release has the header (it tests the include guard). In 64-bit
  code it checks the sizes of `headers/carbon-lp64-sizes.txt`.

## The 64-bit layout

Mac OS X 10.6 has the Carbon structs in x86_64 code too. Their layout
is not the 32-bit layout:

- The alignment is 2 bytes (`#pragma pack(push, 2)`), not mac68k. The
  structs of ColorSync have the natural alignment (`LP64_NATURAL` in
  `tools/gen-carbon.py`).
- Many `long` members stay `long` (8 bytes), and some members get other
  types (`CGFloat`, `CGPoint`, a larger array).
- The 64-bit SDK does not have all structs.

The definitions give this layout with these keys:

| Key | Result |
| --- | --- |
| member `lp64: TYPE` | The member has the type TYPE in 64-bit code. |
| member `if: CONDITION` | The member is in the struct only if CONDITION is true (for example `__LP64__`). |
| struct `lp64_align: natural` | The struct has the natural alignment in 64-bit code. |

`headers/carbon-lp64-sizes.txt` gives the x86_64 size of each struct
that has a size in its definition. "-" tells that the 64-bit SDK does
not have the struct. Then the 64-bit headers declare the struct name,
but not its members. The script keeps the members if a 64-bit struct
or an array type holds the struct.

We measured the sizes and the member offsets with `sizeof` and
`offsetof` against Apple's SDKs of 10.4, 10.5 and 10.6, on a computer
that has them. Only names and numbers came back from that computer.
The measurements also fixed some 32-bit structs (for example
`GetVolParmsInfoBuffer`, `CtlCTab` and the full arrays of the TextEdit
records). Four i386 structs still have a different size:
`FPUInformationIntel`, `ExtendedSoundComponentData`,
`InstrumentAboutInfo` (their members have other names in the SDK) and
`ProgressTrackInfo` (1 byte from 10.5).

## Coverage

The headers declare the documented interface of CarbonCore (with the
AVL trees, the folder notifications, FSEvents, the backup exclusions
and the File Manager calls of 10.5) and most of
OSServices (with the Web Services Core, the system sounds, the Keychain
callbacks, the Open Transport functions that take a client context and
the Identity Services of 10.5). Launch Services has the shared file
lists and the quarantine keys of 10.5, and `IconsCore.h`: the Icon
Services functions that do not use QuickDraw. LaunchServices exports
them from 10.5, HIServices (or HIToolbox) before. `Icons.h` of
HIServices has the others. In ApplicationServices, they declare QuickDraw, the Font
Manager, FontSync, the ATS font interface, ColorSync (with the profile search and the float bitmaps of
10.4), the Carbon Printing Manager
(PrintCore), the Apple Event Manager (with the Object Support Library,
the build and stream functions, the Mach functions and a common part of
the registry), Launch Services, the Process
Manager, Icon Services, the Pasteboard Manager, Translation Services,
the Accessibility API (`AX*`), Universal Access, HIShape (in HIServices for each release; it moved from
HIToolbox to HIServices in 10.5),
the Speech Synthesis Manager (with the callbacks and the Core
Foundation functions of 10.5), the Language Analysis Manager and the
Dictionary Manager (LangAnalysis), Find By Content (10.0 to 10.4, PowerPC only) and ATSUI (the `ATSUnicode*.h` headers of
QD, with the ATS layout types and the SFNT name types). `SFNTLayoutTypes.h`
has the baseline types and the font feature types, but only some of the
feature selectors. In Carbon, HIToolbox has Carbon
Events, the Window, Menu, Control, Dialog and List Managers, TextEdit,
the Carbon Scrap Manager, the Drag Manager, Appearance, Help Tags,
Interface Builder nibs, the Apple Event interaction functions and the
dock tile and system UI mode functions, HIObject, HIArchive,
HIView (with the scroll, image, combo box, search field and segmented
views), HIToolbar, HITheme, the Data Browser, MLTE and HITextView,
the Text Services Manager (with TSMTE), the Text Input Sources of 10.5
(`TextInputSources.h`), the debugging functions (`HIToolboxDebugging.h`),
the keyboard layout functions,
TypeSelect and the Translation Manager. NavigationServices has the
classic Navigation Services functions and the dialog functions of 10.1
and later (`NavCreateGetFileDialog` and the others). CommonPanels has
the color conversion functions of the Color Picker, the font panel and
font collections, and the NSL dialog. SecurityHI has the keychain
dialogs, the certificate and trust panels and URL Access. Help has the
Apple Help functions. CarbonSound has the Sound Manager: sound
channels, sound headers, the sound converter, sound components and
recording. OpenScripting has the Open Scripting Architecture (`OSA.h`,
`OSAComp.h`, `OSAGeneric.h`) and the AppleScript functions
(`AppleScript.h`, `ASDebugging.h`). The constants of `ASRegistry.h`,
`FinderRegistry.h` and `DigitalHubRegistry.h` are not there yet. Print
has the print dialogs and the page and document functions of the
Carbon Printing Manager (`PMApplication.h`). HTMLRendering has the HTML
Rendering Library. SpeechRecognition has the Speech Recognition
Manager. Ink has the handwriting recognition functions of 10.3 and
later. `Carbon.h` includes Ink only if the release has the framework. The ColorSync CMM
interface, the rest of the PrintCore driver interface (plug-ins and some ticket
functions; `PMTicket.h` has the ticket core and `PMTemplate.h` the
ticket templates),
the other headers of HIServices, `PickColor` and `NPickColor`, and the
ImageCapture device dictionary functions are not there
yet. The names that the frameworks
export but that the headers do not declare are mostly private or not
done yet. To see them:

    CLANG=path/to/clang python3 tools/parity.py --missing CoreServices
    CLANG=path/to/clang python3 tools/parity.py --missing ApplicationServices
    CLANG=path/to/clang python3 tools/parity.py --missing Carbon
