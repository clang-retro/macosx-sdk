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
(refer to [Private names](#private-names)) and gives the result in the
"Public parity" column. The "Private" column gives the number of names
that it removed. `--missing` prints only the public names that no
header declares. `--missing ALL` prints them for every framework and
library, each with the name of its framework or library. `--private` prints the names that it removed, with the
reason for each. Without a framework name, `--private` prints the names
of all frameworks and libraries.

The target is that the headers declare all of the documented interface.
The CI job writes the table to the summary of each run.

## Measured private names

For each release from Mac OS X 10.0 to 10.13, a measurement of Apple's SDK gives
the private names. The file `exports/RELEASE/declared` lists the
exported names that the headers of Apple's SDK contain, one name on
each line. An Objective-C class has `@` before its name. When this file
is present, these rules apply:

- An exported name is private when no header of this SDK declares it
  and the file does not have it.
- The patterns of [Private names](#private-names) are not used.
- An exported name counts as declared when any header of this SDK
  declares it, also when the header belongs to another framework or
  library. The file is one list for the whole SDK, thus the two sides
  are measured in the same way. For example, CoreFoundation exports the
  `NSStream...Key` names and `Foundation/NSStream.h` declares them.

The file has only names. These names are also in the export files. To
make the file again, run these commands on a computer that has Apple's
SDK, then join the names of the architectures:

    python3 tools/parity.py --clang CLANG --release 10.7 --arch i386 \
        --sdk MacOSX10.7.sdk --declared declared-10.7-i386.json
    python3 tools/parity.py --clang CLANG --release 10.7 --arch x86_64 \
        --sdk MacOSX10.7.sdk --declared declared-10.7-x86_64.json

For 10.9 to 10.13, `tools/where-declared.py SDK RELEASE
exports/RELEASE/where` also writes, for each exported name, the
headers of the SDK that declare it (names and file names only). We use
it to put each declaration in the header that Apple uses.

`--sdk` measures the headers of the SDK in SYSROOT. `--declared` writes,
for each framework and library, the exported names that the headers
declare ("declared") and the exported names that the text of all of
its headers contains ("text"). The file `declared` holds the "text"
names. Thus a name that is only in a header that the umbrella header
does not include is public too.

The 10.4 and 10.5 files have the names of i386 only. The clang of the
measurement cannot compile for PowerPC Darwin. The ppc measurements of
10.4 and 10.5 use the same files. The 10.4 file is a measurement of the
10.4u SDK.

The files of 10.0 to 10.3 are measurements of the ppc SDKs of these
releases (`MacOSX10.3.9.sdk`, `MacOSX10.2.8.sdk`, and the headers of
the 10.0 and 10.1 Developer Tools). Most of these headers do not
compile with the clang of the measurement, thus these files hold only
the "text" names, with these names removed:

- Names that are only in a comment, in disabled code (`#if 0`) or in
  a forward declaration.
- Names that Apple's headers define only as a macro. A macro is not a
  declaration that the measurement can find.
- Names that only the headers of a different library declare (for
  example the OpenSSL names that `AppleShareClientCore` of 10.2 also
  exports).

From Mac OS X 10.7, `libSystem` re-exports the libraries of
`/usr/lib/system` (`libsystem_c`, `libsystem_kernel`, `libdispatch` and
others). Programs link `libSystem`, thus the script counts these
libraries as `libSystem`.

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
| All | `^\w+__(F\|C?\d\|Q\d\|t\d)` | C | C++ functions and methods with GCC 2 name mangling (`Init__10TUAMHandler`, `IsVolume__FRC6FSSpec`). They are not C names and no C header can declare them. |
| All | `(IVars\|Ivars\|Internal\|Auxiliary\|PrivateData\|Vars)$` | class | Classes that hold the private state of a public class (`NSWindowAuxiliary`, `QTMovieViewInternal`, `PDFViewPrivateVars`). |
| ApplicationServices | `^CGS[A-Z]` | C | Private interface of the window server (CoreGraphics Services). The capital letter after `CGS` keeps public names such as `CGShadingCreateAxial` and `CGSizeZero`. |
| ApplicationServices | `^CPS[A-Z]` | C | Private interface of the process manager (CoreProcesses). |
| ApplicationServices | `^(FO\|LLC\|OFA)[A-Z]` | C | Private font object, line layout and font access layers of ATS. |
| ApplicationServices | `^CG(GState\|GStack\|ContextDelegate\|ColorTransform\|FontCache\|Clip\|Coverage\|PDFRState\|PDFGState\|X...)` and about 60 other internal object names | C | Internal objects of CoreGraphics: graphics state, clip stack, coverage, render state, font cache, color transforms, glyph cache, the PDF parser objects and the window server glue (`CGX`). The public CG object names (`CGContext`, `CGPDFDocument`, `CGPDFPage` and others) are not in the list. |
| ApplicationServices | `^kCG(S\|X)[A-Z]`, `^kCG(ContextFilter\|ColorTransform\|CFilter)[A-Z]` | C | Constants of the window server and of the internal CoreGraphics filters. |
| ApplicationServices | `^(shape\|aa\|aal\|path\|hh\|heap\|decode)_`, `^cgls[A-Z]`, `^g\w+AGPtr$` | C | Internal rasterizer, font decoder, OpenGL surface and glyph rasterizer code of CoreGraphics and ATS. |
| ApplicationServices | `^kFO[A-Z]`, `^(ATSFNS\|GC\|AG)[A-Z]` | C | Private font object keys, font name services, glyph cache and attribute group layers of ATS. |
| ApplicationServices | `^Core(Dock\|Dockling\|Drag\|Scrap\|Appearance\|Cursor\|Menu\|Pasteboard\|Imaging)[A-Z]` | C | Private interfaces of HIServices. The public Drag, Scrap and Pasteboard Managers do not use the `Core` prefix. |
| ApplicationServices | `^AXTextMarker`, `^QD(Platform\|Debug)[A-Z]` | C | Private text markers of the accessibility interface, and the platform and debug layers of QuickDraw. |
| ApplicationServices | `^(CPL\|PJC\|CPX)[A-Z]` | C | Private interfaces of PrintCore (printer list, job control) and of the process manager. |
| ApplicationServices | `^CG(ApplicationProperty\|BitmapContextDelegate\|ColorCodeFragment\|LogContext\|Preferences\|LayerKit)[A-Z]`, `^kCG(PDFDocument\|PSDSC)[A-Z]` and about 90 other names of 10.5 | C | Private CoreGraphics names of 10.5: PDF document internals, shading and pattern delegates, color code fragments, event serialization, preferences and logging. |
| ApplicationServices | 26 `CTFont...`, `CTLine...`, `CTTypesetter...` and `kCT...` names of 10.5 (`CTFontCreateForCharacters`, `kCTFontQuickdrawStyleKey`), the class `CTGlyphStorageInterface` | C, class | Private Core Text names of 10.5. The CoreText headers declare the public names. |
| ApplicationServices | `^PMQuartzFilter` and 41 other `PM...` and helper names of 10.5 (`PMPrinterIsTioga`, `PMSessionSetDocumentTags`, `service_enable`) | C | Private Quartz filter, printer, session and ticket names of PrintCore (10.5). |
| ApplicationServices | 11 `ATS...` font auto-activation names, `^kATSAutoActivationConfirm`, 3 `kATSValidation...` options and 11 speech, Mach message and accessibility names | C | Private names of ATS, SpeechSynthesis and HIServices (10.5). |
| ApplicationServices, CoreServices | `^ae[A-Z]` | C | Internal functions of the Apple Event Manager. The public names start with `AE`. |
| Carbon | `^Ink[A-Z]`, but not the names of `Ink.h` (`InkText...`, `InkStrokeGet...`, `InkUserWritingMode` and 7 others) | C | Internal functions of the Ink handwriting service. |
| Carbon | `^(BigDict\|LLLang\|DLList\|CharSL)[A-Z]`, `CharLegalUse`, `StrokeSort`, `gInk` and 20 other names | C | Internal functions of the Ink handwriting recognizer. |
| Carbon | `^(SFS\|IBX\|IBCarbon\|TXNLL\|NSLX\|PMDNSSD)[A-Z]`, `^HIPerfTest`, `^CCP_` | C | Private speech feedback, nib coder, MLTE low level, NSL dialog, printer browsing, performance test and Carbon/Cocoa panel layers. |
| Carbon | `^PM(Command\|Compatibility\|Manufacturer\|Model\|Serial)(Abbrv2?)?String$`, `^PMPrepareAppKit`, `^USB(GetDeviceID\|GetDeviceInfo2?\|IteratePrinters)$` and 22 other names | C | Internal printer browser, printer setup and AppKit bridge functions of the Print framework (10.5). |
| Carbon | 33 printer browser and plug-in classes (`PMBrowserPlugin`, `PPDManager`, `TiogaModule`, `DNSSDBrowser`) | class | Objective-C classes of the printer browser and printer setup plug-ins of the Print framework (10.5). |
| Carbon | `^HI(LevelIndicator\|Drag\|MenuItemView)[A-Z]`, `HIViewDrawNSImage`, `HIView...ImageContent`, `GetPixMapList...` and 18 other names | C | Private level indicator, drag tracking, menu item view, image content, Cocoa bridge and keyboard functions of HIToolbox (10.5). |
| CoreServices | `^IA[A-Z]` | C | Internal index engine of SearchKit (`IAIndex`, `IAStorage`, `IABTree`). The public names start with `SK`. |
| CoreServices | `^CS(Store\|Mem\|Ref)[A-Z]` | C | Internal storage, memory and reference layers of CarbonCore and LaunchServices. `CSIdentity` and `CSBackup` are public and are not in the pattern. |
| CoreServices | `^(sb\|sc\|mds\|ndr)[A-Z]`, `^Store[A-Z]`, `^MD(Plist\|Store\|Lineage\|Backup)[A-Z]` | C | Internal Metadata (Spotlight) store and server interfaces. |
| CoreServices | `^TS[A-Z][a-z]`, `^RM[A-Z]` | C | Internal thread layer of CarbonCore and internal layer of the Resource Manager. |
| CoreServices | `^UCToken`, `^Umap[A-Z]`, `^Intl[A-Z]`, but not `IntlScript` and `IntlTokenize` | C | Internal tokenizer, Unicode mapping and international resource layers. |
| CoreServices | `^(SEC_\|SECOID_\|SECITEM_\|PORT_\|PR_\|PL_\|NSS_\|CERT_)` | C | Internal ASN.1 and certificate code from NSS. |
| CoreServices | `^(NWNode\|NWBrowser\|NSLX\|DTDB\|AIAT\|CCFM_\|FSReservation\|DCSDictionary\|DCSRecord)`, `_VDI$` | C | Private network browser, NSL, desktop database, allocator, CFM, file reservation and dictionary layers. |
| CoreServices | `^(CFURL(Request\|Response\|Connection\|Credential\|Cache\|Protocol\|Download\|ProtectionSpace\|AuthChallenge)\|CFCachedURLResponse\|CFHTTPCookie\|CFHTTPConnection\|CFNScheduling\|Ntlm)[A-Z]`, `^kCFURL(Connection\|Credential\|Response)[A-Z]`, 7 `kCFStreamProperty...` names and 7 other names | C | Private URL loading, cookie, cache, credential and download layers of CFNetwork. Foundation uses them; they are public only in later releases. |
| CoreServices | `^kNW(Node\|Browser)[A-Z]` | C | Constants of the private network browser. |
| CoreServices | `^kCSBackup`, `^k(Backups?\|Snapshot)[A-Z]` and 3 other names | C | Keys and notifications of the Time Machine backup daemon. `BackupCore.h` declares only `CSBackupSetItemExcluded` and `CSBackupIsItemExcluded`. |
| CoreServices | `^kMD(Indexing\|Config\|S[A-Z])`, 11 `kMDQuery...` keys, `^MDItem(Set\|Remove)Attribute` and 8 other names | C | Private indexing, configuration, server and attribute setter names of Metadata (Spotlight). |
| CoreServices | `^DCS[A-Z]`, but not `DCSCopyTextDefinition` and `DCSGetTermRangeInString`, `^k?IDX[A-Z]` and 2 other names | C | Private dictionary panel and dictionary index (IDX) functions of DictionaryServices. |
| CoreServices | `^CSIdentityStore`, `CSIdentityCreateUser`, `CSIdentityCreateGroup`, `CSIdentityGetVariant` and 7 other names | C | Private identity store layer of the Identity Services. The public functions use `CSIdentityAuthorityRef`. |
| CoreServices | 22 `kLSSharedFileList...` names (file sharing, Dock, sidebar settings, item flags), `LSSharedFileListInsertItemAlias` and 3 other names | C | Private lists and alias calls of the shared file lists. |
| CoreServices | 11 private `kLS...` attributes, 12 `kUTType...` device and folder types, `UTTypeCopyParentIdentifiers` and 4 other names | C | Private item attributes, device and folder types and type tree calls of Launch Services. |
| CoreServices | `^kFS(FileManagerVolumeProperty\|VolumeProperty\|VolumeRefNum\|Is...Volume\|ReservationPidArray)`, `^FS(Path)?(Copy\|Move)Object(Async\|Sync)WithCallbacks$`, `^FS(Path)?(Copy\|Set\|Remove)ExtendedAttribute` | C | Private volume property, extended attribute and callback copy calls of the File Manager. |
| CoreServices | `^kIS(Icon\|ARGB\|CGImageRef)` and 25 other names of 10.5 (`GetIconRefFromUTI`, `DebugGestalt`, `SKIndexFlushCache`, `UCCompileuchr`) | C | Private icon image, debug, script, keyboard layout and SearchKit cache functions of 10.5. |
| AppKit | `^NS(Nav\|Theme\|ToolTip\|AppleMenu\|Download\|Accessibility)`, `Binder$`, nib templates (`NSWindowTemplate` and 4 others), `^NS(ColorPicker\|FontPanel\|RuleEditor\|SavePanel\|StatusBar)[A-Z]` | class | Private classes of AppKit: the Navigation (open and save) panels, window frames, tool tips, bindings, nib templates and the parts of public views. The capital letter after the prefix keeps the public classes `NSColorPicker`, `NSFontPanel`, `NSRuleEditor`, `NSSavePanel` and `NSStatusBar`. |
| AppKit | `^NS(Nav\|FBE\|AppleMenu\|Download\|DrawTruth)[A-Z]`, `^NSAFM\w*Handle$`, `^NSAccessibilityRaise\w*Exception$` but not `NSAccessibilityRaiseBadArgumentException`, `^kTheme[A-Z]`, `^NX\w*Rect$` | C | Private names of AppKit: Navigation panels, file browser engine, Apple menu, downloads, theme metrics, accessibility errors and old NeXT rectangle functions. |
| Foundation | `^NS(KeyValue\|Concrete\|Placeholder)`, `PredicateOperator$`, `^NSScript\w*Description$` but not `NSScriptClassDescription` and `NSScriptCommandDescription` | class | Private classes of Foundation: key-value coding helpers, class-cluster members, predicate operators and scripting descriptions. |
| Foundation | `^NS(LRUFileList\|URLLog\|URLReport\|URLDownload)` | C | Private file cache, log and download names of the URL loading system. |
| AppKit | `^DPS(AllocUserObjectLock\|HostName\|NextUserObject\|ContextExceptionInfo)$`, `^DPS\w+ExceptionUserInfo$`, `^NS(DPS\|Graphics)RunLoopMode$` | C | Display PostScript client state and run loop modes that no header declares. `psops.h` and the `DPS...Exception` names stay public. |
| AppKit | 18 `^NSAFM...$` table names (`NSAFMCharWidth`, `NSAFMIsFixedPitch`), `Blockname$` | C | Tables and block names of the AFM font metrics parser. The `NSAFM...` keys of `NSFont.h` (`NSAFMAscender`) stay public. |
| AppKit | `^NSAccessibility...$` helpers (`NSAccessibilityAttributeGetter`, `NSAccessibilityLogError`), `^Raise(Get\|Set)AttributeNilHelpingParentException$` | C | Internal helpers of the accessibility interface of AppKit. |
| AppKit | `^NSDraw(HelpArea\|HelpResults\|Menu\|Overlay\|ScopeBar\|SearchArea\|SearchResults\|SourceList)` | C | Private drawing functions of menus, the menu search and source lists (10.5). |
| AppKit | `^NS\w+InterfaceStyleDefault(Value)?$` and 3 other `...Default` keys, old default names (`NSSystemFont`, `NSMenuFlashCount`, `NSGetBooleanDefault`) | C | User defaults keys and default values of AppKit. `NSInterfaceStyleDefault` stays public. |
| AppKit | `^NS(Click\|FocusReceived\|Hilited\|Idle\|Key...\|Mouse...\|Scrolled\|SelectionMade)Notification$` | C | Old NeXTSTEP event notifications. |
| AppKit | `^NSApple\w+Changed(Notification)?$`, other private notifications (`NSWindowDidOrderOnScreenNotification`, `NSComboBoxCell...Notification`), `^NSPreferences(ContentSize\|SelectedIndex\|DidChange)$` | C | Private notifications of AppKit and of the preferences window. |
| AppKit | `Trace$`, `^NSMiscTraceFlavor$` | C | Debug trace flags of the text system. |
| AppKit | `^NS(Embossment\|Glow\|Recoloring\|Shadow\|Tint)\w*EffectKey$`, `^NSImageName(MoveSpl\w+\|Script)Template$` | C | Private image effect keys and image names (10.5). |
| AppKit | `^NS(Font\|Main\|RecentDocuments\|Services\|Windows)MenuName$` | C | Names of the standard menus in nib files. |
| AppKit | `^NSRuler(Unit\w+\|Hash\w+\|LabelInterval\|DocViewToRulerConversion)$`, `RulerMarkerTag$` | C | Keys of the ruler unit table and tags of the ruler markers. |
| AppKit | `^NS(DIB\|PNG\|RectangularTextSelection\|Selection\|Typed\w+)PboardType$` | C | Private pasteboard types. |
| AppKit | `NSConvertFile`, `NSConvertType`, `NSExpandPasteboard`, `NSPossibleConversionSourcesForType`, `NSServiceListenerName`, `NSInputManagerPortName`, `^NXWorkspace(Reply)?Name$` | C | Internals of the pasteboard filter services, the services and the input managers. |
| AppKit | `CanonicalStringBuffer$` | C | Internal string buffer of the key binding manager. |
| AppKit, Foundation | `^NS(ClassAndMethod\|ErrorCode\|LastTransaction\|Selector)ExceptionInfo$`, `^NS(RTF\|Serialize\|Deserialize\|OtherSerialization)Exception$` | C | Exception user info keys and exceptions of the RTF and serialization code. |
| AppKit | 5 `...DocumentAttribute` names (`NSUTIDocumentAttribute`), `NSZipTextDocumentType`, `NSUnderlineSpellingMask`, 8 `...AttributeName` names (`NSSmallCapsAttributeName`) | C | Private document and text attributes of the text system. |
| AppKit | `^NSSpeech(RecognizerCommands\|RecognizerDisplayed\|SynthesizerBoundary)` | C | Private keys of the speech recognizer and the speech synthesizer. |
| AppKit | `PropertyTag$`, `NSViewCarbonControlMagicPartCode`, `NSMenuToCarbonIndex`, `GetCarbonMenu`, `^NSAccessoryViewPDE(Create\|Destroy)$` | C | Bridge between Carbon and Cocoa windows, controls, menus and print dialogs. |
| AppKit | `^NSHelp(RTFD?Key\|Version(Key\|Value))$`, `NSToolTipHelpKey`, `NSContextHelpFilename`, `NSShowSystemInfoPanel` | C | Keys of the help files and the system information panel. |
| AppKit | `^NSFont(Collection\|Favorites)(Path\|Filename)(ForUser)?$`, `NSFontFlippedMatrix`, `NSTextFontInfo`, `NSGlyphGeneratorSetCoversCharacter` | C | Internals of the font panel and the font collections. |
| AppKit | `^NSFullScreenMode(Animation\|AspectRatio\|BackgroundColor)$`, `^NS(Localized)?(Key\|Value)DictionaryControllerKey$`, `^NSPrintInfo\w+AttributeKeys$`, `NSPrintReverseOrientation`, `^NSStringFromToolbar\w+$`, `NSToolbarFixedWidthSpaceItemIdentifier`, `^NSRuleEditorRowCountChange(Indexes\|Type)$` | C | Private keys of full screen mode, the dictionary controller, the print info, the toolbar and the rule editor. The public `NSFullScreenMode...` keys stay public. |
| AppKit | internal geometry, range and document names (`NSCompositeRect`, `NSRectToCGSRect`, `NSOrderRanges`, `NSDataLinkFilenameExtension`), `^(GDB\|IB)\w+$` | C | Internal geometry, drawing, range and document names, and debug and Interface Builder names. |
| AppKit | 21 `^NS...Option$` names of 10.3 (`NSAllowsNullArgumentOption`), `^NS(Color\|Icon\|PathValue\|Font\w*Value)Binding$` | C | Binding names that 10.3 exports but that no header declared (the 10.3 headers had no binding name constants). 10.4 renamed the options to `NS...BindingOption` and declares them. |
| AppKit, Foundation | `^NS(AppKit\|Foundation)VersionString$` | C | Version strings of the framework. Programs use the version numbers. |
| AppKit, Foundation | `^NSChunk(Zone)?(Malloc\|Realloc)$` | C | Internal memory functions. |
| AppKit | `^(?!NS\|NX\|DPS\|PS)[A-Z]` | C | Internal functions of the image readers and writers (GIF, Targa) and of the RTF reader (`RTFGetToken`). |
| AppKit, Foundation | `^[a-z]`, but not `fontPanel`, `isMultiThreaded` and `panel` | C | Internal functions and variables with a lower case name (callbacks, tables, image codecs). The three names that are kept are method names in the headers. |
| Foundation | `^(YES\|NO\|nil\|Nil\|NULL)$` | C | Data symbols with the names of the macros `YES`, `NO`, `nil`, `Nil` and `NULL`. The headers define them as macros. |
| Foundation | `^NS(Allocate\|Reallocate\|Free)(ObjectArray\|ScannedUncollectable)$`, `^NS(Collected)?(Scanned\|Unscanned)Zone$`, `NSMallocZone`, `NSZoneReallyFree` | C | Internal memory zones and allocation functions of the garbage collector. |
| Foundation | `^NS(Push\|Pop)AutoreleasePool$`, `^NS(Top)?AutoreleasePoolCount$`, `NSAutoreleaseObject`, 6 debug names (`NSLog2`, `NSHangOnMallocError`) | C | Internal autorelease pool and debug functions. |
| AppKit, Foundation | 20 internal names (`NSHashCString`, `NSConvertToLower`, `NSIntersectsRange`, `NSNeXTRootDirectory`, `NSAffineTransformStructIdentity`) | C | Internal string, range, path and geometry functions. |
| Foundation | `^NS(DebugDescription\|Description\|DestinationFilePath\|UserStringVariant)ErrorKey$`, `^NSError(ClientCertificate(Chain\|State)\|PeerCertificateChain\|FailingURL)Key$`, `NSFileExtendedAttributes` | C | Private keys of errors and file attributes. Some are public after 10.5. |
| Foundation | `^NSHTTPCookie(LocationHeader\|StorageServerCookies(Changed\|Synced))$`, `NSURLLocalizedString`, `NSXMLTidyBufferDecode` | C | Internals of the URL loading system and of the XML parser. |
| Foundation | 9 `^NSJava...$` names that `NSJavaSetup.h` does not declare (`NSJavaSetSystemProperty`), `^NS_CF` | C | Internals of the Java bridge and of the CoreFoundation bridge. |
| AppKit | every class that is not one of the 164 public classes (the pattern lists them: `^(?!NS(?:ATSTypesetter\|ActionCell\|...)$)`) | class | Classes that are not in the class lists of the AppKit references of 10.0 to 10.5: cluster members, cells and views of the panels, readers and writers, Carbon bridges and other internal classes. |
| Foundation | every class that is not one of the 170 public classes (the pattern lists them: `^(?!NS(?:AffineTransform\|AppleEventDescriptor\|...)$)`) | class | Classes that are not in the class lists of the Foundation references of 10.0 to 10.5: cluster members (`NSPathStore2`, `NSintNumber`), URL protocol, expression and XML internals. |
| IOBluetooth | names that do not start with `IOBluetooth`, `OBEX`, `Bluetooth` or `k` | C | Internal functions of IOBluetooth: a copy of MoreFiles, the notification library and the device manager. |
| IOBluetooth | `^BluetoothHCI[A-Z]`, `^IOBluetooth(Preference\|CSRLib\|NotificationLib)` | C | Private HCI, preference, CSR chip and notification layers. |
| IOBluetooth | classes that do not start with `IOBluetooth` or `OBEX`, `^IOBluetoothConcrete`, `IOBluetoothNS...UserNotification`, `...CSupportObject` | class | Private classes of IOBluetooth. |
| IOKit | `^k?KXKext`, `^(kload\|kld\|dgraph\|patharray\|kextmanager\|fat_iterator\|macho\|loader\|BCD\|io_pm\|io_hideventsystem\|iohideventsystem)_`, `^(PATH\|VERS)_`, `^G_prelink`, `load_module` and 9 other names | C | Private kernel extension manager, kext loader and linker (kext_tools), and MIG interfaces of IOKit. The public `KextManager...` functions are not in the patterns. |
| OpenGL | `^(PP\|Sh\|GLC\|GLG_)[A-Z]`, `^(glvm\|glg\|gls\|glp\|glc)[A-Z]`, `^(rtc_\|vReg\|yy\|bezierPatch\|genericTess)`, `^glu\w+(CTX\|CFM)$` | C | Internal shader compilers, code generators, GLU tessellator and the GLU glue for CGL contexts and CFM callers. |
| OpenGL | `^(CPP\|str[A-Z]\|mem_\|OpsList_\|gll_\|glSRaster\|glp_)`, `glSamplePass`, 12 private CGL functions (`CGLSetSurface`, `CGLSelectDispatch` and others) | C | Internal GLSL preprocessor, program assemblers and software rasterizer, and the private CGL dispatch and surface functions (`CGLPrivate.h`). |
| OpenGL | `AddAtom`, `PushScope`, `InitCPP`, `compressTexture`, `newGenericTess` and 94 other names | C | Internal functions and tables of the GLSL compiler, the texture compressor and the GLU tessellator. |
| QuartzCore | `^CA(Render\|ImageQueue\|ImageProvider\|View)[A-Z]`, `^(LK\|QSI)[A-Z]` | C | Internal render tree and image queue layers of Core Animation. |
| QuartzCore | `^CI[A-Z]` but not the 11 public Core Image classes, `^(LK\|QSI\|CAJS)` | class | Filter implementation classes of Core Image (`CIGaussianBlur`). Programs get filters with `+[CIFilter filterWithName:]`. |
| QTKit | `^QTHostTime`, `^NS(Data\|Object)DataHandler`, `^MP3ImporterPatch_` | C | Internal host time queue and data handler components of QTKit. |
| WebKit | `^wk[A-Z]`, `^(kjs\|KJS)` | C | Internal WebCore (WebKitSystemInterface) and JavaScriptCore functions. |
| WebKit | `^WebCore`, `^DOMSVG` | class | Internal WebCore bridge classes, and the SVG DOM classes that are not in the public headers. |
| WebKit | `^(WebCore\|WebReport\|WebScriptDebugServer\|WebScriptError\|WebDatabase\|WebIcon\|url[A-Z])`, `WebURLPboardType`, `canonicalURL` and 16 other names | C | Internal WebCore glue, assertions and logs, the script debugger, the icon and database stores, URL helpers and the NPAPI and Java glue. |
| WebKit | `WebHTMLView`, `WebIconDatabase`, `WebDashboardRegion`, `WebSecurityOrigin` and 20 other classes | class | Private classes of WebKit (`WebKitPrivate` headers and internal views). |
| CoreFoundation | `^CF(Pasteboard\|Weak(Map\|Set)\|UniChar\|RunArray\|Storage\|ServiceController\|XNotification\|StringHash)`, `^kCF(Pasteboard\|ServiceController\|FileURL\|HTTPURL\|DataURL\|ManagedPreferences\|PreferencesDidChange\|NotificationAny)`, `OpenUText$` and others | C | Private pasteboard, weak collection, Unicode table, run array, storage, services, distributed notification and encoding converter layers. |
| CoreFoundation | `CFBundleGetLocalizationInfoForLocalization`, `CFCopySearchPathForDirectoriesInDomains`, `CFLog`, `CFReadStreamCreate`, `kCFEmptyString` and about 60 other names | C | Functions and constants of the private headers of CF-368.28 (`CFPriv.h`, `CFBundlePriv.h`, `CFStreamAbstract.h`, `CFUtilities.h`) and of later private headers. The public SDK does not have them. |
| CoreFoundation | `^kCFStream(Property(SOCKS...\|SocketSecurityLevel\|ShouldCloseNativeSocket)\|SocketSOCKSVersion[45]\|SocketSecurityLevel...\|ErrorDomain(SOCKS\|SSL))$` | C | CoreFoundation exports these names, but `CFSocketStream.h` of CFNetwork declares them. Programs include CoreServices for them. |
| CoreFoundation | `^NS[A-Z]` | C, class | Foundation names and classes that the CoreFoundation of 10.5 exports or implements (`NSArray`, `NSGenericException`, the locale and stream keys). The Foundation headers declare them. |
| CoreFoundation | `^CFXPreferences` | class | Private classes of the preferences system. |
| AddressBook | `AB...Visible`, `^AB(BuiltIn\|BuildIn\|Initial)Labels`, `^kAB(Converter\|CoreData\|ImageInfo\|OWA\|SmartGroup)`, `Priv$` and 42 other names | C | Internal names of the Address Book application and framework: field visibility flags, label lists, converters, the Core Data store, smart groups, sharing, .Mac and Exchange layers. `ABPickerIsVisible` is public and is not in the pattern. |
| AddressBook | all classes except `ABAddressBook`, `ABRecord`, `ABPerson`, `ABGroup`, `ABMultiValue`, `ABMutableMultiValue`, `ABSearchElement` and `ABPeoplePickerView` | class | Internal classes of the Address Book application and framework. |
| DiscRecording | `^(DRXMLNodeName\|DiscRec\|OI[A-Z]\|SUIS\|DRPrepare\|DRSession\|DRTask\|DRCallbackDevice\|kDRPrepare\|kDRTask)` and 12 other names, but not `DRSessionFormatKey` and `DRSessionNumberKey` | C | Device XML node names, the old DiscRec burn interface, the optical image (OI) and server (SUIS) layers, and the prepare, session and task objects that no public header declares. |
| DiscRecording | `DRCallbackDevice`, `DRPrepare`, `DRSession`, `DRTask` | class | Internal classes of DiscRecording. |
| Automator | all names | C | Internal functions and constants of Automator: action categories, the media browser, split views, variables and pasteboard types. |
| Automator | all classes except `AMAction`, `AMBundleAction`, `AMAppleScriptAction`, `AMShellScriptAction`, `AMWorkflow`, `AMWorkflowController` and `AMWorkflowView` | class | Internal classes of Automator and of its media browser. |
| AppleScriptKit | all names except `ASKInitialize`; all classes except `ASKPluginObject` | C, class | Internals of AppleScript Studio: event handlers, the script parser and the nib loader. |
| PreferencePanes | all names except the two unselect notifications; all classes except `NSPreferencePane` | C, class | Internals of System Preferences: nvram, hot keys, the old preference keys and the panes. |
| OSAKit | `^(OSA_\|scriptAssistant)`, `^(Active\|Filter\|Idle\|Send)Proc$`; all classes except `OSALanguage`, `OSAScript`, `OSAScriptController` and `OSAScriptView` | C, class | Text helpers, the script assistant, the dictionary viewer and the script parser of OSAKit. |
| InstantMessage | `^(FZ\|kFZ\|kFez)`, `^IM(Managed\|ServiceAgent\|AVChat\|AuxVideo)` and 33 other names; all classes except `IMService` and `IMAVManager` | C, class | Internals of iChat and of the InstantMessage agent: the FZ (Fez) daemon keys, service defaults, managed accounts, AV chat and shared pixel buffers. |
| DVDPlayback | `^DVD(Private\|Copy\|FastScan)`, `EQ`, `^DVD(Get\|Set)(VideoColor\|DeInterlace\|Ac3\|...\|Parental\|Jacket...)`, `PopUpMenu` | C | Private interface of DVD Player: equalizer, video color and filters, decoder modes, parental control, jacket pictures, pop-up menus and debug functions. |
| SystemConfiguration | `^(SCD\|SCP\|SCN)[A-Z][a-z]`, `^kSCCache`, `^(Bond\|VLAN\|DeviceOnHold)`, `^SCUserPreferences`, `^kSCConsoleSession`, `PPPOnDemand`, the private dynamic store, connection, interface and reachability functions and others | C | Private interfaces of configd: the old SCD/SCP/SCN interface of 10.1 and 10.2, the Bond and VLAN preferences, user preferences, the dynamic store notifier, console sessions, network signatures, passwords, on-demand PPP and the private schema keys. |
| GLUT | `gleCreateGC` | C | Internal graphics context of GLE (`tube_gc.h`). |
| AudioToolbox | `^(DLS\|NewDLS\|QTMusicEventDispatcher_\|SharedGraphMgr_\|AudioQueueServer)`, the sample format converters (`Float32ToNativeInt16` and others) and 13 other names | C | The DLS sound bank and QuickTime music glue, the audio queue server, sample converters and old AUGraph and system sound functions that no public header declares. |
| DiskArbitration | `^DiskArb`, `DARegisterIdleCallback`, `kDAApprovalRunLoopMode` | C | The old DiskArb interface of 10.0 to 10.3, which had no public header, and private functions of the framework of 10.4. |
| Message | all names except the 4 constants of `NSMailDelivery.h` | C | The public interface of Message.framework is `NSMailDelivery.h` only. The other names are internals of Mail. |
| Message | all classes except `NSMailDelivery` | class | Internal classes of Mail. |
| Quartz | `^GF`, `^QC` but not `QCView`, `QCRenderer`, `QCPatchController`, `QCComposition...` and `QCPlugIn...` | class | Internal graph and patch classes of Quartz Composer. |
| Quartz | `^GF`, `^QC(Quaternion\|Matrix\|Vector\|Utils\|Visualizer...)_`, `^QCMD5` | C | Internal graph and math functions of Quartz Composer. |
| Quartz | `^IK` but not the 9 public Image Kit classes, `^QFilter`, `CIVectorView`, `NSMutableAffineTransform` and other classes | class | Internal classes of Image Kit (cells, caches, animations, editors, slideshow engines) and of the Quartz Filters editor. `IKImageBrowserCell` is public only from 10.6. |
| Quartz | `^PDF(HUD\|CoachMark\|Preview)...`, `PDFThumbnail`, `PDFForm`, `PDFPrintView`, `PDFActionURI` and other classes | class | Internal view, animation, print and form classes of PDF Kit. |
| Quartz | `^IK(Accelerate\|Animat\|CG\|Cache\|GL\|ImageFlow\|NS\|OpenGL\|Task\|Texture\|Thumb...)` and other Image Kit groups, `^kIK[A-Z]` | C | Internal texture, cache, animation, task and image conversion functions and keys of Image Kit. Some keys (`IKPictureTakerShowEmptyPictureKey`) are public only from 10.6. |
| Quartz | `^kQFilter`, `^QuartzFilter[A-Z]`, `UpdateQFilterInfo` and other names | C | Internal C interface and property keys of Quartz Filters. The public interface is the `QuartzFilter` and `QuartzFilterManager` classes. |
| Quartz | `^PDFHUD` | C | Controls and notifications of the internal heads-up display of PDF Kit. |
| Quartz | `^QC(CompositionFrom\|CompositionTo\|PatchFrom\|GL\|Compute\|PixelFormatCompatibility_\|ProFX...)`, the private `QC...Key` names, `kQCNullMD5`, `QuartzVersionNumber` and the other version symbols | C | Internal composition file, movie track, OpenGL and pixel format functions and private keys of Quartz Composer, and the version symbols of Quartz. |
| Quartz | `BeginTrackingWithEvent`, `DrawCheckerboard`, `getRmax`, `scaleRectToRect` and other names | C | Internal helper functions of Image Kit, Quartz Composer and Quartz Filters. |
| QuartzCore, CoreVideo | `^CVDisplayLink(CreateWithDisplay\|GetCurrentDisplay\|SetPaused...)$`, `^CVImageBuffer(Set...\|Provide...)$`, `^CVOpenGLTexture(BackingImage\|GetSize...)$`, `^kCVPixelBuffer(BytesPerRowKey\|PixelFormatDescriptionKey...)$`, `^kCICVImage...`, the version numbers and others | C | Internal Core Video functions and keys: display link, image buffer and texture internals, backing images and pixel buffer layout keys. |
| QuartzCore | `^CA(InternAtom\|GetDebugFlags\|Point...\|EncodeLayerTreeToFile...)$`, `^CATransform3D\w+_$`, `^kCA(Atom\|Attribute\|Subtype\|Render\|Context)`, the `kCAFilter...` compositing names of `CAFilter` | C | Internal atoms, debug, coding and geometry functions of Core Animation, and the attribute and filter names of its private `CAFilter` class. `kCAFilterLinear` and `kCAFilterNearest` are public and declared. |
| QuartzCore | `^kCAEmitterLayer`, `kCAFilterTrilinear`, `kCATransactionAnimationTimingFunction` | C | Core Animation names that are public only from 10.6. The 10.5 interface does not have them. |
| QuartzCore | `CAContext`, `CAFilter`, `CAPDFLayer`, `CATableLayoutManager` and other classes | class | Internal classes of Core Animation (render contexts, coding, layout managers). |
| QuartzCore | `CAEmitterCell`, `CAEmitterLayer`, `CATransformLayer` | class | Core Animation classes that are public only from 10.6. |
| QuartzCore | `kCIContext...` (not `kCIContextWorkingFormat` and `kCIContextOutputPremultiplied`), private `kCIFormat...` formats, `kCIImage...` video filter and accumulator options, `kCIKernelMessage...`, `kCIPlugIn...` and others | C | Internal context options, pixel formats, image options, kernel messages and plug-in keys of Core Image. |
| QTKit | `^(HY\|Tundra\|QTObjectToken\|QTImageConsumer\|QTImageBuffer\|QTDisplay\|QTSurfaceRenderer\|QTCAImageQueue\|QTCG...)`, the private `QTMovieFrameImage...` options and the GWorld and data handler helpers | C | Internal renderers, image consumers, display, object token and GWorld helpers of QTKit. |
| QTKit | The private `QTMovie...` and `QTTrack...` attributes, notifications and keys (`QTMovieAudioGainAttribute`, `QTTrackMaskAttribute` and others), `QTMovieViewEditable` and other names | C | Private movie and track attributes and notifications. The public ones are declared in `QTMovie.h` and `QTTrack.h`. |
| QTKit | all classes except the 22 public QTKit classes (`QTMovie`, `QTMovieView`, `QTTrack`, the `QTCapture...` classes and others) | class | Internal classes of QTKit: renderers, texture caches, capture devices and enumerators. |
| ScreenSaver | `^(SSD\|SSM)[A-Z]`, `^SSDotMac`, `SSRandomInt`, `SSCenterRectInRect`, `^PhotoRSS` and other names | C | Internal defaults keys, menus, random helpers and photo feed functions of the screen saver engine. The public helpers are inline functions in `ScreenSaverView.h`. |
| ScreenSaver | `^ScreenSaver` but not `ScreenSaverView` and `ScreenSaverDefaults` | class | Internal classes of the screen saver engine and of its preference pane. |
| InstallerPlugins | `^k?IFX`, `^TMC_`, `logdatasource_notify`, `regExCompare` | C | Internal names of the Installer application. |
| InstallerPlugins | `^(IFX\|IA[A-Z])`, `CellImageLayer`, `InstallerTextView` and other classes | class | Internal view and window classes of the Installer application. |
| ScriptingBridge | `^SB(AppContext\|...AppLocator\|Proxy...\|RelativePosition)$` | class | Internal classes of Scripting Bridge (application locators, proxies). |
| JavaScriptCore | `^(KJS_\|WTF\|jscore_\|kjs_)` | C | Internal KJS, WTF and memory introspection functions of JavaScriptCore. |
| LatentSemanticMapping | `LSMMapCreateSRLanguageModel`, `LSMMapCreateTextLanguageModel`, `^LSMTextCreateFromSR` | C | Private functions that connect Latent Semantic Mapping to the speech recognizer. |
| PubSub | `PSAgentFrameworkMain`, the 3 `PS...PublishingProtocol` names, `PSFeedPublishingNotification` | C | The feed agent and the private publishing interface of PubSub. |
| PubSub | `PSAggregate`, `PSPublishedFeed`, `PSUtils` and other classes | class | Internal classes and the private publishing classes of PubSub. |
| QuickLook | `^QL` but not `QLThumbnailRequest...`, `QLPreviewRequest...` and `QLThumbnailImageCreate`; `^kQL` but not the 11 public option and property keys; `QuickLookVersion...`, `gQLCrashReporterInfo` | C | Private Quick Look client, server, icon and drawing interfaces. `QLThumbnail...` and the preview types are public only from 10.6. |
| CalendarStore | all names except the 26 constants of the public headers | C | Internal names of iCal and of the CalDAV, iCalendar and Core Data stores of the framework. |
| CalendarStore | all classes except `CalCalendarStore`, `CalCalendar`, `CalCalendarItem`, `CalEvent`, `CalTask`, `CalAlarm`, `CalAttendee`, `CalRecurrenceRule`, `CalRecurrenceEnd` and `CalNthWeekDay` | class | Internal classes of the CalDAV, iCalendar and Core Data stores. |
| SyncServices | `^ISync(Entity\|Attribute\|Relationship\|EnumValue)_`, `^ISD`, `^ISync(Plan\|Job\|Conflict\|Schema...)`, the description file keys, `^sqlite` and others | C | Apple schema names, the keys of the schema and client description files, and the internals of the sync engine, the conflict resolver and its SQLite store. No public header declares them. |
| SyncServices | `^ISD`, `^ISyncConcrete`, `GraphNode$` and others | class | Internal classes of the sync engine. |
| XgridFoundation | `^XGMessage` | C | Names of the private Xgrid wire protocol. |
| QuickTime | `^Media(ST\|CC)[A-Z]`, `^SH[A-Z][a-z]`, `^Quack[A-Z]` | C | Internal sample table, chunk cache, stream handler and text edit layers of QuickTime. |
| Accelerate, vecLib | alias | C | Other spellings of a declared BLAS, LAPACK or vForce name, for Fortran programs: `DGESV`, `DGESV_` and `dgesv` for `dgesv_`, and `vvsqrtf_` for `vvsqrtf`. A name is an alias when no header declares it, and when it is the same as a declared name in lower case without trailing underscores. |
| QuickTime | `^(WF\|Warhol\|QTVU\|Dbg)[A-Z]` | C | Private file, alias, visual unit and debug layers of QuickTime. |
| QuickTime | `_priv$` | C | Private variants of other QuickTime functions. Only QuickTime, because Kerberos has the public `krb5_mk_priv`. |
| QuickTime | `^Media(...)$`: 145 `Media...` names such as `MediaAddSample`, `MediaGetSample`, `MediaSetDataHandler`, `MediaMoviesTask` | C | Internal media layer of the Movie Toolbox: the calls between a movie, its media and the media handler. `MediaHandlers.h` declares the public `Media...` calls and `Movies.h` declares `MediaDecodeTimeToSampleNum` and the other public ones. |
| QuickTime | `^QTS(Cond\|Mod\|SM\|Log\|Network\|Timer)[A-Z]`, `^QTList[A-Z]`, `^QTSSourcer` but not the 8 public sourcer calls | C | Internal conductor, stream module, log, network, timer and sourcer layers of QuickTime Streaming, and the internal QTList XML lists. |
| QuickTime | `^(AudioContext\|ChannelLayoutAccumulator\|QTSecurityPolicy\|QTMovieStatus\|QTMovieExportSession\|QTUIPanel\|Private\|VisualCompositorVU)[A-Z]`, `^kQT(ClosedCaption\|Subtitle)[A-Z]` and about 50 other names of 10.5 | C | Private layers of QuickTime 7.2 and 7.3: audio contexts, security policy, movie status, export sessions, subtitles, closed captions and profiles. |
| QuickTime | `^QTAudioContext` but not the 4 public calls, `^QTVisualContext...` and `^kQTVisualContext...` names that `Movies.h` does not declare, `^QTVisualGraph[A-Z]`, the entry calls of `QTSampleTable` and 3 other names | C | Private parts of the audio context, visual context and sample table interfaces of QuickTime 7. |
| QuickTime | `^(AudioEngine\|ChannelGuide\|CGFileCache\|CGSubscription\|PluginHelper\|MIMEPrefsUpdater\|QTHashTable\|QTWorkContext\|QTImageQueue\|QTDRMPrivAPI\|QTDebugKeys...)[A-Z]` (26 prefixes) | C | Internal audio engine, channel guide, browser plug-in helper, file cache, hash table, work context, image queue, DRM and debug layers of QuickTime. |
| QuickTime | `New/Dispose/Invoke...UPP` families of internal callbacks (`QTAllocator...`, `QTHash...`, `QTSStreamModule`, `SHSendData` and others), `NewHandleSystemSafe` and 7 other names | C | Callbacks of internal QuickTime layers (allocators, hash tables, data stash, profiles, DRM, stream modules) and internal memory functions. |
| Carbon | `^DrawTheme\w+WithContext$`, `CreateThemeDrawingContextForPort` and 13 other Appearance names, the `EventLoopObserver`, `ThemeTabTitleDrawWithContext` and 4 `TXN...` UPP families | C | Private Appearance Manager calls with a theme drawing context, and private callbacks of the Carbon event loop and MLTE. |
| Carbon | `^TSM` input source, dead key and input mode names, `^TIS(CreateCompressed\|GetAppleKeyLayout\|InputMethodDataFileReader\|WriteKeyLayout)`, 13 `kTIS...` keys | C | Private layers of the Text Services Manager and of Text Input Sources. `TextServices.h` and `TextInputSources.h` declare the public names. |
| Carbon | `TXNBeginPrinting`, `TXNBindObjectToWindowRef` and other `TXN...` names | C | Private printing, binding and callback functions of MLTE. |
| CoreServices | `CFNetDiagnosticCreateBasic`, `CFNetDiagnosticPing` and other `CFNetDiagnostic...` names | C | Private parts of CFNetDiagnostics (`CFNetDiagnosticsPriv.h`). |
| CoreServices | `^(New\|Dispose\|Invoke)NSLX\w*UPP$`, `IsNSLNeighborhoodURL`, `NSLMergeNeighborhoods` and 5 other names | C | Private callbacks and neighborhood URL functions of the NSL. `NSLCore.h` declares the public names. |
| ApplicationServices | `^CGContextGet` but not the 9 public getters, 37 `CGContextSet...` names, other `CGContext...` names, `^kCGContext` but not `kCGContextFilter` | C | Private graphics state, text, filter and window capture calls of CGContext. |
| ApplicationServices | `^CGFont` but not the 30 public names and the `CGFontCache` and `CGFontIndex` layers, `^kCGFontNameKey` | C | Private font database, font key, name table, glyph bitmap and Unicode map calls of CGFont. |
| ApplicationServices | `CGImage...` names (`CGImageEPSRep...`, `CGImageJPEGRep...`, `CGImageReadSession...` and others), `^kCGImageCopyFileSet`, `^kCGImageSource` but not the 7 public keys, `kCGImageWillDeallocate` | C | Private EPS, JPEG, read session, color matching and RAW decoder names of CGImage and ImageIO. |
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
| libapr | `^apr__SHA(256\|384\|512)_`, `^apr_unix_`, `apr_inet_ntop`, `apr_inet_pton` and 4 other names | C | Internal functions of APR: the SHA-2 code of the random functions and the functions of the `include/arch` headers, which are not installed (10.5). |
| libaprutil | `^apu__sdbm_`, `apr_dbd_sqlite3_driver`, `apr_dbm_type_sdbm`, `apr_posix_perms2mode` | C | Internal functions and driver tables of APR-util (`sdbm_private.h`, `apr_dbd_internal.h`, `apr_dbm_private.h`) (10.5). |
| libsvn_* (not the SWIG libraries) | `^svn_..._name__...` (two underscores after the library name), but not `svn_cmdline__getopt_init`, `svn_error__locate` and `svn_sort__hash` | C | Functions that are private to the Subversion libraries (`svn_wc__...`, `svn_fs_fs__...`, `svn_ra_dav__...`). The three names that the public headers declare are not private (10.5). |
| libsvn_subr | `uri_autoescape_chars` | C | Internal table of the URI functions (`path.c`) (10.5). |
| libexpat | `^Xml[A-Z]` | C | Internal functions of expat (`xmltok.h`, `xmlrole.h`). The public names start with `XML_` (10.5). |
| libwrap | `fix_options`, `percent_m`, `skip_ipv6_addrs`, `tcpd_buf`, `main`, `sccsid` | C | Internal functions and variables of tcp_wrappers that `tcpd.h` does not declare (10.5). |
| libffi | `ffi_call_AIX`, `ffi_call_DARWIN`, `ffi_call_SYSV`, `ffi_closure_ASM`, `ffi_closure_helper_DARWIN`, `ffi_prep_args` | C | Assembly and helper functions of the PowerPC and Intel ports of libffi (10.5). |
| libdtrace | `^ctf_` | C | The CTF type library (libctf) in libdtrace. Its headers are not installed (10.5). |
| libdtrace | `Pstate`, `Pstatus`, `Pxlookup_by_addr`, `dtrace_setup`, `dtrace_sprintf` and 5 other names | C | Internal functions of libdtrace and of its libproc layer (`libproc.h`, `dt_impl.h`, `dt_ld.h`) (10.5). |
| libxar | 70 names, such as `xar_file_new`, `xar_prop_serialize`, `xar_gzip_toheap_in`, `xar_1VersionString` | C | Internal functions of libxar (the headers of `xar/lib`, which are not installed) and the version variables that Xcode makes (10.5). |
| Kerberos | 52 names that `krb5.h` and `krb.h` declare only when `KRB5_PRIVATE` or `KRB_PRIVATE` is set (`krb5_free_kdc_rep`, `krb5_send_tgs`, `krb5_set_config_files`, `decomp_ticket`) | C | The build of Kerberos sets these macros. Programs do not. |
| Kerberos | `^(krb5int_\|gssint_\|spnego_gss_\|generic_gss_\|gss_krb5int_\|apple_gss_\|kg_\|asn1\|encode_krb5_\|decode_krb5_\|ccapi_\|cci_\|kipc_\|KLIPC\|com_err_thread_\|krb5_stdcc\|krb5_ser_\|krb5_rc_\|krb5_ktfile\|mit_\|pki[A-Z]\|pkinit_)`, `^krb5_os_` but not `krb5_os_localaddr`, `^krb5_gss_` but not `krb5_gss_register_acceptor_identity` and `krb5_gss_oid_array`, the internal `profile_...` names (`profile_add_node`, `profile_open_file`) | C | Internal layers of Kerberos for Macintosh (`k5-int.h` and the other headers of the build): krb5int, the GSS-API mechanisms (krb5, SPNEGO, mechglue), the ASN.1 encoder, the CCAPI server and IPC, the replay cache, the keytab file, the serializer, crypto, PKINIT and the profile parser. |
| Kerberos | `^krb5_\w+_ops$` and about 60 other `krb5_...` names (`krb5_do_preauth`, `krb5_locate_kdc`, `krb5_max_dgram_size`, `krb5_free_sam_challenge`) | C | Internal functions, operation tables and variables of the krb5 library (`k5-int.h`). |
| Kerberos | `^KP[A-Z]`, `^FSp_`, `^kDefault`, `^kKL`, `des_set_key` and 25 other names, `des_read_pw_string`, `krb524_init_ets`, `krb524_convert_creds_kdc` | C | Internals that the headers of the 10.4 SDK do not declare: KerberosPreferences, the FSSpec calls, the KerberosLogin defaults, the CCAPI glue and the DES and Kerberos 4 internals, and three old names that the headers use only in macros. |
| PCSC | `^(SYS_\|DYN_\|DebugLog\|TP[A-Z]\|tp[_a-z]\|msc[A-Z]\|MSG[A-Z])`, `PCSCVersionNumber`, `PCSCVersionString`, `SCardUnload` and 7 other names | C | Internals of the PC/SC daemon and of the MUSCLE card layer (`sys_generic.h`, `dyn_generic.h`, `debuglog.h`, `tokenfactory.h`, the token parser) and the version symbols of the build. |
| Security | 108 names of the `*Priv.h` headers of 10.4 (`SecKeychainLogin`, `SecCertificateFindByEmail`, `SSLInternalMasterSecret`, `SessionSetDistinguishedUser`), `^SecManifest`, `^SecCertificateRequest`, `checkpw`, `cssmErrorString` | C | Private interfaces of the libsecurity projects of 10.4. The names that the headers of 10.5 make public (`SecCopyErrorMessageString`, `SecTrustSetPolicies` and 7 others) are not in the pattern; they are declared for 10.5. |
| Security | `^(SecCode\|SecStaticCode\|SecRequirement\|SecHost\|kSecCode\|kSecCFError\|kSecGuestAttribute)`, `SecGetRootCode`, `^SecItem(Add\|CopyMatching\|...)$` | C | Code signing and SecItem. Mac OS X 10.5 exports them, but their headers are public only from 10.6. |
| Security | `CMSDecoderGetCmsMessage` and 5 other `CMS...` names, 4 `SecTrustSettings...` names, the keychain item extended attributes, `SecKeychainSetBatchMode` and other names (32 names in all) | C | Private interfaces of 10.5 (`CMSPrivate.h`, `SecTrustSettingsPriv.h`, `SecKeychainItemExtendedAttributes.h` and the other `*Priv.h` headers). |
| SecurityFoundation | all names; all classes except `SFAuthorization` | C, class | The FileVault, certificate authority and certificate assistant layers. The public interface is `SFAuthorization.h`. |
| SecurityInterface | all classes except the 8 classes of the headers (`SFAuthorizationView`, `SFCertificatePanel`, `SFCertificateTrustPanel`, `SFCertificateView`, `SFChooseIdentityPanel`, `SFKeychainSavePanel`, `SFKeychainSettingsPanel`, `SFAuthorizationPluginView`) | class | Parts of the public views and panels: the lock button, the password assistant, the certificate data and the token plug-in support. |
| libSystem | `^(xdr__lu_\w+\|lu_\w+\|LI_\w+\|lookupd_(make_)?query\|libinfoDSmig_\w+\|DSlibinfoMIG\w+\|memberdDSmig_\w+`... and others | C | Internal functions of Libinfo: the lookupd and DirectoryService clients, the asynchronous lookups of the private netdb_async.h and the resolver helpers. |
| libSystem | `^(xdr_(keydat\|valdat\|x_passwd\|yppasswd)\|ypresp_(allfn\|data)\|set_rpc_maxgrouplist\|svc_maxfd`... and others | C | BSD, RPC and NIS functions that the Darwin headers of the release (Libc and Libinfo) do not declare. |
| libSystem | `^((?!mach_msg_trap$\|task_self_trap$)\w+_trap\|host_self\|mach_init_\w+\|mig_init\|mig_fork_child`... and others | C | Internal Mach, kernel and threading interfaces of libSystem: the system call traps, the MIG stubs of the exception and notification servers, the old cthreads and the thread work queues. |
| libSystem | `^(malloc_(check_\w+\|debug\|debug_flags\|error\|freezedry\|jumpstart\|logger\|num_zones\|singlethreaded`... and others | C | The debug globals of malloc and the internal scalable zone (malloc.c, scalable_malloc.c, stack_logging.h). |
| libSystem | `^NX(AddRegion\|ChangeBuffer\|Close\|CloseMemory\|CreateChildZone\|DefaultRead\|DefaultWrite\|Fill\|Flush`... and others | C | The NeXTSTEP streams and character class functions (streams.h, NXCType.h), which the SDK does not have. |
| libSystem | `^((Sin\|Cos\|Cot\|Tan\|Tanh\|Trig\|asin\|atan)(Coeff16Entry\|CoeffEntry\|Coeff\|TblEntry\|Tbl\|tblEntry)\|atanCore(Inv)?)$` | C | Internal coefficient tables of the math library. |
| libSystem | `^(CC_(MD4\|MD5\|SHA1)_Transform\|CC_CAST_\w+\|CC_DES_\w+\|CC_RC4(_set_key)?\|aes_\w+\|cast_cc_\w+`... and others | C | Internal functions and tables of CommonCrypto (the block functions of the digests, the cipher cores and the AES tables). |
| libSystem | `^(ATP(getreq\|getrsp\|sndreq\|sndrsp)\|ATgetmsg\|ATputmsg\|ATsocket)$` | C | The AppleTalk transport calls of libSystem; programs use AppleTalk.framework. |
| libSystem | `^(DNSService\w+_rpc\|DNSServiceDiscovery(LookupServer\|Reply_server(_routine)?)`... and others | C | The MIG stubs of the DNSServiceDiscovery and dns_sd clients. |
| libSystem | `^(UNC[A-Z]\w+\|kUNC\w+Key)$` | C | The old user notification interface of the kernel (UNCUserNotification.h); programs use CFUserNotification. |
| libSystem | `^(acl_(delete_fd_np\|delete_file_np\|delete_link_np\|set_link_np\|valid_link)\|asl_(msg_cmp`... and others | C | Private functions of the ACL, ASL, copyfile, notify and membership interfaces (asl_private.h, notify_private.h, membershipPriv.h) and ACL functions that sys/acl.h does not declare. |
| libSystem | `^(launchd_\w+\|launch_data_(array_pop_first\|pack\|unpack)\|bootstrap_(look_up2\|look_up_per_user`... and others | C | Private functions of launchd (launch_priv.h, bootstrap_priv.h, vproc_priv.h) and of dyld (dyld_priv.h). |
| libobjc | `^(NX(Compare\|Count\|Create\|Free\|Reset)MapTable\w*\|NXMap(Get\|Insert\|Member\|Remove)\|NX(Init`... and others | C | The map tables of objc4 (maptable.h), which the build installs in /usr/local/include, not in the SDK. |
| libobjc | `^(do_not_remove_this_dummy_function\|instrumentObjcMessageSends\|objc_assign_\w+_(generic\|CF)`... and others | C | Internal functions of the Objective-C runtime: the write barrier and collector variants of the garbage collector, the property accessors that the compiler calls and the messengers of the runtime pages. |
| libedit | `^((c\|ce\|ch\|cv\|ed\|em\|vi\|key\|map\|parse\|prompt\|re\|search\|sig\|term\|tty\|hist\|fn\|libedit)_\w+`... and others | C | Internal functions of libedit (the editor commands, the terminal, key map and tty layers and its own copies of the vis functions); the 10.5 library exports all of its functions. |
| libedit | `^(history_(expansion_char\|inhibit_expansion_function\|no_expand_chars\|subst_char)\|rl_(catch_signals`... and others | C | Variables of the readline emulation that readline.h of libedit does not declare. |
| libncurses | `^SP$` | C | The current screen of ncurses, which only the private curses.priv.h declares. |
| libresolv | `^(res_9_(dst_\w+\|freeupdrec\|get_nsaddr\|key_file_fmt_str\|mkupdrec\|nmkupdate\|nsend_2\|nupdate`... and others | C | Internal functions of libresolv: the DNSSEC key code (dst.h), dynamic update, the client and interrupt functions of res_private.h and the asynchronous and server list functions of dns_private.h. |
| libcupsimage | `^(Image[A-Z]\w+\|sgi(Close\|GetRow\|Open\|OpenFile\|PutRow))$` | C | The image library of the CUPS 1.1 filters and the SGI image functions; their header (filter/image.h) needs the config.h of the CUPS build and is not in the SDK. CUPS 1.2 renamed the public functions (cupsImage..., cups/image.h). |
| libcups | `^cups_strcpy$` | C | An internal string function of CUPS (string.h of the CUPS sources). |
| IOKit | `^((?!IOAccelFindAccelerator$)IOAccel\w+\|IOHID(Event\|EventQueue\|EventSystem\|EventSystemClient`... and others | C | Private functions of IOKitUser: the accelerator surfaces (IOAccelSurfaceControl.h), the private HID event system, the graphics, power management and power source functions of IOGraphicsLibPrivate.h, IOPMLibPrivate.h, IOPMUPSPrivate.h and IOPowerSourcesPrivate.h, IOKitLibPrivate.h, the MIG stubs of iokitmig.defs of 10.5, the old connection functions of 10.0 and the kext tool helpers. |
| IOKit | `^IOCreateDisplayInfoDictionary$` | C | The old name of IODisplayCreateInfoDictionary; IOGraphicsLib.h gives it as a macro. |
| IOBluetooth | `^(IOBluetooth(AllowRoleSwitchForDevice\|AudioDeviceIsRunning\|ClearCachedValues`... and others | C | Private functions of IOBluetooth that IOBluetoothUserLib.h and OBEXBluetooth.h do not declare: the local and remote device commands of the Bluetooth preferences and daemon, the channel rules, the serial port, headset and PAN configuration, the SCO audio device and the C interface of OBEXFileTransferServices. |
| IOBluetooth | `^(IOBluetooth(AutomaticDeviceSetup\|Controller\|DeviceDiscovery\|DeviceInfoGatherer\|DeviceManager`... and others | class | Private classes of IOBluetooth that are not in the IOBluetooth class references of 10.4 and 10.5 (controllers, device managers, serial port, hands-free and the OBEX file transfer helpers). |
| IOBluetoothUI | `^(IOBluetooth(AlertHCIControllerPublished\|AlertHCIPowerStateOn\|DecodeManufacturerName`... and others | C | Private functions of IOBluetoothUI: string helpers, alerts and callbacks that IOBluetoothUIUserLib.h does not declare. |
| IOBluetoothUI | `^(IOBluetooth(DeviceImageVault\|DeviceInquiryTableView\|HardwareValidation\|PasskeyWindowController`... and others | class | Private classes of IOBluetoothUI (the concrete controllers behind the public panel classes, and their views and helpers). |
| XgridFoundation | `^(Db(Blob\|DateTime\|Integer\|RowId\|RowIdType\|String)\|XGConnectionMIMEUtilities_(GetCipherFromString`... and others | C | Internal functions and variables of XgridFoundation: the MIME and MD5 helpers of the connection, the logger, the agent and controller code of the 10.5 framework and the version symbols. |
| XgridFoundation | `^(XG(Agent\|CachedFile\|Log\|Logger\|PrivateConnection\|TarWrapper))$` | class | Classes that are not in the class list of the Xgrid Foundation reference. |
| libpam | `^pam_misc_copy_env$` | C | Pam_misc.h says that it no longer declares this function; programs use pam_getenvlist. |
| libsasl2 | `^sasl_config_(getstring\|init)$` | C | Internal configuration functions of Cyrus SASL (config.c). |
| libpcap | `^(pcap_(alloc\|realloc\|free\|close_common\|lex_destroy\|lineno\|version\|(get\|set)_(debug\|in\|out\|lineno)`... and others | C | Internal functions of libpcap: the filter lexer that flex makes, the memory and close helpers and the version string of pcap-int.h. |
| libipsec | `^ipsec_dump_policy_withports$` | C | An internal function of libipsec that the racoon tools use; ipsec.h does not declare it. |
| libbz2 | `^BZ2_(blockSort\|bsInitWrite\|bz__AssertH__fail\|compressBlock\|crc32Table\|decompress\|hbAssignCodes`... and others | C | Internal functions and tables of bzip2 (bzlib_private.h). |
| libiconv, libcharset | `^(iconv\|iconv_open\|iconv_close\|iconvctl\|iconvlist\|iconv_canonicalize)$` | C | The plain names of the libiconv functions; iconv.h and localcharset.h rename them to libiconv... and libcharset... names, which they declare. |
| libiconv, libcharset | `^(aliases2?_lookup\|utf8_(decodestr\|encodestr)\|utf_extrabytes\|lib(iconv\|charset)_relocate)$` | C | Internal functions of libiconv: the alias tables, the UTF-8 helpers of Apple and the relocation helper. |
| Cocoa, AppKitScripting, Scripting, InputMethodKit | `^(Cocoa\|NSAppKitScripting\|NSScripting\|IMKInputMethodKit)Version(Number\|String)$` | C | The version symbols that the build of the framework makes; no header declares them. |
| vecLib | `^InitMachOLib$` | C | The initialization routine of the vecLib library. |
| libAPSimple, libgermantok, liblangid | `^(APShimEnableWPAEnterprise\|germantok_tokenize\|langid_\w+\|textcat_(Classify\|Init))$` | C | Private libraries of Mac OS X 10.5 (the AirPort shim and the language identification and German tokenizer of Spotlight); the SDK has no headers for them. |
| libutil | `^(freemntopts\|getmnt_silent\|getmntoptnum\|getmntopts\|getmntoptstr\|humanize_number\|pidfile_(close`... and others | C | Libutil of Mac OS X 10.5, whose headers (libutil.h, mntopts.h) the build installs in /usr/local/include, not in the SDK. |
| OpenAL | `^(alBufferDataStatic\|alMacOSX(Get)?RenderChannelCount\|alSet(Double\|Integer)\|alcASA(Get`... and others | C | The Mac OS X extensions of OpenAL, which programs get with alGetProcAddress or alcGetProcAddress (MacOSX_OALExtensions.h gives only their pointer types), and internal setters. |
| DiscRecordingUI | `^(DRDeviceArrayController\|DRDeviceChooser\|DRDeviceChooserCell\|DRDeviceFilter`... and others | class | Private classes of DiscRecordingUI behind the public panels. |
| DiscRecordingUI | `^DRMediaEraseControllerDidFailToEjectNotification$` | C | A notification of the private DRMediaEraseController class. |
| CoreMIDI | `^(MIDIConfig(CheckVirginState\|Delete\|Duplicate\|Exists\|GetCurrent\|GetList\|Install\|New\|Rename)`... and others | C | Private functions of the MIDI configuration and device database of the Audio MIDI Setup application. |
| AGL | `^agl(ChoosePixelFormat\|Configure\|CreateContext\|CreatePixelFormat\|QueryRendererInfo)CFM$` | C | The variants of the AGL functions for CFM programs, which the CFM glue calls. |
| libcurl | `^tftp_set_timeouts$` | C | An internal function of the TFTP code of curl 7.16 (tftp.c); no header declares it. |
| libsqlite3 | `^sqlite3_(io_trace\|mallocHasFailed)$` | C | Internal names of SQLite 3.4 (sqliteInt.h): the I/O trace hook and the malloc failure test. |
| libiodbcinst | `^iodbcinst_version$` | C | The version string of the iODBC installer library; no header declares it. |
| AppleTalk | `^(ASYNCread_complete\|asp_init\|aurpd\|at_(open_dev\|savecfgdefaults\|send_nowait_request\|send_request`... and others | C | Internal functions and variables of the AppleTalk library that the appletalk, atlookup and atprint tools use: the stack configuration, the routing seeds, the device calls and the PAP state. |
| InputMethodKit | `^(asl_(init\|stop)\|kCandidateWindowFudgeFactor\|kEventPending\|InputMethodServer(ControllerClass`... and others | C | Internal names of Input Method Kit: its log helpers, the layout and event values of the candidate window and the names of the Info.plist keys, which an input method uses as strings. |
| InputMethodKit | `^(BorderlessWindow\|IMCandidate\w*\|IMKMultiCandidates\|IMKNodeInformation\|IMKPreferences`... and others | class | Internal classes of Input Method Kit: the views and windows of the candidate panel and the connection to the input method server. |
| Collaboration | `^(Sidebar(AddressBook\|NetworkGroups\|NetworkUsers\|UsersGroups)\|Sort(ABGroupsByName`... and others | C | Internal functions and variables of the identity picker: its sidebar and sort helpers. |
| Collaboration | `^(CBIdentityQuery\|IdentityDataSource\|IdentityPickerInfo\|ListObject\|SidebarDataSource)$` | class | Internal classes of the Collaboration framework that the identity picker uses; no header declares them. |
| CoreAudioKit | `^AUGenericViewFactory$` | class | The internal factory class of the generic view of Core Audio Kit. |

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

## Public gaps

This list shows, for each framework, the largest groups of exported
names that no header declares and that `PRIVATE` does not remove
(`--missing`, 10.4 PowerPC). Use it to select the next header work.
Some groups still contain private names (see the notes). Examine each
group before you write a header, and add a `PRIVATE` pattern for the
private groups.

| Framework | Missing | Largest groups | Notes |
| --- | ---: | --- | --- |
| QuickTime | 1215 | `Media...AudioContext`/`VisualContext` 10, `QTSStatusH...` 16, `QTAudioContext...` 8, many small groups | No published prototypes are known for most of them; some are possibly private. |
| ApplicationServices | 1166 | `kATSValidationRule...` 10, `kCTFontTable...` 8, `CGPatternGet...` 8, `PMPrinterSet...` 6, many small groups | The CoreText names are public only on 10.5 (declared for 10.5). The rest are probably private or later API. |
| Carbon | 376 | `MChannel...` 7, `ICASharedMemory...` 4, `SetKeyboardEventKey...` 3, `HITheme...` text functions | `HIThemeGetTextColorForThemeBrush` and `HIThemeSetTextStroke` have no known prototype. |
| CoreServices | 408 | `kCFStreamProperty...` 4, `OTSet...`/`OTInit...` 8, `CFHTTPConnection...` 4, `kWSAuth...` 3 | Mostly private CFNetwork and Open Transport names. |
| libSystem | 408 | `xdr__lu_...` 31, private `notify...` 12, `malloc_zones` and other malloc globals 12, `CC_..._Transform` 3 | Probably all private (lookupd internals, `notify_private.h`, malloc debug globals). |
| Security | 108 | `SecKeychain...` and `SecCertificate...` of the 10.4 `*Priv.h` headers | Private on 10.4; the names that 10.5 makes public are declared for 10.5. |
| IOBluetooth | 181 | `IOBluetooth...` C functions, `OBEXFileTransferServices...` 32, `IOBluetooth...` classes 20 | The `IOBluetooth...` names and classes that are left are probably private. No public C header for `OBEXFileTransferServices...` is known; the Objective-C class is declared. |
| IOKit | 77 | `IOAccel...` 21, `IOPM...` 12, `IOPS...` 3 | `IOAccel` is in the Kernel headers (`IOAccelSurfaceConnect.h`); public status is not sure. |
| libcrypto | 39 | `ec_GFp_simple_...` 14, `des_...` 13, `EVP_..._cfb` 10, `crypt`, `ftime` | Not real gaps. The headers are the same OpenSSL 0.9.7 headers as in Apple's SDK. The `EVP_..._cfb` and `des_...` names are macros there too, the `ec_GFp_simple_...` names are internal (`ec_lcl.h`), and `crypt` and `ftime` are in the C library headers. Apple's measurement counts names in the header text, thus it counts them. |

The public parity of 10.4 counts a name as declared when it is in the
text of Apple's headers. A measurement of Apple's 10.4 SDK found where
the last 105 missing names of 10.4 are. Only 11 are declarations. The
others are in comments (35), macros (21), `@class` lines or ivar types
(29), other text (7) and code that is turned off (2). Of the 11
declarations, `crypt` and `ftime` are in the C library headers, which
this SDK also declares. The SDK now declares the other 9
(`PBXLockRangeSync` and the other byte-range lock functions,
`UnsignedFixedMulDiv`, three DVDPlayback button functions and
`ATLU_DestroyThreadMemory`).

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
| SecurityFoundation, SecurityInterface | Written | Done (10.3 to 10.5) |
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
| QuartzCore, Quartz (PDFKit, QuartzComposer), CoreData | Written | Done (with ImageKit, QuartzFilters and QCCompositionLayer of 10.5) |
| Accelerate, vecLib, vImage | Written (BLAS from the CBLAS standard); LAPACK made from CLAPACK | Yes (the other exports are Fortran aliases and private names) |
| WebKit | Written | Done (no npapi or npruntime) |
| The other Cocoa frameworks (AddressBook, Automator, DiscRecording, DVDPlayback, ExceptionHandling, IOBluetooth, InstantMessage, Message, OSAKit, PreferencePanes, SyncServices, XgridFoundation and others) | Written | Done |
| Kernel.framework | Darwin (xnu, IOKit families) | Done for 10.4 (xnu-792.25.20); no 10.5 headers |

## Coverage of 10.4 (PowerPC)

<!-- parity table start -->
| Framework or library | Headers | Exported | Declared | Parity | Private | Public parity |
| --- | --- | ---: | ---: | ---: | ---: | ---: |
| Accelerate.framework | yes | 7075 | 2566 | 36% | 4492 | 99% |
| AddressBook.framework | yes | 363 | 191 | 52% | 172 | 100% |
| AGL.framework | yes | 71 | 62 | 87% | 9 | 100% |
| AppKit.framework | yes | 2477 | 1475 | 59% | 985 | 98% |
| AppKitScripting.framework | no | 2 | 0 | 0% | 2 | - |
| AppleScriptKit.framework | yes | 120 | 2 | 1% | 118 | 100% |
| AppleShareClient.framework | no | 14 | 0 | 0% | 4 | 0% |
| AppleShareClientCore.framework | no | 44 | 0 | 0% | 39 | 0% |
| AppleTalk.framework | yes | 104 | 40 | 38% | 64 | 100% |
| ApplicationServices.framework | yes | 7247 | 2853 | 39% | 4359 | 98% |
| AudioToolbox.framework | yes | 259 | 218 | 84% | 38 | 98% |
| AudioUnit.framework | yes | 35 | 32 | 91% | 0 | 91% |
| Automator.framework | yes | 83 | 3 | 3% | 80 | 100% |
| Carbon.framework | yes | 3516 | 2672 | 75% | 840 | 99% |
| Cocoa.framework | yes | 2 | 0 | 0% | 2 | - |
| CoreAudio.framework | yes | 54 | 40 | 74% | 3 | 78% |
| CoreAudioKit.framework | yes | 1 | 1 | 100% | 0 | 100% |
| CoreData.framework | yes | 46 | 44 | 95% | 2 | 100% |
| CoreFoundation.framework | yes | 1046 | 866 | 82% | 180 | 100% |
| CoreMIDI.framework | yes | 127 | 113 | 88% | 13 | 99% |
| CoreMIDIServer.framework | yes | 128 | 124 | 96% | 4 | 100% |
| CoreServices.framework | yes | 3064 | 2173 | 70% | 880 | 99% |
| DirectoryService.framework | yes | 95 | 95 | 100% | 0 | 100% |
| DiscRecording.framework | yes | 867 | 694 | 80% | 173 | 100% |
| DiscRecordingUI.framework | yes | 28 | 25 | 89% | 3 | 100% |
| DiskArbitration.framework | yes | 131 | 78 | 59% | 53 | 100% |
| DrawSprocket.framework | yes | 36 | 34 | 94% | 2 | 100% |
| DVComponentGlue.framework | yes | 25 | 21 | 84% | 4 | 100% |
| DVDPlayback.framework | yes | 200 | 113 | 56% | 84 | 97% |
| ExceptionHandling.framework | yes | 5 | 5 | 100% | 0 | 100% |
| ForceFeedback.framework | yes | 20 | 20 | 100% | 0 | 100% |
| Foundation.framework | yes | 984 | 583 | 59% | 383 | 97% |
| FWAUserLib.framework | yes | 83 | 82 | 98% | 0 | 98% |
| GLUT.framework | yes | 189 | 188 | 99% | 0 | 99% |
| ICADevices.framework | yes | 176 | 42 | 23% | 134 | 100% |
| InstallerPlugins.framework | yes | 9 | 6 | 66% | 3 | 100% |
| InstantMessage.framework | yes | 150 | 23 | 15% | 127 | 100% |
| IOBluetooth.framework | yes | 1056 | 297 | 28% | 751 | 97% |
| IOBluetoothUI.framework | yes | 29 | 14 | 48% | 15 | 100% |
| IOKit.framework | yes | 601 | 307 | 51% | 291 | 99% |
| JavaEmbedding.framework | no | 26 | 0 | 0% | 26 | - |
| Kerberos.framework | yes | 588 | 549 | 93% | 36 | 99% |
| LDAP.framework | yes | 217 | 217 | 100% | 0 | 100% |
| Message.framework | yes | 406 | 6 | 1% | 399 | 85% |
| OpenAL.framework | yes | 77 | 75 | 97% | 2 | 100% |
| OpenGL.framework | yes | 1471 | 963 | 65% | 494 | 98% |
| OSAKit.framework | yes | 111 | 14 | 12% | 93 | 77% |
| PCSC.framework | yes | 149 | 60 | 40% | 89 | 100% |
| PreferencePanes.framework | yes | 86 | 3 | 3% | 83 | 100% |
| Python.framework | yes | 909 | 803 | 88% | 102 | 99% |
| QTKit.framework | yes | 355 | 169 | 47% | 183 | 98% |
| Quartz.framework | yes | 353 | 64 | 18% | 269 | 76% |
| QuartzCore.framework | yes | 531 | 244 | 45% | 286 | 99% |
| QuickTime.framework | yes | 4457 | 2695 | 60% | 1748 | 99% |
| ScreenSaver.framework | yes | 31 | 3 | 9% | 28 | 100% |
| Scripting.framework | no | 2 | 0 | 0% | 2 | - |
| Security.framework | yes | 1073 | 954 | 88% | 118 | 99% |
| SecurityFoundation.framework | yes | 16 | 1 | 6% | 15 | 100% |
| SecurityInterface.framework | yes | 22 | 7 | 31% | 14 | 87% |
| SyncServices.framework | yes | 440 | 32 | 7% | 408 | 100% |
| SystemConfiguration.framework | yes | 486 | 400 | 82% | 86 | 100% |
| Tcl.framework | yes | 970 | 897 | 92% | 73 | 100% |
| Tk.framework | yes | 924 | 665 | 71% | 258 | 99% |
| TWAIN.framework | yes | 1 | 1 | 100% | 0 | 100% |
| vecLib.framework | yes | 1 | 0 | 0% | 1 | - |
| WebKit.framework | yes | 238 | 131 | 55% | 107 | 100% |
| XgridFoundation.framework | yes | 248 | 49 | 19% | 188 | 81% |
| libbsm | yes | 97 | 90 | 92% | 7 | 100% |
| libbz2 | yes | 35 | 24 | 68% | 11 | 100% |
| libcharset | yes | 3 | 2 | 66% | 1 | 100% |
| libcrypto | yes | 2681 | 2423 | 90% | 219 | 98% |
| libcups | yes | 147 | 146 | 99% | 1 | 100% |
| libcupsimage | yes | 48 | 6 | 12% | 42 | 100% |
| libcurl | yes | 213 | 46 | 21% | 167 | 100% |
| libedit | yes | 111 | 100 | 90% | 11 | 100% |
| libexslt | yes | 13 | 13 | 100% | 0 | 100% |
| libform | yes | 80 | 80 | 100% | 0 | 100% |
| libiconv | yes | 16 | 7 | 43% | 6 | 70% |
| libiodbc | yes | 150 | 149 | 99% | 1 | 100% |
| libiodbcinst | yes | 29 | 28 | 96% | 1 | 100% |
| libipsec | yes | 4 | 4 | 100% | 0 | 100% |
| libmenu | yes | 64 | 64 | 100% | 0 | 100% |
| libncurses | yes | 422 | 421 | 99% | 1 | 100% |
| libobjc | yes | 128 | 99 | 77% | 29 | 100% |
| libpam | yes | 39 | 38 | 97% | 0 | 97% |
| libpanel | yes | 15 | 15 | 100% | 0 | 100% |
| libpcap | yes | 140 | 55 | 39% | 84 | 98% |
| libresolv | yes | 176 | 133 | 75% | 43 | 100% |
| libsasl2 | yes | 60 | 58 | 96% | 2 | 100% |
| libsqlite3 | yes | 469 | 94 | 20% | 375 | 100% |
| libssl | yes | 326 | 195 | 59% | 127 | 97% |
| libSystem | yes | 2753 | 2350 | 85% | 399 | 99% |
| libtcl8 | yes | 795 | 418 | 52% | 375 | 99% |
| libtidy | yes | 312 | 291 | 93% | 21 | 100% |
| libxml2 | yes | 1564 | 1541 | 98% | 23 | 100% |
| libxslt | yes | 228 | 225 | 98% | 3 | 100% |
| libz | yes | 51 | 51 | 100% | 0 | 100% |
| **All** | | 55919 | 34270 | 61% | 21366 | 99% |
<!-- parity table end -->
