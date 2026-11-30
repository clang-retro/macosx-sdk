#!/usr/bin/env python3
"""Measure how much of the interface of each framework the headers declare.

    parity.py [--release 10.4] [--arch ppc] [--clang clang] [--update FILE]
              [--missing FRAMEWORK] [--private [FRAMEWORK]]

The script reads the export file of the release. For each public
framework and library it counts the exported C functions and variables
and the exported Objective-C classes. Then it preprocesses the headers of
the framework with clang and counts the names that the headers declare.

The result is a table: one row for each framework, with the number of
exported names, the number of declared names and the percentage. The
libraries also export private names (see PRIVATE). The table also gives
the number of private names and the public parity: the percentage
without the private names. With --missing, the script prints the public
exported names of one framework that no header declares. With
--private, it prints the private names that the public parity excludes,
and the reason for each.

The headers come from this repository (include/ and frameworks/). The
script does not need a built sysroot or the stub libraries.
"""

import argparse
import glob
import os
import re
import shutil
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import exports  # noqa: E402

HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# The headers of /usr/lib libraries: the library base name, then the
# headers that declare its interface.
USR_LIB_HEADERS = {
    "libSystem": ["stdio.h"],
    "libobjc": ["objc/objc-runtime.h", "objc/objc-class.h", "objc/objc-load.h",
                "objc/objc-exception.h", "objc/objc-sync.h", "objc/hashtable.h"],
    "libz": ["zlib.h"],
    "libbz2": ["bzlib.h"],
    "libiconv": ["iconv.h"],
    "libcharset": ["libcharset.h"],
    "libxml2": ["libxml2/libxml/*"],
    "libxslt": ["libxslt/*"],
    "libexslt": ["libexslt/*"],
    "libcrypto": ["openssl/*"],
    "libssl": ["openssl/*"],
    "libcurl": ["curl/*"],
    "libncurses": ["ncurses.h", "term.h"],
    "libform": ["form.h"],
    "libmenu": ["menu.h"],
    "libpanel": ["panel.h"],
    "libedit": ["histedit.h", "readline/readline.h", "readline/history.h"],
    "libpam": ["pam/pam_appl.h", "pam/pam_modules.h", "pam/pam_misc.h", "pam/pam_client.h"],
    "libpcap": ["pcap.h"],
    "libsqlite3": ["sqlite3.h"],
    "libsasl2": ["sasl/sasl.h"],
    "libtidy": ["tidy/tidy.h", "tidy/buffio.h"],
    "libiodbc": ["sql.h", "sqlext.h", "iodbcext.h"],
    "libiodbcinst": ["iodbcinst.h"],
    "libcups": ["cups/cups.h", "cups/ppd.h", "cups/http.h", "cups/ipp.h",
                "cups/language.h", "cups/md5.h"],
    "libcupsimage": ["cups/raster.h"],
    "libbsm": ["bsm/libbsm.h"],
    "libpcap": ["pcap.h", "pcap-namedb.h"],
    "libresolv": ["resolv.h", "arpa/nameser.h"],
    "libipsec": ["netinet6/ipsec.h"],
    # Tcl 8.3. Its public interface is a part of the Tcl 8.4 interface
    # of Tcl.framework, thus the framework headers measure it.
    "libtcl8": ["Tcl.framework/tcl.h"],
}

# Extra compiler flags for /usr/lib libraries. FW is replaced with the
# Frameworks folder.
LIB_FLAGS = {
    "libtcl8": ["-DMAC_OSX_TCL", "-IFW/Tcl.framework/Headers"],
}

# Libraries of /usr/lib that Apple's SDK does not give headers for.
NO_HEADERS = {
    "libBSDPClient", "libDHCPServer", "libPrintServiceQuota", "libXplugin",
    "libalias", "libauto", "libgcc_s", "libgimpprint", "libicucore", "libmx",
    "libnetsnmp", "libnetsnmpagent", "libnetsnmphelpers", "libnetsnmpmibs",
    "libruby", "libstdc++", "libmathCommon", "libtclsqlite3",
    "libwx_macud", "libwx_macud_gizmos", "libwx_macud_gl", "libwx_macud_ogl",
    "libwx_macud_stc",
}

# Frameworks whose umbrella header has another name than FRAMEWORK.h.
# Extra compiler flags for frameworks whose headers include each other
# by short names. FW is replaced with the Frameworks folder.
FLAGS = {
    "Tcl": ["-DMAC_OSX_TCL", "-IFW/Tcl.framework/Headers"],
    "Tk": ["-DMAC_OSX_TCL", "-DMAC_OSX_TK", "-IFW/Tcl.framework/Headers",
           "-IFW/Tk.framework/Headers"],
}

# Extra compiler flags for a framework on one architecture. The vector
# interfaces of vecLib and vImage need AltiVec on PowerPC.
ARCH_FLAGS = {
    ("Accelerate", "ppc"): ["-maltivec"],
    ("vecLib", "ppc"): ["-maltivec"],
}

UMBRELLAS = {
    "AppKit": ["AppKit.h", "psops.h"],
    "OpenGL": ["OpenGL.h", "gl.h", "glext.h", "glu.h"],
    "GLUT": ["glut.h"],
    "AGL": ["agl.h", "aglRenderers.h"],
    "Kerberos": ["Kerberos.h", "gssapi.h", "gssapi_krb5.h", "krb.h", "KClient.h"],
    "Python": ["Python.h"],
    "Tcl": ["tcl.h"],
    "Tk": ["tk.h", "tkIntXlibDecls.h", "tkMacOSX.h"],
    "OpenAL": ["al.h", "alc.h", "alut.h"],
    "LDAP": ["ldap.h", "lber.h"],
    "PCSC": ["winscard.h", "wintypes.h", "musclecard.h"],
    "IOKit": ["IOKitLib.h", "IOCFPlugIn.h", "IOCFBundle.h", "IOCFURLAccess.h",
              "IODataQueueClient.h", "hid/IOHIDLib.h", "usb/IOUSBLib.h",
              "pwr_mgt/IOPMLib.h", "ps/IOPowerSources.h", "ps/IOPSKeys.h",
              "graphics/IOGraphicsLib.h", "kext/KextManager.h",
              "network/IONetworkLib.h", "firewire/IOFireWireLib.h",
              "scsi/SCSITaskLib.h", "audio/IOAudioLib.h", "hidsystem/IOHIDLib.h",
              "hidsystem/event_status_driver.h", "IOCFSerialize.h", "IOCFUnserialize.h",
              "iokitmig.h", "i2c/IOI2CInterface.h"],
    "DirectoryService": ["DirectoryService.h"],
    "Security": ["Security.h", "AuthSession.h", "AuthorizationPlugin.h", "SecAsn1Coder.h",
                 "asn1Templates.h", "X509Templates.h", "certExtensionTemplates.h",
                 "csrTemplates.h", "keyTemplates.h", "nameTemplates.h", "ocspTemplates.h",
                 "osKeyTemplates.h", "SecCmsBase.h", "SecCmsContentInfo.h",
                 "SecCmsDecoder.h", "SecCmsDigestContext.h", "SecCmsDigestedData.h",
                 "SecCmsEncoder.h", "SecCmsEncryptedData.h", "SecCmsEnvelopedData.h",
                 "SecCmsMessage.h", "SecCmsRecipientInfo.h", "SecCmsSignedData.h",
                 "SecCmsSignerInfo.h", "SecSMIME.h"],
    "JavaVM": ["jni.h"],
    "WebKit": ["WebKit.h", "CarbonUtils.h", "HIWebView.h"],
}


# Private names. Each entry is (groups, kind, pattern, reason). GROUPS is
# a tuple of framework and library names, or None for all of them. KIND
# is "c" for C functions and variables or "class" for Objective-C
# classes. PATTERN is a regular expression for re.search, or ALIAS.
# REASON tells why the names are private; docs/parity.md gives it too.
#
# A name that a header declares is never private: the patterns only
# remove exported names that no header declares. Add a pattern only when
# a sample of the exported names (parity.py --private) shows that it
# matches private names only.
#
# Names with a leading underscore in C (symbols that start with "__")
# are not counted at all (see classify).
ALIAS = "alias"

PRIVATE = [
    (None, "class", r"^_",
     "Objective-C classes with a leading underscore are private by convention"),
    (None, "class", r"^NSCF",
     "toll-free bridged CoreFoundation classes; programs use the NS classes"),
    (None, "class", r"Private$",
     "classes that hold the private state of a public class"),
    (("ApplicationServices",), "c", r"^CGS[A-Z]",
     "private interface of the window server (CoreGraphics Services)"),
    (("ApplicationServices",), "c", r"^CPS[A-Z]",
     "private interface of the process manager (CoreProcesses)"),
    (("ApplicationServices",), "c", r"^(FO|LLC|OFA)[A-Z]",
     "private font object, line layout and font access layers of ATS"),
    (None, "c", r"^[A-Za-z]\w*?[A-Za-z0-9]__(F[A-Za-z]|C?\d|Q\d|t\d)",
     "C++ functions and methods (GCC 2 name mangling); they are not C names"),
    (None, "class", r"(IVars|Ivars|Internal|Auxiliary|PrivateData|Vars)$",
     "classes that hold the private state of a public class"),
    (("ApplicationServices",), "c",
     r"^CG(GState|GStack|ContextDelegate|ColorTransform|FontCache|RenderingState|"
     r"PixelAccess|XCoreImage|CFilter|CMSInterface|CMSUtils|Coverage|Clip|SoftMask|"
     r"Container|Style|CFArray|CFDictionary|DisplayList|FontIndex|"
     r"Glyph(Entry|Set|Lock|Bitmap|Get|Compact)|TriangleMesh|Blt|AccessSession|"
     r"ImagePlugin|FallbackDelegate|NotificationCenter|Digester|Cryptor|Dash|Cache|"
     r"CMap|FDF|Form|Encoding|BaseEncoding|"
     r"PDF(RState|GState|RenderingState|TextObject|DrawingContext|Font|TextString|"
     r"XRef|XObject|SoftMask|Pattern|TextExtractor|Resources|UnicodeVector|"
     r"EncodingVector|Encoding|CIDSystemInfo|CIDToGlyph|TextLayout|Outline|Group|"
     r"CMap|ObjectStream|Form|State|Source|Destination|Advances|Base14|Image|TextRun|"
     r"Get(Unicode|Unichar|Name|Base))|X[A-Z])",
     "internal objects of CoreGraphics (graphics state, clip, PDF parser, "
     "font cache, color transforms and others)"),
    (("ApplicationServices",), "c",
     r"^kCG(S|X)[A-Z]|^kCG(ContextFilter|ColorTransform|CFilter)[A-Z]",
     "constants of the window server and of the internal CoreGraphics filters"),
    (("ApplicationServices",), "c", r"^(shape|aa|aal|path|hh|heap|decode)_",
     "internal rasterizer and font decoder functions of CoreGraphics"),
    (("ApplicationServices",), "c", r"^cgls[A-Z]",
     "internal OpenGL surface layer of CoreGraphics"),
    (("ApplicationServices",), "c", r"^g\w+AGPtr$",
     "internal glyph rasterizer tables of ATS"),
    (("ApplicationServices",), "c", r"^kFO[A-Z]|^(ATSFNS|GC|AG)[A-Z]",
     "private font object keys, font name services, glyph cache and "
     "attribute group layers of ATS"),
    (("ApplicationServices",), "c", r"^Core(Dock|Dockling|Drag|Scrap|Appearance|"
     r"Cursor|Menu|Pasteboard|Imaging)[A-Z]",
     "private interfaces of HIServices for the Dock, drag, scrap and appearance"),
    (("ApplicationServices",), "c", r"^AXTextMarker",
     "private text marker objects of the accessibility interface"),
    (("ApplicationServices",), "c", r"^QD(Platform|Debug)[A-Z]",
     "internal platform and debug layers of QuickDraw"),
    (("ApplicationServices",), "c", r"^(CPL|PJC|CPX)[A-Z]",
     "private interfaces of PrintCore (printer list, job control) and of "
     "the process manager"),
    (("ApplicationServices", "CoreServices"), "c", r"^ae[A-Z]",
     "internal functions of the Apple Event Manager; the public names start with AE"),
    (("Carbon",), "c",
     r"^Ink(?!Text|StrokeGet|UserWritingMode$|SetApplication(Writing|Recognition)Mode$|"
     r"SetDrawingMode$|SetPhraseTerminationMode$|IsPhraseInProgress$|"
     r"AddStrokeToCurrentPhrase$|TerminateCurrentPhrase$)[A-Z]",
     "internal functions of the Ink handwriting service; Ink.h declares the "
     "public names"),
    (("Carbon",), "c",
     r"^(BigDict|LLLang|DLList|CharSL)[A-Z]|^gI(nk|nkLogFile|TRFailureString)$|"
     r"^(Char(CompoundPart[12]|GetAvgBoxBHW|Initialize|LegalUse|OfNetNode|ToNetNode)|"
     r"Lang(Fetch|GetGlobals|Initialize|VerifyUserDictionary)|"
     r"List(AppendEntry|Create|Destroy|RemoveEntry)|"
     r"Segment(Create|Destroy|Dot|MinStrokeSize)|"
     r"Stroke(Averages|Destroy|Duplicate|FindBounds|Sort))$",
     "internal functions of the Ink handwriting recognizer"),
    (("Carbon",), "c", r"^(SFS|IBX|IBCarbon|TXNLL|NSLX|PMDNSSD)[A-Z]|^HIPerfTest|^CCP_",
     "private speech feedback, nib coder, MLTE low level, NSL dialog, "
     "printer browsing, performance test and Carbon/Cocoa panel layers"),
    (("CoreServices",), "c", r"^IA[A-Z]",
     "internal index engine of SearchKit"),
    (("CoreServices",), "c", r"^CS(Store|Mem|Ref)[A-Z]",
     "internal storage, memory and reference layers of CarbonCore and "
     "LaunchServices"),
    (("CoreServices",), "c", r"^(sb|sc|mds|ndr)[A-Z]|^Store[A-Z]|"
     r"^MD(Plist|Store|Lineage|Backup)[A-Z]",
     "internal Metadata (Spotlight) store and server interfaces"),
    (("CoreServices",), "c", r"^TS[A-Z][a-z]",
     "internal thread layer of CarbonCore"),
    (("CoreServices",), "c", r"^RM[A-Z]",
     "internal layer of the Resource Manager"),
    (("CoreServices",), "c", r"^UCToken|^Umap[A-Z]|^Intl(?!Script$|Tokenize$)[A-Z]",
     "internal tokenizer, Unicode mapping and international resource layers"),
    (("CoreServices",), "c", r"^(SEC_|SECOID_|SECITEM_|PORT_|PR_|PL_|NSS_|CERT_)",
     "internal ASN.1 and certificate code from NSS"),
    (("CoreServices",), "c",
     r"^(NWNode|NWBrowser|NSLX|DTDB|AIAT|CCFM_|FSReservation|DCSDictionary|DCSRecord)|_VDI$",
     "private network browser, NSL, desktop database, allocator, CFM, "
     "file reservation and dictionary layers"),
    (("AppKit",), "class",
     r"^NS(Nav|Theme|ToolTip|AppleMenu|Download|Accessibility)|Binder$|"
     r"^NS(Window|View|Menu|TextView|Text)Template$|"
     r"^NS(ColorPicker|FontPanel|RuleEditor|SavePanel|StatusBar)[A-Z]",
     "private classes of AppKit: the Navigation (open and save) panels, "
     "window frames, tool tips, bindings, nib templates and the parts of "
     "public views"),
    (("AppKit",), "c",
     r"^NS(Nav|FBE|AppleMenu|Download|DrawTruth)[A-Z]|^NSAFM\w*Handle$|"
     r"^NSAccessibilityRaise(?!BadArgument)\w*Exception$|^kTheme[A-Z]|^NX\w*Rect$",
     "private names of AppKit: Navigation panels, file browser engine, "
     "Apple menu, downloads, theme metrics, accessibility errors and old "
     "NeXT rectangle functions"),
    (("Foundation",), "class",
     r"^NS(KeyValue|Concrete|Placeholder)|PredicateOperator$|"
     r"^NSScript(?!ClassDescription$|CommandDescription$)\w*Description$",
     "private classes of Foundation: key-value coding helpers, concrete "
     "and placeholder class-cluster members, predicate operators and "
     "scripting descriptions"),
    (("Foundation",), "c", r"^NS(LRUFileList|URLLog|URLReport|URLDownload)",
     "private file cache, logging and download names of the URL loading system"),
    (("AppKit",), "c",
     r"^(DPS(AllocUserObjectLock|HostName|NextUserObject|ContextExceptionInfo)|"
     r"DPS\w+ExceptionUserInfo|NS(DPS|Graphics)RunLoopMode)$",
     "Display PostScript client state and run loop modes that no header declares"),
    (("AppKit",), "c",
     r"^NSAFM(BoxPointers|CharWidth|Characters|EscChar|Is\w+|MetricsSets|MiscFields|"
     r"NameArray|NameToEncodingArray|NextFontClassification|NotClassified|PanoseNumber|"
     r"ScreenFontSize|VVector[XY])$|Blockname$",
     "tables and block names of the AFM font metrics parser"),
    (("AppKit",), "c",
     r"^NSAccessibility(Attribute(Getter|Setter|SettableTester|Value\w*)|"
     r"ParameterizedAttributeGetter|SetAttributeValue|"
     r"Is(AnyNotificationObserved|AttributeSettable|CurrentFocusUIElement|Supported\w+)|"
     r"Log\w*|Original\w+Name|Flipped\w+|Handle\w+|CreateAXUIElementRef|Carbon\w+|"
     r"ChildrenOrEmptyArray|ParentOrNil|Enabled|EnhancedUserInterfaceEnabled|"
     r"PostNotificationForObservedElement|Remove\w+|Unregister\w+|"
     r"SpellingStateAttributeName)$|^Raise(Get|Set)AttributeNilHelpingParentException$",
     "internal helpers of the accessibility interface of AppKit"),
    (("AppKit",), "c",
     r"^NSDraw(HelpArea|HelpResults|Menu|Overlay|ScopeBar|SearchArea|SearchResults|SourceList)",
     "private drawing functions of menus, the menu search and source lists"),
    (("AppKit",), "c",
     r"^NS(\w+InterfaceStyle|MiniWindowStyle|ScrollerPagingBehavior|DragCancelLimit)"
     r"Default(Value)?$|"
     r"^NS(IconSize|TokenSize|SystemFont|BoldSystemFont|DefaultFont|UserKeyEquivalents|"
     r"MenuFlashCount|MenuScrolling\w+|MenuBarSpansScreen|ImageBufferingSize|"
     r"TearOffMenuLocations|FindPanelMaxRecentStrings|Get(Boolean|Integer)Default)$",
     "user defaults keys and default values of AppKit"),
    (("AppKit",), "c",
     r"^NS(Click|FocusReceived|Hilited|Idle|Key(Down|Up)|"
     r"Mouse(Down|Dragged|Entered|Exited|Moved|Up)|Scrolled|SelectionMade)Notification$",
     "old NeXTSTEP event notifications"),
    (("AppKit",), "c",
     r"^NSApple\w+Changed(Notification)?$|"
     r"^NS(ApplicationDockDidRestart|BrowserColumnConfigurationChanged|ComboBoxCell\w+|"
     r"FontOptionsUpdate|SystemColorPreferencesChanged|TextRulerOptionsUpdate|"
     r"Window(Did|Will)OrderO(n|ff)Screen|RuleEditorRowCountDidChange)Notification$|"
     r"^NSPreferences(ContentSize|SelectedIndex|DidChange)$",
     "private notifications of AppKit and of the preferences window"),
    (("AppKit",), "c", r"Trace$|^NSMiscTraceFlavor$",
     "debug trace flags of the text system"),
    (("AppKit",), "c",
     r"^NS(Embossment|Glow|Recoloring|Shadow|Tint)\w*EffectKey$|"
     r"^NSImageName(MoveSpl\w+|Script)Template$",
     "private image effect keys and image names"),
    (("AppKit",), "c", r"^NS(Font|Main|RecentDocuments|Services|Windows)MenuName$",
     "names of the standard menus in nib files"),
    (("AppKit",), "c",
     r"^NSRuler(Unit\w+|Hash\w+|LabelInterval|DocViewToRulerConversion)$|RulerMarkerTag$",
     "keys of the ruler unit table and tags of the ruler markers"),
    (("AppKit",), "c", r"^NS(DIB|PNG|RectangularTextSelection|Selection|Typed\w+)PboardType$",
     "private pasteboard types"),
    (("AppKit",), "c",
     r"^NS(ConvertFile|ConvertType|ExpandPasteboard|PossibleConversionSourcesForType|"
     r"ServiceListenerName|InputManagerPortName)$|^NXWorkspace(Reply)?Name$",
     "internals of the pasteboard filter services, the services and the input managers"),
    (("AppKit",), "c", r"CanonicalStringBuffer$",
     "internal string buffer of the key binding manager"),
    (("AppKit", "Foundation"), "c",
     r"^NS(ClassAndMethod|ErrorCode|LastTransaction|Selector)ExceptionInfo$|"
     r"^NS(RTF|Serialize|Deserialize|OtherSerialization)Exception$",
     "exception user info keys and exceptions of the RTF and serialization code"),
    (("AppKit",), "c",
     r"^NS(CocoaRTFVersion|DisplayName|Generator|NoIndex|UTI)DocumentAttribute$|"
     r"^NSZipTextDocumentType$|^NSUnderlineSpellingMask$|"
     r"^NS(FontName|FontSize|FontTrait|Language|OriginalFont|SmallCaps|StrikeThrough|"
     r"TypographyFeature)AttributeName$",
     "private document and text attributes of the text system"),
    (("AppKit",), "c",
     r"^NSSpeech(RecognizerCommands|RecognizerDisplayed|SynthesizerBoundary)",
     "private keys of the speech recognizer and the speech synthesizer"),
    (("AppKit",), "c",
     r"PropertyTag$|^NSViewCarbonControlMagicPartCode$|^NSMenuToCarbonIndex$|"
     r"^GetCarbonMenu$|^NSAccessoryViewPDE(Create|Destroy)$",
     "bridge between Carbon and Cocoa windows, controls, menus and print dialogs"),
    (("AppKit",), "c",
     r"^NSHelp(RTFD?Key|Version(Key|Value))$|"
     r"^NS(ToolTipHelpKey|ContextHelpFilename|ShowSystemInfoPanel)$",
     "keys of the help files and the system information panel"),
    (("AppKit",), "c",
     r"^NSFont(Collection|Favorites)(Path|Filename)(ForUser)?$|"
     r"^NS(FontFlippedMatrix|TextFontInfo|GlyphGeneratorSetCoversCharacter)$",
     "internals of the font panel and the font collections"),
    (("AppKit",), "c",
     r"^NSFullScreenMode(Animation|AspectRatio|BackgroundColor)$|"
     r"^NS(Localized)?(Key|Value)DictionaryControllerKey$|"
     r"^NSPrintInfo\w+AttributeKeys$|^NSPrintReverseOrientation$|^NSStringFromToolbar\w+$|"
     r"^NSToolbarFixedWidthSpaceItemIdentifier$|^NSRuleEditorRowCountChange(Indexes|Type)$",
     "private keys of full screen mode, the dictionary controller, the print info, "
     "the toolbar and the rule editor"),
    (("AppKit",), "c",
     r"^NS(Clip(FrameRect|RectFill)|Composite(Rect)?|ContainRect|CopyBitsFromGraphicsContext|"
     r"RectFromCGSRect|RectToCGSRect|DifferenceRanges|OrderRanges|KeyEquivalentMapKeyCallBacks|"
     r"AttributedStringFromMacSimpleTextData|TableCheckFixBOOL|DataLinkFilenameExtension|"
     r"DynamicSystemColorSpace|Document(ContentsURL|SaveOperation)ErrorKey|"
     r"OwnedMapTableMapValueCallBacks|AppKitPropertyCreator)$|^(GDB|IB)\w+$",
     "internal geometry, drawing, range and document names, and debug and "
     "Interface Builder names"),
    (("AppKit",), "c",
     r"^NS(AllowsEditingMultipleValuesSelection|AllowsNullArgument|"
     r"ConditionallySets(Editable|Enabled|Hidden)|ContinuouslyUpdatesValue|DisplayPattern|"
     r"HandlesContentAsCompoundValue|InsertsNullPlaceholder|InvokesSeparatelyWithArrayObjects|"
     r"(MultipleValues|NoSelection|NotApplicable|Null)Placeholder|RaisesForNotApplicableKeys|"
     r"ReplacesEntireRelationship|SelectorName|SelectsAllWhenSettingContent|"
     r"ValidatesImmediately|ValueTransformer(Name)?)Option$|"
     r"^NS(Color|Icon|PathValue|Font\w*Value)Binding$",
     "binding names of 10.3 that no header declared; 10.4 renamed the options "
     "to NS...BindingOption"),
    (("AppKit", "Foundation"), "c", r"^NS(AppKit|Foundation)VersionString$",
     "version strings of the framework; programs use the version numbers"),
    (("AppKit", "Foundation"), "c", r"^NSChunk(Zone)?(Malloc|Realloc)$",
     "internal memory functions"),
    (("AppKit",), "c", r"^(?!NS|NX|DPS|PS)[A-Z]",
     "internal functions of the image readers and writers (GIF, Targa) and the RTF reader"),
    (("AppKit", "Foundation"), "c", r"^(?!(fontPanel|isMultiThreaded|panel)$)[a-z]",
     "internal functions and variables with a lower case name (callbacks, tables, "
     "image codecs)"),
    (("Foundation",), "c", r"^(YES|NO|nil|Nil|NULL)$",
     "data symbols with the names of the macros YES, NO, nil, Nil and NULL"),
    (("Foundation",), "c",
     r"^NS(Allocate|Reallocate|Free)(ObjectArray|ScannedUncollectable)$|"
     r"^NS(Collected)?(Scanned|Unscanned)Zone$|^NS(MallocZone|ZoneReallyFree)$",
     "internal memory zones and allocation functions of the garbage collector"),
    (("Foundation",), "c",
     r"^NS(Push|Pop)AutoreleasePool$|^NS(Top)?AutoreleasePoolCount$|^NSAutoreleaseObject$|"
     r"^NS(DebugRecordObjectAndStack|Log2|HangOnMallocError|RequestConcreteImplementation|"
     r"ClassFromObject|BundleDisableCodeLoading)$",
     "internal autorelease pool and debug functions"),
    (("AppKit", "Foundation"), "c",
     r"^NS(Compare(CString|Characters)|ConvertTo(Lower|Title|Upper)|(Simply)?DecomposeCharacter|"
     r"Hash(CString|CStringAsIs|Characters|String)|NEXTSTEPToPrecompUnicode|"
     r"PrecompUnicodeToNEXTSTEP|StringFromBOOL|BOOLFromString|IntersectsRange|SubtractRange|"
     r"NeXTRootDirectory|OpenStepDirectoryForUser|AffineTransformStructIdentity)$",
     "internal string, range, path and geometry functions"),
    (("Foundation",), "c",
     r"^NS(DebugDescription|Description|DestinationFilePath|UserStringVariant)ErrorKey$|"
     r"^NSError(ClientCertificate(Chain|State)|PeerCertificateChain|FailingURL)Key$|"
     r"^NSFileExtendedAttributes$",
     "private keys of errors and file attributes"),
    (("Foundation",), "c",
     r"^NSHTTPCookie(LocationHeader|StorageServerCookies(Changed|Synced))$|"
     r"^NS(URLLocalizedString|XMLTidyBufferDecode)$",
     "internals of the URL loading system and of the XML parser"),
    (("Foundation",), "c",
     r"^NSJava(BundleClassLoaderClassName|ClassLoaderForPath|ClassesFromClassLoader|"
     r"DefinitiveSetupDictionary|GetSystemProperty\w*|PathResourceLocatorClassName|"
     r"SetSystemProperty|StandardClassLoaderClassName)$|^NS_CF",
     "internals of the Java bridge and of the CoreFoundation bridge"),
    (("AppKit",), "class",
     r"^(?!NS(?:"
     r"ATSTypesetter|ActionCell|AffineTransform|Alert|Animation|"
     r"AnimationContext|Application|ArrayController|BezierPath|BitmapImageRep|"
     r"Box|Browser|BrowserCell|Button|ButtonCell|CIImageRep|CachedImageRep|"
     r"Cell|ClipView|CollectionView|CollectionViewItem|Color|ColorList|"
     r"ColorPanel|ColorPicker|ColorSpace|ColorWell|ComboBox|ComboBoxCell|"
     r"Control|Controller|Cursor|CustomImageRep|DatePicker|DatePickerCell|"
     r"DictionaryController|DockTile|Document|DocumentController|Drawer|"
     r"EPSImageRep|Event|FileWrapper|Font|FontDescriptor|FontManager|"
     r"FontPanel|Form|FormCell|GlyphGenerator|GlyphInfo|Gradient|"
     r"GraphicsContext|HelpManager|Image|ImageCell|ImageRep|ImageView|"
     r"InputManager|InputServer|LayoutManager|LevelIndicator|"
     r"LevelIndicatorCell|Matrix|Menu|MenuItem|MenuItemCell|MenuView|Movie|"
     r"MovieView|MutableParagraphStyle|Nib|NibConnector|NibControlConnector|"
     r"NibOutletConnector|ObjectController|OpenGLContext|OpenGLPixelBuffer|"
     r"OpenGLPixelFormat|OpenGLView|OpenPanel|OutlineView|PDFImageRep|"
     r"PICTImageRep|PageLayout|Panel|ParagraphStyle|Pasteboard|PathCell|"
     r"PathComponentCell|PathControl|PersistentDocument|PopUpButton|"
     r"PopUpButtonCell|PredicateEditor|PredicateEditorRowTemplate|PrintInfo|"
     r"PrintOperation|PrintPanel|Printer|ProgressIndicator|QuickDrawView|"
     r"Responder|RuleEditor|RulerMarker|RulerView|SavePanel|Screen|ScrollView|"
     r"Scroller|SearchField|SearchFieldCell|SecureTextField|"
     r"SecureTextFieldCell|SegmentedCell|SegmentedControl|Shadow|"
     r"SimpleHorizontalTypesetter|Slider|SliderCell|Sound|SpeechRecognizer|"
     r"SpeechSynthesizer|SpellChecker|SplitView|StatusBar|StatusItem|Stepper|"
     r"StepperCell|TabView|TabViewItem|TableColumn|TableHeaderCell|"
     r"TableHeaderView|TableView|Text|TextAttachment|TextAttachmentCell|"
     r"TextBlock|TextContainer|TextField|TextFieldCell|TextList|TextStorage|"
     r"TextTab|TextTable|TextTableBlock|TextView|TokenField|TokenFieldCell|"
     r"Toolbar|ToolbarItem|ToolbarItemGroup|TrackingArea|TreeController|"
     r"TreeNode|Typesetter|UserDefaultsController|View|ViewAnimation|"
     r"ViewController|Window|WindowController|Workspace"
     r")$)",
     "classes that are not in the class lists of the AppKit references of 10.0 to 10.5"),
    (("Foundation",), "class",
     r"^(?!NS(?:"
     r"AffineTransform|AppleEventDescriptor|AppleEventManager|AppleScript|"
     r"Archiver|Array|AssertionHandler|AttributedString|AutoreleasePool|"
     r"Bundle|CachedURLResponse|Calendar|CalendarDate|CharacterSet|"
     r"ClassDescription|CloneCommand|CloseCommand|Coder|ComparisonPredicate|"
     r"CompoundPredicate|Condition|ConditionLock|Connection|ConstantString|"
     r"CountCommand|CountedSet|CreateCommand|Data|Date|DateComponents|"
     r"DateFormatter|DecimalNumber|DecimalNumberHandler|DeleteCommand|"
     r"Deserializer|Dictionary|DirectoryEnumerator|DistantObject|"
     r"DistantObjectRequest|DistributedLock|DistributedNotificationCenter|"
     r"Enumerator|Error|Exception|ExistsCommand|Expression|FileHandle|"
     r"FileManager|Formatter|GarbageCollector|GetCommand|HTTPCookie|"
     r"HTTPCookieStorage|HTTPURLResponse|HashTable|Host|IndexPath|IndexSet|"
     r"IndexSpecifier|InputStream|Invocation|InvocationOperation|"
     r"KeyedArchiver|KeyedUnarchiver|Locale|Lock|LogicalTest|"
     r"MachBootstrapServer|MachPort|MapTable|MessagePort|"
     r"MessagePortNameServer|MetadataItem|MetadataQuery|"
     r"MetadataQueryAttributeValueTuple|MetadataQueryResultGroup|"
     r"MethodSignature|MiddleSpecifier|MoveCommand|MutableArray|"
     r"MutableAttributedString|MutableCharacterSet|MutableData|"
     r"MutableDictionary|MutableIndexSet|MutableSet|MutableString|"
     r"MutableURLRequest|NameSpecifier|NetService|NetServiceBrowser|"
     r"Notification|NotificationCenter|NotificationQueue|Null|Number|"
     r"NumberFormatter|Object|Operation|OperationQueue|OutputStream|Pipe|"
     r"PointerArray|PointerFunctions|Port|PortCoder|PortMessage|"
     r"PortNameServer|PositionalSpecifier|Predicate|ProcessInfo|"
     r"PropertyListSerialization|PropertySpecifier|ProtocolChecker|Proxy|"
     r"QuitCommand|RandomSpecifier|RangeSpecifier|RecursiveLock|"
     r"RelativeSpecifier|RunLoop|Scanner|ScriptClassDescription|"
     r"ScriptCoercionHandler|ScriptCommand|ScriptCommandDescription|"
     r"ScriptExecutionContext|ScriptObjectSpecifier|ScriptSuiteRegistry|"
     r"ScriptWhoseTest|Serializer|Set|SetCommand|SimpleCString|SocketPort|"
     r"SocketPortNameServer|SortDescriptor|SpecifierTest|SpellServer|Stream|"
     r"String|Task|Thread|TimeZone|Timer|URL|URLAuthenticationChallenge|"
     r"URLCache|URLConnection|URLCredential|URLCredentialStorage|URLDownload|"
     r"URLHandle|URLProtectionSpace|URLProtocol|URLRequest|URLResponse|"
     r"Unarchiver|UndoManager|UniqueIDSpecifier|UserDefaults|Value|"
     r"ValueTransformer|WhoseSpecifier|XMLDTD|XMLDTDNode|XMLDocument|"
     r"XMLElement|XMLNode|XMLParser"
     r")$)",
     "classes that are not in the class lists of the Foundation references of 10.0 to 10.5"),
    (("IOBluetooth",), "c", r"^(?!IOBluetooth|OBEX|Bluetooth|k)",
     "internal functions of IOBluetooth (MoreFiles, notification and "
     "device manager code); the public names start with IOBluetooth, OBEX "
     "or Bluetooth"),
    (("IOBluetooth",), "c", r"^BluetoothHCI[A-Z]|^IOBluetooth(Preference|CSRLib|NotificationLib)",
     "private HCI, preference, CSR chip and notification layers of IOBluetooth"),
    (("IOBluetooth",), "class",
     r"^(?!IOBluetooth|OBEX)|^IOBluetooth(Concrete|NS\w*UserNotification$|\w*CSupportObject$)",
     "private classes of IOBluetooth; the public classes start with "
     "IOBluetooth or OBEX"),
    (("IOKit",), "c",
     r"^k?KXKext|^(kload|kld|dgraph|patharray|kextmanager|fat_iterator|macho|loader|BCD|"
     r"io_pm|io_hideventsystem|iohideventsystem)_|^(PATH|VERS)_|^G_prelink|^macho|"
     r"^load_(dgraph|module|modules|with_arglist)$|"
     r"^set_(error_log_function|log_function|log_level|module_dependencies|"
     r"user_approve_function|user_input_function)$",
     "private kernel extension manager, kext loader and linker, and MIG "
     "interfaces of IOKit"),
    (("OpenGL",), "c",
     r"^(PP|Sh|GLC|GLG_)[A-Z]|^(glvm|glg|gls|glp|glc)[A-Z]|^(rtc_|vReg|yy)|"
     r"^(bezierPatch|genericTess)|^glu\w+(CTX|CFM)$",
     "internal shader compilers, code generators and GLU glue of OpenGL"),
    (("QuartzCore",), "c", r"^CA(Render|ImageQueue|ImageProvider|View)[A-Z]|^(LK|QSI)[A-Z]",
     "internal render tree and image queue layers of Core Animation"),
    (("QuartzCore",), "class", r"^CI(?!(Color|Context|Filter|FilterGenerator|FilterShape|Image|"
     r"ImageAccumulator|Kernel|PlugIn|Sampler|Vector)$)[A-Z]|^(LK|QSI|CAJS)[A-Z_]",
     "filter implementation classes of Core Image and internal Core "
     "Animation classes; programs make filters with CIFilter"),
    (("QTKit",), "c", r"^QTHostTime|^NS(Data|Object)DataHandler|^MP3ImporterPatch_",
     "internal host time queue and data handler components of QTKit"),
    (("WebKit",), "c", r"^wk[A-Z]|^(kjs|KJS)",
     "internal WebCore and JavaScriptCore functions"),
    (("WebKit",), "class", r"^WebCore|^DOMSVG",
     "internal WebCore bridge classes and the SVG DOM classes, which are not public"),
    (("Message",), "c", r"^(?!NS(ASCII|MIME)MailFormat$|NS(SMTP|Sendmail)DeliveryProtocol$)",
     "internal names of Mail; the public interface is NSMailDelivery.h"),
    (("Message",), "class", r"^(?!NSMailDelivery$)",
     "internal classes of Mail; the public interface is NSMailDelivery"),
    (("Quartz",), "class",
     r"^GF|^QC(?!View$|Renderer$|PatchController$|Composition|PlugIn)",
     "internal graph and patch classes of Quartz Composer"),
    (("Quartz",), "c", r"^GF|^QC(Quaternion|Matrix|Vector|Utils|Visualizer\w*)_|^QCMD5",
     "internal graph and math functions of Quartz Composer"),
    (("SyncServices",), "c",
     r"^ISync(Entity|Attribute|Relationship|EnumValue)_|^ISD[A-Z]"
     r"|^ISync(Plan|Job|Airbag|TruthPusher|Conflict|Schema|DataType|CoreData)"
     r"|^ISyncEntity\w*Key$|^ISyncEntityRelationship|^ISyncDataClass\w*Key$"
     r"|^ISyncClient\w*Key$|^ISyncClientNeverFormatsRelationships$"
     r"|^ISyncExcludeFromDataChangeAlertKey$|^ISync(Added|Changed|Deleted|Resolved)ConflictsKey$"
     r"|^ISyncServerUnavailableAnotherComputer|^ISyncDataWrapperErrorDomain$"
     r"|^sqlite|^getColumnDescriptionWithSql|^recordId\w*InRelationship"
     r"|^tuplesByExcludingDeletedTuples|^k(SSUID|SyncMenu|ConflictResolver|UUIDExpected)"
     r"|^SyncServicesVersion",
     "schema names, description file keys and internals of the sync engine, "
     "the conflict resolver and its SQLite store"),
    (("SyncServices",), "class",
     r"^ISD[A-Z]|^ISyncConcrete|^ISync(ConjunctionFilter|FileLocker|Plan"
     r"|InstrumentedSession|SimplyIgnoreLocalsFilter|RecordView)|GraphNode$|^IDMapping$",
     "internal classes of the sync engine"),
    (("XgridFoundation",), "c", r"^XGMessage",
     "names of the private Xgrid wire protocol"),
    (("QuickTime",), "c", r"^Media(ST|CC)[A-Z]|^SH[A-Z][a-z]|^Quack[A-Z]",
     "internal sample table, chunk cache, stream handler and text edit "
     "layers of QuickTime"),
    (("Accelerate", "vecLib"), "c", ALIAS,
     "other spellings (DGESV, DGESV_, dgesv, vvsqrtf_) of a declared "
     "BLAS, LAPACK or vForce name, for Fortran callers"),
    (("QuickTime",), "c", r"^(WF|Warhol|QTVU|Dbg)[A-Z]",
     "private file, alias, visual unit and debug layers of QuickTime"),
    (("QuickTime",), "c", r"_priv$",
     "private variants of other QuickTime functions"),
    (("QuickTime",), "c",
     r"^Media(3D(Get|Set)MasterMatrix|Add(DataRefBlob|Sample\w*)|(Begin|End)Edits|ChangeDataHandler|"
     r"(Clip|Dimension|GWorld|Matrix|Rate|References|Time|MovieDataRef|MovieTimeScale|"
     r"MediaTimeScale)Changed|Clone(DataRefContainer|Media)|Compare(DataRefBlob|ForCopy)|"
     r"Copy(AudioOutputDeviceUID|MutableSampleTable|SettingsFromComponent)|"
     r"(New|Dispose|Refresh)MediaStateCache|Enable|FindFirstKeySampleTime|FixSampleDescription|"
     r"G[GS]et(Parent)?(Audio|Visual)Context|"
     r"Get(AudioContext|CurrentSampleTrackTime|CustomMediaAtom|CustomMediaHeaderType|DataHandler\w*|"
     r"DataRefBlob\w*|(Decode|Display)?DataSize(64)?|IdleManager|Latency|LoadState|MediaInfoAtom\w*|"
     r"MediaMatrix|MovieComplete|NextSpatialChange|PlayBackAbility|PlayHints|PreRollTime|"
     r"PreferredChunkSize|PrivateInfo|PropertyAtom|Sample(?!DataPointer)\w*|ScheduleAheadTime|"
     r"ShadowSync|SrcSpatialRgn|Status|VisualContext)|"
     r"Grout|HandlerInit|Is(DataRefOK|TrackOpaque)|LoadIntoRam\w*|MakeMediaTimeTable\w+|"
     r"Media(DecodeTime|DisplayTime|StateCacheMediaTime|Time)ToSampleNum|MoviesTask|"
     r"NextInterestingTime(64)?|Obsolete|Performance|PreRoll\w*|Put(CustomMediaAtom|MediaInfoAtom)|"
     r"Sample(IDToSampleNumber|NumTo(Decode|Display|Media)Time)|"
     r"Set(ActiveSegment|AudioContext|AudioOutputDeviceUID|CacheMode|ChunkCache|DataCacheMode|"
     r"DataHandler|DataRefBlob|DataRefBlobAttributes|DataRefContainer|DataScheduleMode|"
     r"DidDrawCallback|ForceSrcCopyTransferMode|GWorlds|IdleManager|MatteReference|OffScreenBuffer|"
     r"ParentAudioContext|PlayHints|PreferredChunkSize|PrivateInfo|PropertyAtom|SampleDescription|"
     r"SampleID|SampleTable|ScheduleMode|ScrubMode|ShadowSync|SoundLocalization|VisualContext|"
     r"Volume)|ShowSample|SuspendResume|Track(EditedAtTime|InputMapChanged)|Unusued0|UpdateMovie)$",
     "internal media layer of the Movie Toolbox (the calls between a movie, its "
     "media and the media handler); MediaHandlers.h declares the public calls"),
    (("QuickTime",), "c",
     r"^QTS(Cond|Mod|SM|Log|Network|Timer)[A-Z]|^QTList[A-Z]|"
     r"^QTSSourcer(?!(Initialize|Idle|SetEnable|GetEnable|SetTimeScale|GetTimeScale|SetInfo|"
     r"GetInfo)$)[A-Z]",
     "internal conductor, stream module, log, network, timer and sourcer layers "
     "of QuickTime Streaming, and the internal QTList XML lists"),
    (("QuickTime",), "c",
     r"^(New|Dispose|Invoke)(Blitter|CGNotification|CancelledData|Erase|ExitToShell|ForEachMedia|"
     r"ForEachTrack|GetAtomLeaf|GetMoreMovieData|PBOpen|PutNeedRoom|PutPatchLong|"
     r"QTAllDataDoneComplete|QTAllocator\w+|QTDRMPrivAPICallBack|QTDataDoneComplete|"
     r"QTDataStashValueDispose|QTGenerateHashValue|QTHashKeysAreEqual|QTMemPoolCallBack|"
     r"QTMovieStatusPropertyListener|QTReleaseKeyAndValue|QTRetainKeyAndValue|"
     r"QTSDataDispatchFilter|QTSDialogSettings|QTSSourcerDataRelease|QTSStreamModule|"
     r"QTSTrackHinterProgress|QTUpdate(Movie|Track)ProfileCallback|QTWorkContextDataRelease|"
     r"SFModalFilter|SHChunkDataRelease|SHNotification|SHSendData|SequenceFilterData|"
     r"UpdaterAppHandleMenuEvent|YUVPtrs)UPP$|"
     r"^(New|Dispose)(CursorNotify|QTRestrictions|QuickTimeErrorDialog|RemapTable)$|"
     r"^New(HandleSystemSafe|TypedHandleClear)$",
     "callbacks of internal QuickTime layers (allocators, hash tables, data "
     "stash, profiles, DRM, stream modules) and internal memory functions"),
    (("Carbon",), "c",
     r"^DrawTheme\w+WithContext$|^(CreateThemeDrawingContextForPort|DisposeThemeDrawingContext|"
     r"DrawThemeTruncatedText|GetThemeFontInfo|GetThemeTabDrawRegion(WithDrawInfo)?|"
     r"GetThemeTabPane(Content|Draw)Region|GetThemeTextLength|GetThemeWindowTitleBaselineOffset|"
     r"OpenThemeResFile(Mapped)?|SetThemeBackgroundForWindow|SetThemeCursorWithOptions)$|"
     r"^(New|Dispose|Invoke)(EventLoopObserver|ThemeTabTitleDrawWithContext|"
     r"TXN(IncomingDataFilter|Invalidation|MouseLocation|Scroll))UPP$",
     "private Appearance Manager calls with a theme drawing context, and the "
     "private callbacks of the Carbon event loop and MLTE"),
    (("Carbon",), "c",
     r"^TSM(Can|Copy|Create|Current|Default|Deselect|Disable|Enable|"
     r"Get(Component|DeadKey|Default|InputSource|KeyboardLayout|TextInputGlobal)|InputModePalette|"
     r"InputSource|Is(EventInside|InkWith|InputSource|TextService)|KeyTranslate|Previous|"
     r"Process(Ink|Mouse|RawKeyCode|Tablet)|Register(DynamicInputModes|TextServiceInstall)|Reset|"
     r"Select|Set(CurrentAscii|DeadKey|DefaultAscii|InkWith|KeyboardLayout|TextInputGlobal|"
     r"TextService)|Should|Unrestrict|Update|Upgrade)|"
     r"^TIS(CreateCompressed|GetAppleKeyLayout|InputMethodDataFileReader|WriteKeyLayout)|"
     r"^kTIS(Plist|Property(DataFile|IconFamilyOrURL|InputSourceIsFromSystem|InputSourceIsInvisible|"
     r"IntendedLanguage|KeyLayout|Locale|RepertoireSetPattern|ScriptCode|USBCountry)|"
     r"NotifyInstalled)",
     "private input source, dead key and input mode layers of the Text "
     "Services Manager and of Text Input Sources"),
    (("Carbon",), "c",
     r"^TXN(BeginPrinting|EndPrinting|CountLinesToPrint|PrintPage|BindObjectToWindowRef|"
     r"UnbindObject|DrawInRectangle|EmptyUndoStack|GetAllLineMetrics|(Get|Set)DataFilter|"
     r"GetReferencedData|GetTSMDocumentID|PsuedoUnicodeKeyDown|Redraw|"
     r"Register(Invalidation|MouseLocation|Scroll)Proc|SetHITextViewAdminMode|SetMouseLocation|"
     r"ShowOffset|TextBox)$",
     "private printing, binding and callback functions of MLTE"),
    (("CoreServices",), "c",
     r"^CFNetDiagnostic(CopyNetworkStatusActively|CreateBasic|NotifyKey|Ping|Protocol[A-Z]\w*|"
     r"SetProtocol|SetServiceID)$",
     "private parts of CFNetDiagnostics (CFNetDiagnosticsPriv.h)"),
    (("CoreServices",), "c",
     r"^(New|Dispose|Invoke)NSLX\w*UPP$|^(IsNSLNeighborhoodURL|NSLFreeNSLNeighborhoodURL|"
     r"NSLMakeNewNeighborhood(FromURL|URL)|NSLMergeNeighborhoods|NSL(Install|Remove)Scheduler)$",
     "private callbacks and neighborhood URL functions of the NSL; NSLCore.h "
     "declares the public names"),
    (("ApplicationServices",), "c",
     r"^CGContextGet(?!(CTM|ClipBoundingBox|InterpolationQuality|PathBoundingBox|PathCurrentPoint|"
     r"TextMatrix|TextPosition|TypeID|UserSpaceToDeviceSpaceTransform)$)[A-Z]|"
     r"^CGContextSet(AllowsAcceleration|AllowsDithering|AllowsFontAntialiasing|AlphaIsShape|BaseCTM|"
     r"BlackGeneration|CTM|CompositeOperation|Delegate|ErrorHandler|FillOverprint|Flush|"
     r"FocusRingWithColor|FontAntialiasingStyle|FontRenderingMode|FontRenderingStyle|"
     r"FontSmoothingStyle|HalftonePhase|ImageRenderingIntent|ImageReplacer|"
     r"InterpolationQualityRange|LineWidthThreshold|OverprintMode|RenderingResolution|"
     r"ShouldAntialiasFonts|Smoothness|SoftMask|StrokeAdjust|StrokeOverprint|Style|"
     r"TextGreekingThreshold|TextHorizontalScale|TextLeading|TextRise|TransferFunctions|"
     r"UndercolorRemoval|WordSpacing)$|"
     r"^CGContext(AddFilter|AppendPath|BeginPage2|Clear|ClipToTextClipping|"
     r"Copy(Display|Window)\w*ContentsToRect\w*|CopyTopGState|Create|CreateForContext|"
     r"CreateWithDelegate|Draw(CachedContextInRect|Coverage|DisplayList|ImageObj|Images|"
     r"PDFPageInRect|Pattern)|EndPage2|Erase|Filter(ContextDelegate|CreateDictionaryWithURL)|"
     r"IsEmptyClipBoundingBox|(Link|Unlink)FilterDelegate|MapText|PostError|RemoveFilter|"
     r"ReplacePathWith(ClipPath|ShapePath)|ReplaceTopGState|Reset(CTM|Clip|State|TopGState)|"
     r"RestoreToGStateMark|SaveGState2|Show(GlyphRuns|GlyphsWithDeviceAdvances|PositionedGlyphs|"
     r"TextRuns)|(Start|Stop)Log|TranslateTextMatrix|Wait)$|^kCGContext(?!Filter)[A-Z]",
     "private graphics state, text, filter and window capture calls of CGContext"),
    (("ApplicationServices",), "c",
     r"^CGFont(?!Cache|Index|CanCreatePostScriptSubset$|"
     r"Copy(FullName|GlyphNameForGlyph|PostScriptName|TableForTag|TableTags|VariationAxes|"
     r"Variations)$|Create(CopyWithVariations|PostScriptEncoding|PostScriptSubset|WithDataProvider|"
     r"WithFontName|WithPlatformFont)$|Get(Ascent|CapHeight|Descent|FontBBox|GlyphAdvances|"
     r"GlyphBBoxes|GlyphWithGlyphName|ItalicAngle|Leading|NumberOfGlyphs|StemV|TypeID|UnitsPerEm|"
     r"XHeight)$|Release$|Retain$)[A-Z]|^kCGFontNameKey",
     "private font database, font key, name table, glyph bitmap and unicode map "
     "calls of CGFont"),
    (("ApplicationServices",), "c",
     r"^CGImage(CopyFileWithParameters|CopyWithColorSpace|CreateByExtractingLuminosity|"
     r"CreateByMatchingTo\w+|CreateByScaling|"
     r"CreateCopyWith(AlphaInfo|ClipPath|JPEGSource|Parameters|RenderingIntent)|CreateThumb|"
     r"CreateWith(CoreImage|DCTDataProvider|EPSDataProvider|JPEGDataProvider2|MaskAndMatte|"
     r"MaskingColor)|DestinationCopyImageFormats|EPSRep\w*|"
     r"Get(ClipPath|Data|EPSRep|Identifier|JPEGRep|Mask|MaskingColors|Matte|SharedIdentifier)|"
     r"HasAlpha|IOLoadFunctionPointers|JPEGRep\w*|NotificationCenter|ReadSession\w*|"
     r"SetSharedIdentifier|Source(CopyTypeExtensions|CreateWithFile|GetImageCacheAtIndex|"
     r"GetProperties(AtIndex)?|GetTypeWith\w+)|Write\w+)$|^kCGImageCopyFileSet|"
     r"^kCGImageSource(?!(CreateThumbnailFromImageAlways|CreateThumbnailFromImageIfAbsent|"
     r"CreateThumbnailWithTransform|ShouldAllowFloat|ShouldCache|ThumbnailMaxPixelSize|"
     r"TypeIdentifierHint)$)[A-Z]|^kCGImageWillDeallocate$",
     "private EPS, JPEG, read session, color matching and RAW decoder names of "
     "CGImage and ImageIO"),
    (("Tcl", "libtcl8"), "c", r"^Tcl[A-Za-z]",
     "internal functions of Tcl (tclInt.h, tclIntDecls.h and "
     "tclIntPlatDecls.h); the public names start with Tcl_"),
    (("Tcl", "libtcl8"), "c", r"^Tcl_\w+ObjCmd$",
     "procedures of the built-in Tcl commands (tclInt.h)"),
    (("Tcl", "libtcl8"), "c", r"^tclp?(?!(Plat)?StubsPtr$)[A-Z]",
     "internal variables of Tcl (object types, stub tables and others)"),
    (("Tk",), "c", r"^Tk[A-Za-z]",
     "internal functions of Tk (tkInt.h, tkIntDecls.h and "
     "tkIntPlatDecls.h); the public names start with Tk_"),
    (("Tk",), "c", r"^Tk_\w+Cmd$",
     "procedures of the built-in Tk commands (tkInt.h)"),
    (("Tk",), "c", r"^tkp?(?!(Plat|IntXlib)?StubsPtr$)[A-Z]",
     "internal variables of Tk (object types, stub tables and others)"),
    (("Tk",), "c",
     r"ToAscii$|^print(Point|Rect|Region|WindowTitle)$|^(classicEventNames|msgNames)$",
     "debug helpers of Tk on Mac OS X (tkMacOSXDebug.c)"),
    (("libcurl",), "c", r"^(Curl_|curlx_)",
     "internal functions of libcurl; the public names start with curl_"),
    (("libcurl",), "c", r"^curl_(jmpenv|memdebug)$",
     "internal state of the name resolver and the memory debugger"),
    (("libpcap",), "c", r"^gen_",
     "code generator of the filter compiler (gencode.h)"),
    (("libpcap",), "c", r"^pcap__|^pcap_(lex|parse|lval|char|nerrs|text|leng|in|out|wrap|restart)$",
     "scanner and parser of the filter compiler, made by lex and yacc "
     "with the prefix pcap_"),
    (("libpcap",), "c",
     r"^(bpf_error|bpf_optimize|icode_to_fcode|install_bpf_program|finish_parse|"
     r"lex_init|lex_cleanup|sappend|sdup|n_errors|no_optimize|"
     r"blocks|edges|levels|space|vmap|vnode_base|next_vnode|eproto_db)$",
     "internal functions and variables of the filter compiler and optimizer"),
    (("libpcap",), "c",
     r"^(pcap_(add_if|platform_finddevs|read|offline_read|fddipad|getnonblock_fd|"
     r"setnonblock_fd|strcasecmp)|add_addr_to_iflist|add_or_find_if|dup_sockaddr)$",
     "internal functions of libpcap (pcap-int.h)"),
    (("libsqlite3",), "c", r"^(?!sqlite3_)",
     "internal functions of SQLite; the public names start with sqlite3_"),
    (("libsqlite3",), "c",
     r"^sqlite3_(btree_trace|interrupt_count|malloc_failed|os_trace|search_count|sort_count)$",
     "test and trace counters of SQLite (sqliteInt.h)"),
    (("libssl",), "c", r"^(ssl|sslv2|sslv3|sslv23|ssl2|ssl3|ssl23|tls1|tlsv1)_",
     "internal functions of OpenSSL (ssl_locl.h); the public names start "
     "with SSL_"),
    (("libssl",), "c", r"^SSL(23)?_version_str$",
     "version strings of the protocol modules (ssl_locl.h)"),
]


def compile_private():
    """Return PRIVATE with each pattern compiled, as (groups, kind, regex, reason)."""
    return [(g, k, p if p == ALIAS else re.compile(p), r) for g, k, p, r in PRIVATE]


def fold(name):
    """Return NAME in lower case without the trailing underscores."""
    return name.lower().rstrip("_")


def private_names(name, cnames, classes, idents, iclasses, table):
    """Return (private, kept) for the group NAME.

    PRIVATE holds the names that match an entry of TABLE and that no
    header declares. KEPT holds the names that match an entry but that a
    header declares. Both are dicts: C name or "@class" -> reason.
    """
    out, kept = {}, {}
    folded = None
    for groups, kind, rx, reason in table:
        if groups is not None and name not in groups:
            continue
        if kind == "class":
            for c in classes:
                if rx.search(c):
                    (kept if c in iclasses else out).setdefault("@" + c, reason)
            continue
        if rx == ALIAS:
            if folded is None:
                folded = {fold(n) for n in cnames & idents}
            for n in cnames - idents:
                if fold(n) in folded:
                    out.setdefault(n, reason)
            continue
        for n in cnames:
            if rx.search(n):
                (kept if n in idents else out).setdefault(n, reason)
    return out, kept

def lib_includes(name):
    """Return the headers of the /usr/lib library NAME that exist in include/.

    An entry "DIR/*" stands for every header in include/DIR. libxml2's
    headers are in include/libxml2/libxml and are included as <libxml/...>.
    An entry "NAME.framework/HEADER" is a header of a framework in
    frameworks/, included as <NAME/HEADER>.
    """
    inc = os.path.join(HERE, "include")
    out = []
    for h in USR_LIB_HEADERS.get(name, []):
        m = re.match(r"([^/]+)\.framework/(.+)$", h)
        if m:
            if os.path.exists(os.path.join(HERE, "frameworks", m.group(1) + ".framework",
                                           "Headers", m.group(2))):
                out.append("%s/%s" % m.groups())
        elif h.endswith("/*"):
            folder = h[:-2]
            for f in sorted(glob.glob(os.path.join(inc, folder, "*.h"))):
                rel = os.path.relpath(f, inc)
                out.append(rel[len("libxml2/"):] if rel.startswith("libxml2/") else rel)
        elif os.path.exists(os.path.join(inc, h)):
            out.append(h)
    return out


def framework_of(install_name):
    """Return the top-level public framework of INSTALL_NAME, or None."""
    m = re.match(r"/System/Library/Frameworks/([^/]+)\.framework/", install_name)
    return m.group(1) if m else None


def lib_base(install_name):
    """Return the base name of a /usr/lib library ("libz" for libz.1.dylib)."""
    base = os.path.basename(install_name)
    base = re.sub(r"\.dylib$", "", base)
    base = re.sub(r"(\.[0-9A-Z]+)+$", "", base)
    base = re.sub(r"-[0-9.]+$", "", base)
    return base


def classify(symbols):
    """Split exported SYMBOLS into C names and Objective-C class names."""
    cnames, classes = set(), set()
    for name in symbols:
        if name.startswith(".objc_class_name_"):
            classes.add(name[len(".objc_class_name_"):])
            continue
        if not name.startswith("_") or name.startswith("__Z"):
            continue
        c = name[1:]
        if "$" in c or "." in c or c.startswith("_") or c.startswith("OBJC_"):
            continue
        cnames.add(c)
    return cnames, classes


def make_tree(root):
    """Lay out the headers of the repository as a sysroot in ROOT."""
    os.makedirs(os.path.join(root, "usr"))
    os.symlink(os.path.join(HERE, "include"), os.path.join(root, "usr", "include"))
    fwroot = os.path.join(root, "System", "Library", "Frameworks")
    os.makedirs(fwroot)
    src = os.path.join(HERE, "frameworks")
    for fw in sorted(os.listdir(src)):
        os.symlink(os.path.join(src, fw), os.path.join(fwroot, fw))
    return fwroot


def headers_of(fwdir, name):
    """Return the headers to include for framework NAME in FWDIR."""
    hdir = os.path.join(fwdir, "Headers")
    if not os.path.isdir(hdir):
        return []
    want = UMBRELLAS.get(name, [name + ".h"])
    if want is not None:
        got = [h for h in want if os.path.exists(os.path.join(hdir, h))]
        if got:
            return ["%s/%s" % (name, h) for h in got]
    out = []
    for dp, _, files in os.walk(hdir):
        for f in sorted(files):
            if f.endswith(".h"):
                rel = os.path.relpath(os.path.join(dp, f), hdir)
                out.append("%s/%s" % (name, rel))
    return sorted(out)


def declared(clang, root, includes, release, arch, flags=()):
    """Preprocess INCLUDES with the extra FLAGS and return (identifiers, classes, ok)."""
    if not includes:
        return set(), set(), False
    triple = "%s-apple-macosx%s" % ("powerpc" if arch == "ppc" else arch, release)
    text = "".join("#import <%s>\n" % h for h in includes)
    p = subprocess.run([clang, "--target=" + triple, "-isysroot", root,
                        "-isystem", os.path.join(root, "usr", "include", "libxml2")] + list(flags) + ["-E", "-P",
                        "-x", "objective-c", "-w", "-ferror-limit=0", "-"],
                       input=text, capture_output=True, text=True)
    out = p.stdout
    idents = set(re.findall(r"[A-Za-z_][A-Za-z0-9_]*", out))
    classes = set(re.findall(r"@interface\s+([A-Za-z_][A-Za-z0-9_]*)", out))
    return idents, classes, p.returncode == 0


def raw_idents(top):
    """Return the identifiers in the text of every header under TOP."""
    out = set()
    for dp, _, files in os.walk(top):
        for f in files:
            if f.endswith(".h"):
                with open(os.path.join(dp, f), errors="replace") as fh:
                    out |= set(re.findall(r"[A-Za-z_][A-Za-z0-9_]*", fh.read()))
    return out


def pct(have, total):
    """Return HAVE of TOTAL as a whole percentage, or "-" when TOTAL is 0."""
    return "%d%%" % (100 * have // total) if total else "-"


def main():
    """Parse the arguments, measure each framework and print the table."""
    ap = argparse.ArgumentParser()
    ap.add_argument("--release", default="10.4")
    ap.add_argument("--arch", default="ppc")
    ap.add_argument("--clang", default=os.environ.get("CLANG", "clang"))
    ap.add_argument("--update", metavar="FILE",
                    help="replace the table between the parity markers of FILE")
    ap.add_argument("--missing", metavar="FRAMEWORK",
                    help="print the public exported names that no header declares")
    ap.add_argument("--private", metavar="FRAMEWORK", nargs="?", const="",
                    help="print the private names that the public parity excludes "
                         "(all frameworks when FRAMEWORK is not given)")
    args = ap.parse_args()
    only = args.missing or args.private or None

    libs = exports.read(os.path.join(HERE, "exports", args.release, args.arch + ".exports"))
    groups = {}
    for name, lib in libs.items():
        fw = framework_of(name)
        if fw:
            key = ("framework", fw)
        elif name.startswith("/usr/lib/"):
            base = lib_base(name)
            if base in NO_HEADERS:
                continue
            key = ("lib", base)
        else:
            continue
        groups.setdefault(key, set()).update(lib.symbols)

    table = compile_private()
    tmp = tempfile.mkdtemp(prefix="parity-")
    rows = []
    try:
        fwroot = make_tree(tmp)
        for (kind, name) in sorted(groups, key=lambda k: (k[0] != "framework", k[1].lower())):
            if only and name != only:
                continue
            cnames, classes = classify(groups[(kind, name)])
            if kind == "framework":
                includes = headers_of(os.path.join(fwroot, name + ".framework"), name)
                flags = FLAGS.get(name, []) + ARCH_FLAGS.get((name, args.arch), [])
            else:
                includes = lib_includes(name)
                flags = LIB_FLAGS.get(name, [])
            flags = [f.replace("FW", fwroot) for f in flags]
            idents, iclasses, ok = declared(args.clang, tmp, includes, args.release, args.arch, flags)
            if kind == "lib" and name == "libSystem":
                # The C library has no umbrella header: read every header.
                idents |= raw_idents(os.path.join(HERE, "include"))
                ok = True
            priv, kept = private_names(name, cnames, classes, idents, iclasses, table)
            have = len(cnames & idents) + len(classes & iclasses)
            total = len(cnames) + len(classes)
            rows.append((kind, name, bool(includes), ok, total, have, len(priv)))
            if args.missing is not None:
                for n in sorted(cnames - idents):
                    if n not in priv:
                        print(n)
                for n in sorted(classes - iclasses):
                    if "@" + n not in priv:
                        print("@" + n)
            if args.private is not None:
                label = name + (".framework" if kind == "framework" else "")
                print("# %s: %d private names" % (label, len(priv)))
                for n in sorted(priv):
                    print("%s\t%s" % (n, priv[n]))
                if kept:
                    print("# %s: %d declared names that match a pattern (kept)" % (label, len(kept)))
                    for n in sorted(kept):
                        print("%s\t%s" % (n, kept[n]))
    finally:
        shutil.rmtree(tmp)
    if only is not None or args.private is not None:
        return

    lines = ["| %s | Headers | Exported | Declared | Parity | Private | Public parity |"
             % "Framework or library",
             "| --- | --- | ---: | ---: | ---: | ---: | ---: |"]
    tot = tot_have = tot_priv = 0
    for kind, name, has, ok, total, have, npriv in rows:
        label = name + (".framework" if kind == "framework" else "")
        state = "yes" if has and ok else ("errors" if has else "no")
        lines.append("| %s | %s | %d | %d | %s | %d | %s |" % (
            label, state, total, have, pct(have, total), npriv, pct(have, total - npriv)))
        tot += total
        tot_have += have
        tot_priv += npriv
    lines.append("| **All** | | %d | %d | %s | %d | %s |" % (
        tot, tot_have, pct(tot_have, tot), tot_priv, pct(tot_have, tot - tot_priv)))
    text = "\n".join(lines) + "\n"
    if args.update:
        with open(args.update) as f:
            doc = f.read()
        start, end = "<!-- parity table start -->\n", "<!-- parity table end -->"
        a, b = doc.index(start) + len(start), doc.index(end)
        with open(args.update, "w") as f:
            f.write(doc[:a] + text + doc[b:])
    sys.stdout.write(text)

if __name__ == "__main__":
    main()
