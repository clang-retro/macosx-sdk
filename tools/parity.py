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
import json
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
                "objc/objc-exception.h", "objc/objc-sync.h", "objc/hashtable.h",
                "objc/objc-auto.h", "objc/Object.h", "objc/List.h", "objc/Protocol.h",
                "objc/runtime.h", "objc/message.h"],
    "libz": ["zlib.h"],
    "libbz2": ["bzlib.h"],
    "libiconv": ["iconv.h", "localcharset.h"],
    "libcharset": ["libcharset.h"],
    "libxml2": ["libxml2/libxml/*"],
    "libxslt": ["libxslt/*"],
    "libexslt": ["libexslt/*"],
    "libcrypto": ["openssl/*"],
    "libssl": ["openssl/*"],
    "libcurl": ["curl/*"],
    "libncurses": ["ncurses.h", "term.h", "termcap.h"],
    "libform": ["form.h"],
    "libmenu": ["menu.h"],
    "libpanel": ["panel.h"],
    "libedit": ["histedit.h", "readline/readline.h", "readline/history.h"],
    "libpam": ["pam/pam_appl.h", "pam/pam_modules.h", "pam/pam_misc.h", "pam/pam_client.h",
               "pam/pam_mod_misc.h"],
    "libpcap": ["pcap.h"],
    "libsqlite3": ["sqlite3.h"],
    "libsasl2": ["sasl/sasl.h", "sasl/saslplug.h", "sasl/saslutil.h", "sasl/prop.h"],
    "libtidy": ["tidy/tidy.h", "tidy/buffio.h"],
    "libiodbc": ["sql.h", "sqlext.h", "iodbcext.h"],
    "libiodbcinst": ["iodbcinst.h"],
    "libcups": ["cups/cups.h", "cups/ppd.h", "cups/http.h", "cups/ipp.h",
                "cups/language.h", "cups/md5.h", "cups/array.h", "cups/file.h",
                "cups/dir.h", "cups/adminutil.h", "cups/backend.h", "cups/sidechannel.h",
                "cups/transcode.h", "cups/notify.h"],
    "libcupsimage": ["cups/raster.h", "cups/image.h"],
    "libbsm": ["bsm/libbsm.h"],
    "libpcap": ["pcap.h", "pcap-namedb.h"],
    "libresolv": ["resolv.h", "arpa/nameser.h", "dns.h", "dns_util.h"],
    "libipsec": ["netinet6/ipsec.h"],
    # Tcl 8.3. Its public interface is a part of the Tcl 8.4 interface
    # of Tcl.framework, thus the framework headers measure it.
    "libtcl8": ["Tcl.framework/tcl.h"],
    # The libraries of Mac OS X 10.5 (headers/darwin-10.5.manifest).
    "libapr": ["apr-1/*"],
    "libaprutil": ["apr-1/*"],
    "libneon": ["neon/*"],
    "libexpat": ["expat.h"],
    "libfcgi": ["fcgi_config.h", "fcgios.h", "fcgiapp.h", "fcgi_stdio.h"],
    "libwrap": ["tcpd.h"],
    "libxar": ["xar/xar.h"],
    "libffi": ["ffi/ffi.h", "ffi/ffi_common.h"],
    "libdtrace": ["dtrace.h"],
}
# The Subversion libraries (not the SWIG bindings) share one header folder.
for _svn in ("client", "delta", "diff", "fs", "fs_fs", "ra", "ra_dav", "ra_local",
             "ra_svn", "repos", "subr", "wc"):
    USR_LIB_HEADERS["libsvn_" + _svn] = ["subversion-1/*"]

# Extra compiler flags for /usr/lib libraries. FW is replaced with the
# Frameworks folder.
LIB_FLAGS = {
    "libtcl8": ["-DMAC_OSX_TCL", "-IFW/Tcl.framework/Headers"],
    # libffi of 10.5 needs MACOSX (ffi/ffi.h), and dtrace.h needs
    # _LONGLONG_TYPE for the 32-bit GElf types, as their projects build.
    "libffi": ["-DMACOSX"],
    "libdtrace": ["-D_LONGLONG_TYPE"],
    # The wide character functions of ncurses are for X/Open programs.
    "libncurses": ["-D_XOPEN_SOURCE_EXTENDED"],
    # Mac OS X builds libpcap with IPv6 support.
    "libpcap": ["-DINET6"],
}
# The APR and Subversion headers include the APR headers as <apr.h>.
# FW/../../.. is the top of the sysroot.
for _name in [n for n in USR_LIB_HEADERS if n.startswith(("libsvn_", "libapr"))]:
    LIB_FLAGS[_name] = ["-isystem", "FW/../../../usr/include/apr-1"]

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
    # AE and LaunchServices are in CoreServices from 10.5, but their
    # headers are in ApplicationServices in frameworks/ (build-sysroot.sh
    # moves them). With this flag, CoreServices.h finds and counts them.
    "CoreServices": ["-FFW/ApplicationServices.framework/Frameworks"],
    # The private headers of Tcl and Tk need the include paths and the
    # configure values that tclConfig.sh and tkConfig.sh give to
    # extensions (HAVE_UNISTD_H, HAVE_LIMITS_H).
    "Ruby": ["-IFW/Ruby.framework/Headers"],
    "Tcl": ["-DMAC_OSX_TCL", "-DHAVE_UNISTD_H=1", "-DHAVE_LIMITS_H=1",
            "-IFW/Tcl.framework/Headers", "-IFW/Tcl.framework/Headers/tcl-private"],
    "Tk": ["-DMAC_OSX_TCL", "-DMAC_OSX_TK", "-DHAVE_UNISTD_H=1", "-DHAVE_LIMITS_H=1",
           "-IFW/Tcl.framework/Headers", "-IFW/Tcl.framework/Headers/tcl-private",
           "-IFW/Tk.framework/Headers", "-IFW/Tk.framework/Headers/tk-private"],
    # The deprecated calls of krb5.h and KerberosLogin.h are public, but
    # the headers show them only when the program asks for them.
    "Kerberos": ["-DKRB5_DEPRECATED=1", "-DKERBEROSLOGIN_DEPRECATED"],
    # For 10.1 and 10.2, the schema keys of SystemConfiguration are macros
    # (CFSTR) and not extern declarations, as in the 10.4 SDK of Apple.
    # -dD keeps the macro definitions in the output, so these names count.
    "SystemConfiguration": ["-dD"],
}

# Extra compiler flags for a framework on one architecture. The vector
# interfaces of vecLib and vImage need AltiVec on PowerPC.
ARCH_FLAGS = {
    ("Accelerate", "ppc"): ["-maltivec"],
    ("vecLib", "ppc"): ["-maltivec"],
}

# For each framework, the groups of headers that go in a file of their
# own, after the first header of the umbrella list (OpenGL.h).
SEPARATE = {
    "OpenGL": [["gl3.h"]],
}

UMBRELLAS = {
    "AppKit": ["AppKit.h", "psops.h"],
    "OpenGL": ["OpenGL.h", "gl.h", "glext.h", "glu.h", "gluContext.h", "CGLDevice.h", "CGLIOSurface.h"],
    "GLUT": ["glut.h", "tube.h", "tube_gc.h", "glsmap.h"],
    "CoreAudio": ["CoreAudio.h", "AudioHardwarePlugIn.h"],
    "AGL": ["agl.h", "aglRenderers.h", "glm.h"],
    "AudioUnit": ["AudioUnit.h", "AudioUnitCarbonView.h"],
    "Kerberos": ["Kerberos.h", "CredentialsCache2.h", "gssapi.h", "gssapi_krb5.h", "krb.h",
                 "KClient.h"],
    # The headers that Python.h does not include (pymactoolbox.h,
    # structmember.h and others) are public too.
    "Python": None,
    # Tcl 8.5 has private headers in Headers/tcl-private, Tk 8.5 in
    # Headers/tk-private. They are in Apple's SDK.
    # The headers of Ruby need ruby.h before them. dl.h includes
    # <ruby.h> and <dlconfig.h>, as extensions do with -I of the headers.
    "Ruby": ["ruby.h", "rubyio.h", "rubysig.h", "re.h", "env.h", "node.h", "util.h",
             "version.h", "dln.h", "dtrace.h", "digest.h", "dl.h"],
    "Tcl": ["tcl.h", "tclTomMath.h", "tcl-private/tclInt.h", "tcl-private/tclCompile.h"],
    "Tk": ["tk.h", "tkIntXlibDecls.h", "tkMacOSX.h", "tk-private/tkInt.h", "tk-private/tkFont.h",
           "tk-private/ttkTheme.h", "tk-private/tkMacOSXInt.h", "tk-private/default.h"],
    "OpenAL": ["al.h", "alc.h", "alut.h"],
    "LDAP": ["ldap.h", "lber.h", "ldap_schema.h", "ldap_utf8.h"],
    # debuglog.h, sys_generic.h and winscard_msg.h declare names only for 10.1.
    "PCSC": ["winscard.h", "wintypes.h", "musclecard.h", "debuglog.h", "sys_generic.h",
             "winscard_msg.h"],
    "IOKit": ["IOKitLib.h", "IOCFPlugIn.h", "IOCFBundle.h", "IOCFURLAccess.h",
              "IODataQueueClient.h", "hid/IOHIDLib.h", "usb/IOUSBLib.h",
              "pwr_mgt/IOPMLib.h", "ps/IOPowerSources.h", "ps/IOPSKeys.h",
              "graphics/IOGraphicsLib.h", "graphics/IOAccelSurfaceControl.h",
              "adb/IOADBLib.h", "kext/KextManager.h",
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
                 "SecCmsSignerInfo.h", "SecSMIME.h",
                 # Public headers that the Security.h of 10.6 or 10.7 does not include.
                 "CodeSigning.h", "SecItem.h", "CMSDecoder.h", "CMSEncoder.h",
                 "SecAsn1Templates.h", "SecCodeHost.h", "SecureDownload.h", "SecRandom.h", "SecTask.h",
                 "SecTransformReadTransform.h"],
    "SecurityFoundation": ["SFAuthorization.h"],
    "SecurityInterface": ["SFAuthorizationView.h", "SFCertificatePanel.h",
                          "SFCertificateTrustPanel.h", "SFCertificateView.h",
                          "SFChooseIdentityPanel.h", "SFKeychainSavePanel.h",
                          "SFKeychainSettingsPanel.h", "SFAuthorizationPluginView.h"],
    "JavaVM": ["jni.h"],
    "WebKit": ["WebKit.h", "CarbonUtils.h", "HIWebView.h"],
    "AddressBook": ["AddressBook.h", "AddressBookUI.h"],
    "SystemConfiguration": ["SystemConfiguration.h", "SCDynamicStoreCopyDHCPInfo.h",
                            "DHCPClientPreferences.h", "SCPreferencesSetSpecific.h"],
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
    (("ApplicationServices",), "c",
     r"^CG(ApplicationProperty|BitmapContextDelegate|ColorCodeFragment|LogContext|Preferences|"
     r"LayerKit)[A-Z]|^CG(DefaultsCopyString|CFStringCreate|ErrorBreakpoint|GetMD5DigestOfBytes|"
     r"CopyBasicPropertiesOfImageAtPath|SetTransformNotificationHandler|TextClippingCreatePath|"
     r"WindowContextGetTransform|RectApplyInverseAffineTransform|PointInIconRef|RectInIconRef|"
     r"PathApplyByClosingSubpaths|(Function|Layer|Shading)NotificationCenter|"
     r"Shading(CreateCustom|CreateWithCallbacks|CreateWithCoreImage|CreateWithShading|"
     r"DelegateDrawShading|GetAuxiliaryInfo|GetBackground|GetDescriptor)|"
     r"Pattern(DelegateDrawPattern|GetAuxiliaryInfo)|"
     r"BitmapContext(GetTransform|SetData|SetDataWithAlpha)|"
     r"ColorSpace(CopyDefaultColor|CreateCodeFragment|GetMD5Digest|GetProcessColorModel|"
     r"SupportsOutput)|"
     r"Data(ConsumerClose|ConsumerCreateWithFilename|ProviderCreateWithFaultDataCallback|"
     r"ProviderCreateWithSwappedProvider|ProviderGetSize2|ProviderUngetBytePtr)|"
     r"Event(CopyIOHIDEvent|SetIOHIDEvent|CopyNextEvent|CreateNextEvent|CreateDataWithOptions|"
     r"CreateFromDataAndSource|GetUnflippedWindowLocation)|"
     r"Function(CopyPDFDescription|CreateLinearInterpolation|EvaluateFloat|"
     r"SetPDFDescriptionCallback)|Gradient(GetColorSpace|GetFunction|Print)|"
     r"PDF(ArrayGetOffset|DictionaryGetOffset|StringGetRawBytePtr|"
     r"ContentStreamCreateResolvedColor|ContentStreamGetDeviceColorSpace|ContextAddAnnotation|"
     r"ContextAddCatalogEntry|Scanner(Pop|Push)(MarkedContent|Table))|"
     r"PDFDocument(AuthenticateOwnerPassword|AuthenticateUserPassword|CopyInfoDictionary|"
     r"CopyOutputIntents|Error|GetErrorHandler|SetErrorHandler)|"
     r"PSConverterCreateSynchronous\w*)$|^kCG(PDFDocument|PSDSC)[A-Z]|"
     r"^kCG((Function|Layer|Pattern|Shading)WillDeallocate|AllowDebuggingDefaults|"
     r"ColorSpaceGenericRGBHDR|Domain|PSFeatureInfoKey|PSGenerateProtectedOutput|"
     r"PSOutputDeviceDPI|PSOutputFormatKey|TransparencyLayerContentBounds)$",
     "private CoreGraphics names of 10.5: PDF document internals, shading and pattern "
     "delegates, color code fragments, event serialization, preferences and logging"),
    (("ApplicationServices",), "c",
     r"^CTFont(CollectionCreateForLocale|CopyOTFontFeatureTable|CopyQuickdrawInstances|"
     r"CopySampleString|CreateForCharacters|GetTransformed\w+|MatchesPrimaryLanguage)$|"
     r"^CTFontDescriptor(CompareFontFamilyNames|CopyAvailableFontFamilyNames|"
     r"CopyAvailableFontNames|CreateMatchingFontDescriptorsWithOptions|"
     r"CreateWithAttributesAndOptions|GetSymbolicTraits|IsVisible|MatchesPrimaryLanguage)$|"
     r"^CTLine(CopyCaretPathForStringIndex|CopyHighlightPathForStringRange|"
     r"GetTypographicBoundsOfAttributedString)$|^CTTypesetterCreateLineWithOptions$|"
     r"^kCT(BaselineAttributeName|FontDesignLanguagesAttribute|FontQuickdraw\w+|"
     r"FontSystemPrefix|FrameHangingDescendersAttributeName|FrameIntegerLineMetricsAttributeName|"
     r"IntegerMetricsAttributeName|LineOptionAllowStringAccess|RenderingStyleAttributeName)$",
     "private Core Text names of 10.5 (font matching, QuickDraw font, caret path "
     "and frame options); the CoreText headers declare the public names"),
    (("ApplicationServices",), "class", r"^CTGlyphStorageInterface$",
     "internal glyph storage class of Core Text"),
    (("ApplicationServices",), "c",
     r"^PMQuartzFilter|^PM(CreatePaperInfoTicketFromPPDPaperName|LogError|"
     r"PPDCreateTranslated(Choice|Option)|PageFormatComputeAdjustedRects|"
     r"PaperGetStandardPaperName|PaperSetCustom|PrintSettingsToOptionsWithPrinter|"
     r"PrinterCopyMembers|PrinterCopyRequiredUserCredentails|PrinterGetConsumablesDisclaimer|"
     r"PrinterGetCustomPaperSizeHardwareSheetSize|PrinterGetImage|PrinterGetPrinterInfo|"
     r"PrinterIsGenericPrinter|PrinterIsTioga|PrinterIsTiogaPrinter|"
     r"PrinterRequiresUserCredentials|PrinterSetConsumablesDisclaimer|"
     r"PrinterSupportsMatchingMode|SessionBeginDocumentNoDialogPrivate|"
     r"Session(Disable|Enable)PresetsPopUp|Session(Get|Set)ColorMatchingModeLock|"
     r"SessionSetColorMatchingModeNoLock|SessionSetDefaultButtonTitleCFString|"
     r"Session(Get|Set)DocumentTags|SessionSetPrintingDialogTitleCFString|"
     r"TemplateCreateLightXML|TicketCopyKeys|TicketCreateMutableDict|TicketToLightXML)$|"
     r"^(PPDQuickLookIsPPD|addPercentEscapes|getMatchedMediaNameFromPrinter|"
     r"getPDFSpoolingFunctionCallbacks|parsePostScriptStatus|service_(en|dis)able(_job)?)$",
     "private Quartz filter, printer, session and ticket names of PrintCore (10.5)"),
    (("ApplicationServices",), "c",
     r"^ATS(CopyFontForAutoActivationIfNecessary|CopySpecifiedSetting|FontCanBeAutoActivated|"
     r"FontCopyAutoActivationConfirmDialogResult|FontCopyMDQueryResult|"
     r"FontCopyPostSriptNameAndFindSuitcaseFromLWFN|FontFindSuitcaseFromLWFN|FontFindWithROS|"
     r"FontQueryHasHandler|IsFontFileX|SendFontQuery)$|^kATSAutoActivationConfirm|"
     r"^kATSValidation(GenerateFontChecksum|IgnoreDumpFiles|SkipDuplicateFontCheck)$|"
     r"^(kSpeechBlockTemporarilyProperty|kVoiceSupportedCharacters|"
     r"kVoiceIndividuallySpokenCharacters|SRSetSecurityFlags|HIDPIGetScaleFactor|"
     r"MSHMIGSourceSet(NoSendersCallback|SendOnceCallback)|"
     r"DCM(CopyParametersFromData|CreateDataWithParameters)|"
     r"kAX(ParagraphStyleTextAttribute|TextAlignmentKey|VisualTextAlignmentKey))$",
     "private font auto-activation, speech, Mach message and accessibility names "
     "of ATS, SpeechSynthesis and HIServices (10.5)"),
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
    (("Carbon",), "c",
     r"^PM(Command|Compatibility|Manufacturer|Model|Serial)(Abbrv2?)?String$|"
     r"^PM(CreatePrinterInfoController|CreatePrinterSupplyController|DriverSupportsPrinter|"
     r"ExtractDriverName)$|^PMPrepareAppKit|^USB(GetDeviceID|GetDeviceInfo2?|IteratePrinters)$|"
     r"^(CheckPrinterList|ComputerLocation|addPrinter|dprintf|examineBundle|examineFile|"
     r"getAttributesForPrinters|getKnownDevices|getPrinterNames|getPrinters|kInitialTuples|"
     r"kMaxBackoff|kMetaDataDictionaryKey|kTimeToLive|openPreferencesPane|"
     r"stringWithKnownEncodings|supports(Current|Intel|PowerPC)Arcitecture|MatchNameAndQueueID|"
     r"ProcessDirectory)$",
     "internal printer browser, printer setup and AppKit bridge functions of the "
     "Print framework (10.5)"),
    (("Carbon",), "class",
     r"^(AppleTalk(LookupBrowser|Printer)|ConnectionInfo|DNSSD(Browser|Configure|Printer)|"
     r"IOMHost|IOModule|LookupInfo(Item|List)|PBM(Host|Module)|PM(Banner|BarBackground|"
     r"BrowserNoUIPlugin|BrowserPlugin|BrowserPrinter|Host|Module|PluginsManager)|"
     r"PPD(Banner|Manager|PopUpButton)|Printer(Configure|Inspector)|Shared(Browser|Printer)|"
     r"Tioga(Host|Module|ModuleCache|ModuleFactory))$",
     "Objective-C classes of the printer browser and printer setup plug-ins of the "
     "Print framework (10.5)"),
    (("Carbon",), "c",
     r"^HI(LevelIndicator|Drag|MenuItemView)[A-Z]|^HIMenu((Copy|Set)ItemViewClass|GetItemView)$|"
     r"^HIView(DrawNSImage|(Retain|Release|Set)ImageContent|CopyImageContentWithSize|"
     r"GetThemeTextInfo|SetUpTextColor)$|^HIWindow(GetThemeBackground|SetToolbarView)$|"
     r"^(CreateCGImageFromPixMapList|GetPixMapList\w*|GetPreviousMenu|InvalidateMenuBarFilter|"
     r"KeyEventMatchesUniCharAndModifiers|KeyEventSetDerivedData|PostFakeMenuSelectionEvent|"
     r"ProcessInputSourceSwitchEventCandidate|RegisterUndoEventForHIObject|"
     r"SetCocoaAccessibilityCallbacks|(New|Dispose|Invoke)EventParamPromiseUPP|"
     r"KLCreateKCAPDataForKbdType|OpenDotInkWebPage|HIEditUnicodeTextSetFormatter|"
     r"kFontPanel(BackgroundColorAttributeName|MouseTrackingState))$",
     "private level indicator, drag tracking, menu item view, image content, "
     "Cocoa bridge and keyboard functions of HIToolbox (10.5)"),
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
    (("CoreServices",), "c",
     r"^(CFURL(Request|Response|Connection|Credential|Cache|Protocol|Download|ProtectionSpace|"
     r"AuthChallenge)|CFCachedURLResponse|CFHTTPCookie|CFHTTPConnection|CFNScheduling|Ntlm)[A-Z]|"
     r"^kCFURL(Connection|Credential|Response)[A-Z]|"
     r"^kCFStreamProperty(CONNECT|PreviousCONNECT|DataContext|HTTPErrorOnLostConnection$|"
     r"HTTPRequest$|ProxyExceptionsList$|UseAddressCache$)|"
     r"^(kCFStreamErrorHTTPConnectionLost|kCFHTTPRedirectionResponse|"
     r"kCFStreamSocketSecurityLevelTLSv1SSLv3|CFHTTPAuthenticationAllowsSingleSignOn|"
     r"CFNetServiceIsBonjourAvailable|CFReadStreamCreateWithFormArray|"
     r"CFStreamCreatePairWithNetServicePieces)$",
     "private URL loading, cookie, cache, credential and download layers of "
     "CFNetwork (Foundation uses them; they are public only in later releases)"),
    (("CoreServices",), "c", r"^kNW(Node|Browser)[A-Z]",
     "constants of the private network browser (NWNode, NWBrowser)"),
    (("CoreServices",), "c",
     r"^kCSBackup|^k(Backups?|Snapshot)[A-Z]|^(kCompletionDateXAttrKey|kCSBackToMyMacStateChanged|"
     r"kCSAOSResourcesUpdatedNotification)$",
     "keys and notifications of the Time Machine backup daemon; BackupCore.h "
     "declares only CSBackupSetItemExcluded and CSBackupIsItemExcluded"),
    (("CoreServices",), "c",
     r"^kMD(Indexing|Config|S[A-Z]|ExclusionsNotification$|ServerPortName$|ScopeArray$)|"
     r"^kMDQuery(Batch|GroupMaxCount$|IsLive$|MatchOnlyFinderFiles$|MatchSupportFiles$|"
     r"MaxCount$|ResultMatchedFields$|String|WantsPerfData$)|"
     r"^MDItem(Set|Remove)Attribute|^MDItem(CopyAttributesBulk|CreateForAbsolutePaths|"
     r"SetLocalizedAttribute)$|^MDQuery(IsStopped|SetMatchesSupportFiles)$|"
     r"^kMDAttribute(Array|PreviewValues|RelatedValues)$|^kMDItem(DocumentLineage|SupportFileType)$",
     "private indexing, configuration, server and attribute setter names of "
     "Metadata (Spotlight)"),
    (("CoreServices",), "c",
     r"^DCS(?!CopyTextDefinition$|GetTermRangeInString$)[A-Z]|^k?IDX[A-Z]|"
     r"^(kDCSActiveDictionariesChangedNotification|CopySimpleDefinitionForTerm)$",
     "private dictionary panel and dictionary index (IDX) functions of "
     "DictionaryServices; DictionaryServices.h declares DCSCopyTextDefinition "
     "and DCSGetTermRangeInString"),
    (("CoreServices",), "c",
     r"^CSIdentityStore|^CSIdentity(CreateUser|CreateGroup|GetVariant)$|"
     r"^(IdentitySyncDotMacUserCert|kCS(Default|Local|Network)IdentityAuthority|"
     r"kCS(Local|Network|System)IdentityStoreName)$",
     "private identity store layer of the Identity Services; the public "
     "functions use CSIdentityAuthorityRef"),
    (("CoreServices",), "c",
     r"^kLSSharedFileList(AFP|FTP|NMB|SMB|Sharing|SharePoints|GuestAccess|TimedShutdown|"
     r"CancelShutdown|Automounted|Dock|FavoriteServers|Managed|NetworkBrowser|RecentHostItems|"
     r"Restricted|SavedSearches|VolumesShow|ApplicationRecentDocuments|"
     r"Item(Locked|Managed|Persistent|ShareName|SharePointNotAvailable)$)|"
     r"^LSSharedFileList(InsertItemAlias|ItemCopyAliasData|ItemSet)$|^SFLItemGetURLRef$",
     "private lists (file sharing, Dock, sidebar settings) and alias calls of "
     "the shared file lists"),
    (("CoreServices",), "c",
     r"^kLS((Computer|Network|RemoteDisc)RootCanonicalName|"
     r"(Local|Network|System|User)LibraryBundleIdentifier|ItemArchitectures\w+|"
     r"ItemDisplayKindWithPlatformInfo|ItemIsInBackupSnapshot)$|^LSGetOpenRoles$|"
     r"^kUTType(AppleMac|ApplicationsFolder|Computer|Device|DotMac|DropFolder|FileSharepoint|"
     r"GenericPC|LibraryFolder|NetworkNeighborhood|ServersFolder|UnixExecutable)$|^kUTTagClassDeviceModelCode$|"
     r"^UTTypeCopy(Child|Parent)Identifiers$|^UTTypeShow$",
     "private item attributes, device and folder types and type tree calls of "
     "Launch Services"),
    (("CoreServices",), "c",
     r"^kFS(FileManagerVolumeProperty|VolumeProperty|VolumeRefNum|"
     r"Is(Airport|NetworkOptical|TimeMachine)Volume|ReservationPidArray)|"
     r"^FS(Path)?(Copy|Move)Object(Async|Sync)WithCallbacks$|"
     r"^FS(Path)?(Copy|Set|Remove)ExtendedAttribute",
     "private volume property, extended attribute and callback copy calls of "
     "the File Manager"),
    (("CoreServices",), "c",
     r"^kIS(Icon|ARGB|CGImageRef)|^(GetIconRefFromUTI|GetIconRefFromSharedImageRef|"
     r"GetSharedImageRefFromIconRef|IsDataAvailableInImageRef|DebugDumpGestalt|DebugGestalt|"
     r"DebugGestaltStr|GetScriptManagerVariable_Internal|"
     r"SetScriptManagerVariable_KeyScriptOverride|LMInvalidateKeyCache|PrintFSRefPath|"
     r"SKIndexFlushCache|SKIndexShouldFlushCache|SKSetDefault|gSCKnownSKPlugins|gSKGlobalFlags|"
     r"UCCompileuchr|UCCreateUSetForUchr|UCGenerateSwappedUchr|CreateUSetForKCHR|"
     r"GetFolderNameUnicode|AEDescribeDesc|mach_msg_dispatch\w*|mach_port_set_queue_limit)$",
     "private icon image, debug, script, keyboard layout and SearchKit cache "
     "functions of 10.5"),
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
    (("QuartzCore", "CoreVideo"), "c",
     r"^CVDisplayLink(CreateWithDisplays?|GetCurrentDisplay|SetCurrentDisplay|SetDisplayCallback|"
     r"SetPaused|SetRenderCallback)$|"
     r"^CVImageBuffer(DeleteImageTexture|GetBufferBackingSize|GetPixelFormatType|HasCleanRect|"
     r"ProvideImageData|ProvideImageTexture|Set(CleanAperture|ColorSpace|DisplayDimensions|"
     r"FieldCount|PixelAspectRatio))$|"
     r"^CVOpenGLTexture(BackingImage|BufferBackingImage|CopyBacking|GetBounds|GetCGLContextObj|"
     r"GetCleanRect|GetSize)$|^CVOpenGLBufferGet(DisplayMask|PBuffer|SurfaceID)$|"
     r"^CVPixelBuffer(CreateFromCVImageBufferRef|GetAttributes|GetBufferBacking|"
     r"IsCompatibleWithAttributes)$|"
     r"^CVPixelFormatDescriptionGet(DescriptionWithPixelFormatType|PixelFormatTypes)$|"
     r"^CVObjectGetTypeID$|^kCVOpenGLTexture(BottomField|BottomHalf|FieldKey|TopField|TopHalf)$|"
     r"^kCVOpenGLBufferFlipped$|^kCVBufferBackingWillDeallocate$|"
     r"^kCVPixelBuffer(BaseAddressAdjustmentKey|BytesPerRowKey|CustomMemoryLayoutCallbacksKey|"
     r"PixelFormatDescriptionKey)$|"
     r"^kCVPixelBufferPool(AdjustableBaseAddressGranularityKey|AllocationThresholdKey|"
     r"WorstCaseBytesPerRowKey)$|^kCVPixelFormatComponents$|"
     r"^kCICVImage(TextureCache|TextureMaxHeight|TextureMaxWidth|TextureCacheOptions|Buffer)$|"
     r"^(CoreVideo|QuartzCore)VersionNumber$",
     "internal Core Video functions and keys: display link, image buffer and texture "
     "internals, backing images and pixel buffer layout keys"),
    (("QuartzCore",), "c",
     r"^CA(AtomGetString|InternAtom|CodingImageFormat|DebugLayerRelease|EncodeBackingStores|"
     r"EncodeLayerTreeToFile|Get(CurrentImageBytes|DebugFlags|FrameCounter|MaximumImageBytes|"
     r"TransactionCounter)|SetDebugFlags|LayerFrameAffineTransform|Point\w*|VolumeNull|_CG\w+)$|"
     r"^CATransform3D\w+_$|^CATransform3D(ConcatAffineTransform|TranslateRight)$|"
     r"^kCA(Atom|Attribute|Subtype|Render|Context)[A-Z]|"
     r"^kCAFilter(Clear|Copy|Dest\w+|Source\w+|Fog|GaussianBlur|Lanczos|Lighting|Multiply\w*|"
     r"PlusL|Reflection|Xor)$|^kCATransactionAnimationDelegate$",
     "internal atoms, debug, coding and geometry functions of Core Animation, and the "
     "attribute and compositing filter names of its private CAFilter class"),
    (("QuartzCore",), "c",
     r"^kCAEmitterLayer[A-Z]|^kCAFilterTrilinear$|^kCATransactionAnimationTimingFunction$",
     "Core Animation names that are public only from Mac OS X 10.6 (emitter layers, "
     "trilinear filter, transaction timing function); the 10.5 interface does not have them"),
    (("QuartzCore",), "class",
     r"^CA(BoxLayoutManager|CodingProxy|Context|ContextImpl|Filter|MLParser|PDFLayer|"
     r"ScriptContext|ScrollLayoutManager|SlotProxy|SublayerEnumerator|TableLayoutManager|"
     r"WrappedLayoutManager)$",
     "internal classes of Core Animation (render contexts, coding, layout managers)"),
    (("QuartzCore",), "class", r"^CA(EmitterCell|EmitterLayer|TransformLayer)$",
     "Core Animation classes that are public only from Mac OS X 10.6"),
    (("QuartzCore",), "c",
     r"^kCIContext(ColorCubeSize|DefaultCGImageFormat|DownsamplingMode|ImageTileSize|"
     r"InlineAffineTransforms|MaxCacheFraction|MaxCacheSize|OpenGLShareContext|OptimizeCaching|"
     r"ParametricColorMatching|Quality|ReorderAffineTransforms|Version)$|"
     r"^kCIFormat(ARGB16|ARGBf|BGRX8|CbYCrY8|I16|I8|If|Ih|Nil|RGB16|RGB8|RGBA14|RGBf|RGBh|XRGB8|"
     r"YCbYCr8)$|"
     r"^kCIImage(Accumulator(Abortable|ColorSpace)|Apply\w+VideoFilter|AutoApplyVideoFilter|"
     r"Flipped|IgnorePixelFormatFor601Fixup|Opaque|Premultiplied)$|"
     r"^kCIKernel(File|FileExtension|Message\w+)$|^kCIApplyOption(Format|OpaqueShape)$|"
     r"^kCIAttributeFilterCategory$|^kCICategory(ApplePrivate|LightingEffect)$|"
     r"^kCIFilter(AddedNotification|Attributes|Class)$|^kCIHasCustomInterface$|"
     r"^kCI(Inputs|Outputs)$|^kCIPlugIn(FilterList|Version)$|"
     r"^kCISampler(Blur|BlurFormat|FilterPoint|WrapPeriodic)$|"
     r"^CI(CreateCGImageRefFromYCbCrData|GetCGImageRefFromBayerData|PlugInFlags)$",
     "internal context options, pixel formats, image options, kernel messages and plug-in "
     "keys of Core Image"),
    (("Quartz",), "class",
     r"^IK(?!(ImageBrowserView|ImageView|ImageEditPanel|PictureTaker|SaveOptions|Slideshow|"
     r"FilterUIView|FilterBrowserView|FilterBrowserPanel)$)|^QFilter|"
     r"^(AccessibleThumbnail|CIFilterListProvider|CIMutableVector|CIVectorView|"
     r"NSAffineTransformView|NSMutableAffineTransform)$",
     "internal classes of Image Kit (cells, caches, animations, editors, slideshow engines) "
     "and of the Quartz Filters editor"),
    (("Quartz",), "class",
     r"^PDF(HUD\w*|CoachMark\w*|Preview\w+|Thumbnail|ThumbnailDisplayView|ViewAnimation|"
     r"ViewController|FadeOutAnimation|PulseAnimation|PageTransition|PopupView|DisplayView|"
     r"MatteView|PrintView|OutputLink|PageRange|Form|FormField|AppearanceCharacteristics|"
     r"ActionLaunch|ActionURI)$",
     "internal view, animation, print and form classes of PDF Kit"),
    (("Quartz",), "c",
     r"^IK(Accelerate|Alloc|Animat|ArrayOf|BezelGroupType|BitmapRep|CG|Cache|Camera|Create|"
     r"CurrentTime|DecelerateTime|Default|Fast|FilterBrowser(HideCancelAndOKButtons|"
     r"UseNarrowLayout)$|FilterPboardType|Flip|GIF|GL|Group|IconImage|ImageBrowser(Animation|KVO|"
     r"Task|CellsHighlighted(Subtitle|UnfocusedTitle))|ImageCrop|ImageFlow|ImageWithMovieHoles|"
     r"InlinePreviewImage|Intersection|Limit|Load|Middle|Mipmap|NS|Nv|OpenGL|"
     r"PictureTakerShow(AddressBook|Empty)Picture|Push|QuickLook|Range|Raw|Register|Round|"
     r"Sigmoide|SizeOfIcon|Slideshow(AutoShowMenuBar|GetHostTime|ModeQuickLook|RunWithOptions|"
     r"Stop)$|Task|Text|Texture|Thumb|Time|TimingFunction|ToolModePaste$|Union|Unregister|Update|"
     r"Write)|^kIK[A-Z]",
     "internal functions and keys of Image Kit (texture, cache, animation, task and image "
     "conversion helpers), and keys that are public only from Mac OS X 10.6"),
    (("Quartz",), "c",
     r"^kQFilter|^QuartzFilter[A-Z]|^(UpdateQFilterInfo|filterFileIs\w+|localized|"
     r"k(BPC|Custom|Intermediate|SrcIntent|Target|TrgIntent)Names|"
     r"kQuartzFilterManagerOtherNotification)$",
     "internal C interface and property keys of Quartz Filters; the public interface is the "
     "QuartzFilter and QuartzFilterManager classes"),
    (("Quartz",), "c", r"^PDFHUD",
     "controls and notifications of the internal heads-up display of PDF Kit"),
    (("Quartz",), "c",
     r"^QC(Composition(From|To|sFrom)\w*|PatchFrom\w*|PatchTo\w*|DataFromComposition|"
     r"InfoFromComposition|FileIsComposition|Compute\w+|GL\w+|HostTime|ResolveAliasPath|"
     r"RestorePatchInputParameters|SavePatchInputParameters|PathFromState|StateFromPath|"
     r"Add\w+|Append\w+|Count\w+|Get\w+|PixelFormatCompatibility_\w+|ProFX\w*)$|"
     r"^QC(CompositionAttribute(ApplePrivate|ExcludedHosts|ExclusiveHosts|Protocols|Source|"
     r"ThumbnailData)Key|PlugInAttributeApplePrivateKey|Runtime(Event|MouseLocation)Key)$|"
     r"^kQCNullMD5$|^Quartz(Composer)?Version(Number|String)$",
     "internal composition file, movie track, OpenGL and pixel format functions and "
     "private keys of Quartz Composer, and the version symbols of Quartz"),
    (("Quartz",), "c",
     r"^(BeginTrackingWithEvent|CGAffineTransformExtractAngle|DrawCheckerboard|"
     r"FindMaxTextureSize|HandleQ8|HandleUSBMiscellaneousClassDevice|"
     r"MyAffineTransformEqualToTransform|ValueTransformerInit|control(Height|Size|Width)"
     r"FromConfiguration|fontFromConfiguration|gFilterListProvider|gValueTransformerInitialized|"
     r"getFilenameForEncoding|getFilepathFromObjectDetermineEncoding|getRmax|writeCGImageToFile|"
     r"bitmapContextCreate|scaleRectToRect|kIrisStateKey)$",
     "internal helper functions of Image Kit, Quartz Composer and Quartz Filters"),
    (("QTKit",), "c",
     r"^(HY[A-Z]|Tundra|QTObjectToken|QTO(Get|Set)ObjectForPrimitive|QTORemoveObjectPrimitive|"
     r"QTCAImageQueue|"
     r"QTCG|QTImageBuffer|"
     r"QTImageConsumer|QTDisplay|QTSurfaceRenderer|QTVideoRendererWebKitOnly|QTOpenGLContext|"
     r"QTSecurityPolicy|QTLocalizedString|QTKitError(Exception|Value)$|QTConvert|"
     r"QTGet(Image|Resolved|Active|"
     r"DisplayConfiguration)|QTSetImageConsumer|QTVisualContextAttributes)|"
     r"^(QTErrorFromOSStatus|QTMediaTypeStringForOSType|QTAcceleratedDisplayMask)$|"
     r"^QTMovieFrameImage(CloneMovie|ForceNoVisualContexts|ForceVisualContexts|"
     r"PegLoopingTimeToDuration|PreflightVisualData|PreviousKeyframeOK|SessionMode|StopMovie)$|"
     r"^(CopyNSImageToGWorld|CreateNS(Data|Object)DataRef|MovieControllerFilter(After|Before)|"
     r"NSObjectWrite64|OutputNow_NSVCView|RegisterNS(Data|Object)HandlerComponent|"
     r"compareImageRepsAccordingToQTFriendliness|copyBitmapRepToGWorld|"
     r"create(OpenGLTexture|PixelBuffer)Context|dimensionsTypeForApertureMode|"
     r"drawImageDataToGWorldWithGraphicsImporter|drawPICTDataToGWorldWithQuickDraw|"
     r"friendlinessofNSImageRep|getBitsFromNSData|getCapabilitiesFromCGLContext|"
     r"kOldEqualizer\w+|objectDictionary|qtUtilities)$",
     "internal renderers, image consumers, display, object token and GWorld helpers of "
     "QTKit (10.5)"),
    (("QTKit",), "c",
     r"^QTMovie(AllowPersistentCacheAttribute|AudioBalanceAttribute|AudioChannelsAttribute|"
     r"AudioFadeAttribute|AudioGainAttribute|AudioIsMutedAttribute|"
     r"BackgroundColorDidChangeNotification|BalanceDidChangeNotification|"
     r"BassDidChangeNotification|BoxIsOpaqueDidChangeNotification|"
     r"CanDRMInteractWithUserAttribute|CompositingModeDidChangeNotification|"
     r"ControllerDidChangeNotification|DataHandlerSyncReadTimeoutAttribute|"
     r"DrawsMovieBoxBackgroundColorDidChangeNotification|ErrorNotificationParameter|"
     r"FadeDidChangeNotification|IdleImportOKAttribute|ImageConsumersDidChangeNotification|"
     r"ImageConsumersWillChangeNotification|IsDRMAuthorizedAttribute|IsDRMProtectedAttribute|"
     r"MIMETypeAttribute|MovieAttributesKey|MovieBoxBackgroundColorDidChangeNotification|"
     r"MovieObjectKey|MovieStructureAvailableCallbackAttribute|MutedDidChangeNotification|"
     r"PrerollCompleteNotification|PreventRefMoviesAttribute|TrebleDidChangeNotification|"
     r"UsesPreferredLanguageAttribute|VisualBackgroundColorAttribute|"
     r"VisualBrightnessAttribute|VisualContrastAttribute|"
     r"VisualDrawsMovieBoxBackgroundColorAttribute|VisualHueAttribute|"
     r"VisualMovieBoxBackgroundColorAttribute|VisualMovieBoxIsOpaqueAttribute|"
     r"VisualSaturationAttribute|VolumeMeteringIsEnabledAttribute|VolumePeakLevelsAttribute|"
     r"VolumePowerLevelsAttribute|WouldUseVisualContextDidChangeNotification)$|"
     r"^QTTrack(AudioGainAttribute|AudioIsMutedAttribute|BalanceAttribute|"
     r"BalanceDidChangeNotification|BassDidChangeNotification|"
     r"CanDRMInteractWithUserAttribute|ChapterlistAttribute|ContentsAttribute|"
     r"DeinterlaceVideoAttribute|HighQualityVideoAttribute|HrefAttribute|"
     r"IsDRMAuthorizedAttribute|IsDRMProtectedAttribute|LanguageAttribute|MaskAttribute|"
     r"MatrixAttribute|MediaTypeInMediaAttribute|MutedDidChangeNotification|"
     r"NeverPurgeTrackAttribute|OperationColorAttribute|PositionAttribute|"
     r"PreloadTrackAttribute|SingleFieldVideoAttribute|SourceDimensionsAttribute|"
     r"SourcePositionAttribute|TransferModeAttribute|TrebleDidChangeNotification|"
     r"VolumeDidChangeNotification)$|"
     r"^QTMovie(ViewEditable|ExportHighResolutionAudioFeatures|InitializedOnWrongThread)$",
     "private movie and track attributes and notifications of QTKit; the public ones are "
     "declared in QTMovie.h and QTTrack.h"),
    (("QTKit",), "class",
     r"^(?!QT(Movie|MovieView|MovieLayer|Track|Media|DataReference|FormatDescription|SampleBuffer|"
     r"CompressionOptions|Capture(Connection|Device|DeviceInput|Input|Output|FileOutput|"
     r"MovieFileOutput|DecompressedVideoOutput|VideoPreviewOutput|AudioPreviewOutput|Session|"
     r"View|Layer))$)",
     "internal classes of QTKit (renderers, texture caches, capture devices, enumerators); "
     "QTCaptureAudioDataOutput and the QTCompressionOptions subclasses are public only "
     "from 10.6"),
    (("ScreenSaver",), "c",
     r"^(SSD|SSM)[A-Z]|^SSDotMac|"
     r"^SS(InitRandom\w*|RandomInt|RandomFloat|RandomPointForSizeWithinBounds|"
     r"CenterRectInRect|ScreenIsMirrored|ScreenSaverWindowLevel|GetScaleFactor)$|"
     r"^(PhotoRSS\w+|LWNotifyScreenLockPrefChanged|ModuleNameSort|PictureFolderModuleNameSort|"
     r"ILVersionFromString|ShouldUseComputerNameAsDefault)$",
     "internal defaults keys, menus, random helpers and photo feed functions of the screen "
     "saver engine; the public helpers are inline functions in ScreenSaverView.h"),
    (("ScreenSaver",), "class", r"^ScreenSaver(?!(View|Defaults)$)",
     "internal classes of the screen saver engine and of its preference pane"),
    (("InstallerPlugins",), "c", r"^k?IFX|^TMC_|^(logdatasource_notify|regExCompare)$",
     "internal names of the Installer application"),
    (("InstallerPlugins",), "class",
     r"^(IFX|IA[A-Z])|^(CellImageLayer|InstallerAutoTextView|InstallerSizeTransformer|"
     r"InstallerTextView)$",
     "internal view and window classes of the Installer application"),
    (("ScriptingBridge",), "class",
     r"^SB(AppContext|\w*AppLocator|Proxy\w*|RelativePosition)$",
     "internal classes of Scripting Bridge (application locators, proxies)"),
    (("JavaScriptCore",), "c", r"^(KJS_|WTF|jscore_|kjs_)",
     "internal KJS, WTF and memory introspection functions of JavaScriptCore"),
    (("LatentSemanticMapping",), "c",
     r"^LSM(MapCreate(SR|Text)LanguageModel|TextCreateFromSR\w+)$",
     "private functions that connect Latent Semantic Mapping to the speech recognizer"),
    (("PubSub",), "c",
     r"^(PSAgentFrameworkMain|PS(Atom|DotMac|Upload)PublishingProtocol|"
     r"PSFeedPublishingNotification)$",
     "the feed agent and the private publishing interface of PubSub"),
    (("PubSub",), "class",
     r"^PS(Aggregate|FeedURLUtils|PublishedEntry|PublishedFeed|SCGIProtocol|Utils|"
     r"WebScriptWordMatcher)$",
     "internal classes and the private publishing classes of PubSub"),
    (("QuickLook",), "c",
     r"^QL(?!(Thumbnail|Preview)Request|ThumbnailImageCreate$)|"
     r"^kQL(?!ThumbnailOption(IconMode|ScaleFactor)Key$|"
     r"PreviewProperty(DisplayName|Width|Height|StringEncoding|MIMEType|TextEncodingName|"
     r"Attachments|AttachmentData)Key$|PreviewContentIDScheme$)|"
     r"^(QuickLookVersion\w+|gQLCrashReporterInfo)$",
     "private Quick Look client, server, icon and drawing interfaces; QLThumbnail and the "
     "other names are public only from Mac OS X 10.6"),
    (("CalendarStore",), "c",
     r"^(?!Cal(Calendars|Events|Tasks)Changed(Externally)?Notification$|"
     r"Cal(SenderProcessID|UserUID|InsertedRecords|UpdatedRecords|DeletedRecords)Key$|"
     r"CalCalendarStoreErrorDomain$|CalCalendarType(Birthday|CalDAV|IMAP|Local|Subscription)$|"
     r"CalAlarmAction(Display|Email|Procedure|Sound)$|"
     r"CalAttendeeStatus(NeedsAction|Accepted|Declined|Tentative)$|CalDefaultRecurrenceInterval$)",
     "internal names of iCal and of the CalDAV, iCalendar and Core Data stores of the "
     "framework; the public names are in CalCalendarStore.h and the other public headers"),
    (("CalendarStore",), "class",
     r"^(?!Cal(CalendarStore|Calendar|CalendarItem|Event|Task|Alarm|Attendee|RecurrenceRule|"
     r"RecurrenceEnd|NthWeekDay)$)",
     "internal classes of the CalDAV, iCalendar and Core Data stores; the public classes "
     "are CalCalendarStore, CalCalendar, CalEvent, CalTask and the other Cal classes"),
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
    (("QuickTime",), "c",
     r"^(AudioContext|ChannelLayoutAccumulator|QTSecurityPolicy|QTMovieStatus|QTMovieExportSession|"
     r"QTUIPanel|Private|VisualCompositorVU)[A-Z]|^kQT(ClosedCaption|Subtitle)[A-Z]|"
     r"^QTMetaData(GetContainerProperty\w*|SetContainerProperty|GetItemWithPersistentID|New\w*)$|"
     r"^QT(Copy|Set|Update)(Movie|Track)ProfileInformation$|^QT(Copy|Get|Set)SampleMetaData\w*$|"
     r"^QTSampleTableCopyMetaData$|"
     r"^QTComponentPropertyListenerCollection(AddDeferredListener|DispatchDeferredIfNeeded|"
     r"MakeDeferrable)$|"
     r"^(AudioAnalyzerCreateForTrack|AudioChannelLayoutContainsDuplicateDescriptions|"
     r"ValidateAudioChannelLayout|ClockGetFastDispatchInfo|ClockGetSampleForHostTime|"
     r"ClockSetSampleOffset|ClockSetSampleOffsetAndLatency|ClockUpdateSoundSamplesAndTimeStamp|"
     r"GetMP4ASBDfromESDS|GetTimeBaseTimesForLastChange|ICMCompressionSessionSmash|"
     r"MCSetMouseStateCallback|OpenADataHandler2|QTBuildListOfExportComponents|QTBuyProNow|"
     r"QTGetBuyProURL|QTCopyUnclonedMediaIntoClonedMedia|QTCountChildrenOfTypeWithSizeCheck|"
     r"QTCreateNumericKeyForOSTypePair|QTGetOSTypePairFromNumericKey|"
     r"QTDataSource(Get|Set)Property(Info)?|QTDebugShowMeTheBackTrace|QTGetMoviePlayabilityState|"
     r"QTGetMovieSecurityPolicy|QT(Install|Remove)FrequentTimer|QTMovieNeedsTimeToExtentTable|"
     r"QTNewRegion(For|From)Storage|QTReEncodeTextHandleToNativeUsingCF|"
     r"QTTrackStateMediaDisplayTimeToSampleTime|QTsyscall|SCAudioFillBuffer|SCAudioReset|"
     r"ScamFSRefFromOpenFile|SubLeafAtomNoSkip|kQTImageBufferUseHighQualityGammaCorrectionKey)$",
     "private audio context, security policy, movie status, export session, subtitle, "
     "closed caption, profile and other internal layers of QuickTime 7.2 and 7.3 (10.5)"),
    (("QuickTime",), "c",
     r"^QTAudioContext(?!Retain$|Release$|CreateForAudioDevice$|GetTypeID$)[A-Z]|"
     r"^QTAudio(DeviceContext|OutputProcContext)Create$|"
     r"^QTVisualContext(AddPropertyListener|AttributeChanged|CopyPixelBufferOptions|Create|"
     r"GetExpectedReadAhead|GetProperty|GetPropertyInfo|GetVisualGraph|NewImageAvailable|"
     r"RemovePropertyListener|Set(AttributeChangedCallback|GenerateImageCallback|"
     r"GetAttributeCallback|IsNewImageAvailableCallback|Property|VisualGraph))$|^QTVisualGraph[A-Z]|"
     r"^kQTVisualContext(AllowHardwareDecode|AvoidUnneededUploadKey|FixColorMatrixInCodecKey|"
     r"OpenGLDisplayMaskKey|RenderPath\w*|BackgroundColor\w*|DebuggingNameKey|"
     r"DecompressionSessionPixelBufferAttributesKey|InternalTargetDimensionsKey|"
     r"KeepPantherFromGoingToSleepKey|LastImageBufferMovieTimeKey|MaximumTextureSizeKey|"
     r"ReturnBackgroundForEmptyImagesKey)$|"
     r"^QTSampleTable(AddDataRef|AddEntr|CopyDataRef|CreateMutableCopyFromRange|"
     r"DecodeTimeToSampleNum|Entry|GetAny|GetEntr|GetMinAndMax|GetNumberOfEntries|"
     r"GetTotalDecodeDuration|ReplaceEntries|SampleNum|SetDataRef|SetEntr|SetNumberOfEntries|"
     r"SetSampleDescription)|^QTSampleNumToChunkNum$|^QTGetMediaChunk[A-Z]",
     "private parts of the audio context, visual context and sample table "
     "interfaces of QuickTime 7; Movies.h declares the public calls"),
    (("QuickTime",), "c",
     r"^(AudioEngine|Audio(Pull|Push)TimeStampGenerator|CGDataImport|CGFileCache|CGSubscription|"
     r"ChannelGuide|MIMEPrefsUpdater|PluginHelper|QDImageQueueVU|QTCacheH|QTChunkPool|"
     r"QTCodecClock|QTDRMPrivAPI|QTDataObject|QTDataSource|QTDebugKeys|QTExportSession|"
     r"QTGetWarhol|QTHashTable|QTImageQueue|QTMediaKey|QTSBandwidthCache|QTSMemAlloc|"
     r"QTTrackState|QTWorkContext|UpdateLogFile)[A-Z]",
     "internal audio engine, channel guide, browser plug-in helper, file cache, hash table, "
     "work context, image queue, DRM and debug layers of QuickTime"),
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
    (("libcrypto",), "c",
     r"^(EVP_(aes_(128|192|256)|bf|cast5|des|des_ede3?|rc2|rc5_32_12_16)_cfb|"
     r"des_(cbc_cksum|cbc_encrypt|check_key_parity|ecb_encrypt|fixup_key_parity|is_weak_key|"
     r"key_sched|pcbc_encrypt|quad_cksum|random_key|read_password|read_pw_string|"
     r"string_to_key))$",
     "old names that the OpenSSL headers give only as macros: the EVP_*_cfb ciphers are "
     "EVP_*_cfb64 or EVP_*_cfb128 (evp.h), and the des_* functions of the old DES "
     "interface are DES_* or _ossl_old_des_* (des_old.h, ui_compat.h)"),
    (("libcrypto",), "c", r"^ec_GFp_simple_",
     "internal functions of the elliptic curve module (ec_lcl.h); symhacks.h names them "
     "only to shorten them on VMS"),
    (("libcrypto",), "c", r"^(crypt|ftime)$",
     "C library functions that the library also exports; unistd.h and sys/timeb.h declare "
     "them"),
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
    (("CoreFoundation",), "c",
     r"^CF(Pasteboard|Weak(Map|Set)|UniChar|RunArray|Storage|ServiceController|"
     r"XNotification|StringHash|StringEncoding(BytesToUnicode|UnicodeToBytes|"
     r"IsValidCombining|PrecomposeLatin|DecomposeCharacter|IsDecomposable))|"
     r"^kCF(Pasteboard|ServiceController|FileURL|HTTPURL|DataURL|ManagedPreferences|"
     r"PreferencesDidChange|NotificationAny)|OpenUText$|"
     r"^(read|write)Data(Retain|Release|CopyDescription)$",
     "private pasteboard, weak collection, Unicode table, run array, storage, "
     "services, distributed notification and encoding converter layers of "
     "CoreFoundation"),
    (("CoreFoundation",), "c",
     r"^(CFBundle(CopyLocalizationForLocalizationInfo|GetLocalizationInfoForLocalization|"
     r"GetExecutableType)|CFCalendar(Copy|Set)GregorianStartDate|"
     r"CFCharacterSet(Compact|Fast|InitInlineBuffer|IsSurrogatePairMember|TypeID|"
     r"CreateWithBitmapReresentation)|CFCollection_non_gc_storage_error|"
     r"CFCopy(HomeDirectoryURLForUser|SearchPathForDirectoriesInDomains|SystemVersionString)|"
     r"CFDictionaryGetKeyIfPresent|CFError(Get|Set)CallBackForDomain|"
     r"CFGet(ExecutableLinkedLibraryVersion|ExecutingLibraryVersion|UserName)|CFHashBytes|"
     r"CFLocaleGetLanguageRegionEncodingForLocaleIdentifier|CFLog|CFLog2|CFLogTest|"
     r"CFMachPort(GetQueuedMessageCount|InvalidateAll)|CFMergeSortArray|CFQSortArray|"
     r"CFMessagePortCreatePerProcess(Local|Remote)|CFNotificationCenter(Is|Set)Suspended|"
     r"CFPreferences(FlushCaches|AppBooleanValue)|"
     r"CF(Read|Write)Stream(Create|GetInfoPointer|SignalEvent|CreateFilteredStream)|"
     r"CFReadStreamCreateWithData|CFRunLoopRunSpecific|CFRunLoopSourceIsSignalled|"
     r"CFStringFileSystemEncoding|CFStringGetRangeOfCharacterClusterAtIndex|CFTypeGetTypeID|"
     r"CFURLCreateStringWithFileSystemPath|CFURL(CopyComponents|CreateFromComponents)|"
     r"kCFCoreFoundationVersionString|kCFDateFormatterCalendarIdentifier|kCFEmptyString|"
     r"kCFErrorDebugDescriptionKey|kCFErrorDomainCoreFoundation|kCFNSDecimalSeparatorKey|"
     r"kCFStreamPropertyAutoErrorOnSystemChange|kCFStreamPropertySocketSSLContext|"
     r"kCFURLFileScheme|kCFURLLocalhost|kCFUseCollectableAllocator|"
     r"kCFUserNotification(AlertSource|CheckBoxLabels|Flags|IconPath|KeyboardTypes|"
     r"LocalizationPath|SessionID|SoundPath|TextFieldLabels|Timeout|Token)Key)$",
     "private functions and constants of CoreFoundation (CFPriv.h, CFBundlePriv.h, "
     "CFStreamAbstract.h, CFUtilities.h and other headers that are not in the SDK)"),
    (("CoreFoundation",), "c",
     r"^kCFStream(Property(SOCKS\w*|SocketSecurityLevel|ShouldCloseNativeSocket)|"
     r"SocketSOCKSVersion[45]|SocketSecurityLevel\w+|ErrorDomain(SOCKS|SSL))$",
     "names that CoreFoundation exports and that CFSocketStream.h of CFNetwork "
     "declares; programs include CoreServices for them"),
    (("CoreFoundation",), "c", r"^NS[A-Z]",
     "Foundation names that the CoreFoundation of 10.5 exports (exceptions, run loop "
     "modes, locale keys, stream keys); Foundation headers declare them"),
    (("CoreFoundation",), "class", r"^NS[A-Z]",
     "Foundation classes that the CoreFoundation of 10.5 implements; Foundation "
     "headers declare them"),
    (("CoreFoundation",), "class", r"^CFXPreferences",
     "private classes of the preferences system"),
    (("AddressBook",), "c",
     r"^(?!ABPickerIsVisible$)AB\w*Visible$|^AB(BuiltIn|BuildIn|Initial)Labels|"
     r"^kABConverter|^kABCoreData|Priv$|"
     r"^kAB(Groups|Members)(List|Selection)ChangedNotification$|^kABImageInfo|"
     r"DistributionListDictionaryKey$|^ABPerfLog|^ABPhoneFormat|^ABCopyDotMac|^kABOWA|"
     r"^kABSmartGroup|"
     r"^(ABEnglishLocalizedPropertyOrLabel|ABExpandedSelectionStringArrayType|"
     r"ABFetchImageDataForEmails|ABFinishedRebuildingDatabaseIndexNotification|ABFontProxy|"
     r"ABFrameworkBundle|ABGroupsUIDsPboardType|ABInvalidateFontAndColorCache|"
     r"ABIsParagraphSeparator|ABLocalizedString|ABMailRecentsCoreDataDatabaseFileName|"
     r"ABNetworkConfigurationDidChangeNotification|ABPathUtils_MakeCompletePath|"
     r"ABPeoplePickerDisplayedPropertyWillChangeNotification|"
     r"ABPeoplePickerValueSelectionDidImmediateChangeNotification|"
     r"ABRebuildingDatabaseIndexNotification|ABSelectionStringArrayType|ABTempVCardUIDKey|"
     r"ABTemplateLayoutHasChanged|kAB21vCardEncoding|kABDontAutoMerge|kABGroupClassKey|"
     r"kABImageProperty|kABIndexVersionKey|kABLargeImageProperty|kABLayoutChangedNotification|"
     r"kABMailLastDatesProperty|kABMembersDictionaryKey|kABNameDisplay|kABNameSorting|"
     r"kABParentGroupsProperty|kABPersonUIDProperty|kABPublishLabel|kABReadSharingACLProperty|"
     r"kABReadWriteSharingACLProperty|kABRemoteLocationProperty|kABRestoreFromBackup|"
     r"kABSearchElementProperty|kABSenderProcessID|kABSubgroupsDictionaryKey|kABSubscribeLabel|"
     r"kABUse21vCardFormat)$",
     "internal names of the Address Book application and framework: field visibility "
     "flags, label lists, converters, Core Data store, smart groups, sharing, .Mac and "
     "Exchange layers"),
    (("AddressBook",), "class",
     r"^(?!(ABAddressBook|ABRecord|ABPerson|ABGroup|ABMultiValue|ABMutableMultiValue|"
     r"ABSearchElement|ABPeoplePickerView)$)",
     "internal classes of the Address Book application and framework; the public "
     "classes are ABAddressBook, ABRecord, ABPerson, ABGroup, ABMultiValue, "
     "ABMutableMultiValue, ABSearchElement and ABPeoplePickerView"),
    (("DiscRecording",), "c",
     r"^(DRXMLNodeName|DiscRec|OI[A-Z]|SUIS|DRPrepare|DRSession(?!(Format|Number)Key$)|"
     r"DRTask|DRCallbackDevice|kDRPrepare|kDRTask|DRStatusPrepare|kDRStatusPrepare)|"
     r"^(DRCopyLocalizedStringForExceptionInfo|DRDeviceCopyCDText|DRDeviceCopyMediaID|"
     r"DRDeviceQueryProperty|DRGetBridgeObject|DRSetBridgeObject|DRInternalExceptionKey|"
     r"DRLibraryInit|DRVerboseLogging|kDRDeviceProfilePathKey|kDRErase(Created|Destroyed)Notification|"
     r"kDRFlagsKey)$",
     "internal names of DiscRecording: the device XML node names, the old DiscRec "
     "burn interface, the optical image (OI) and server (SUIS) layers, and the "
     "prepare, session and task objects that no public header declares"),
    (("DiscRecording",), "class", r"^DR(CallbackDevice|Prepare|Session|Task)$",
     "internal classes of DiscRecording"),
    (("WebKit",), "c",
     r"^WebCore|^WebReport|^WebScriptDebugServer|^WebScriptError|^WebDatabase|^WebIcon|"
     r"^url[A-Z]|"
     r"^(JNI_GetCreatedJavaVMs|NPScriptObjectClass|WebLocalizedString|WebLog|WebMainResourceKey|"
     r"WebPlugInModeKey|WebURLNamePboardType|WebURLPboardType|canonicalURL|"
     r"filenameByFixingIllegalCharacters|getFunctionPointer|hasCaseInsensitiveSubstring|"
     r"hasCaseInsensitiveSuffix|intIdentifierCallbacks|loadFramework|stringIdentifierCallbacks|"
     r"stringIsFileURL|suggestedFilenameWithMIMEType)$",
     "internal functions and private keys of WebKit: the WebCore text and Unicode glue, "
     "assertions and logs, the script debugger, the icon and database stores, the URL "
     "helpers and the NPAPI and Java glue"),
    (("WebKit",), "class",
     r"^Web(BaseNetscapePluginView|Cache|DashboardRegion|DatabaseManager|DebugDOMNode|"
     r"DefaultPolicyDelegate|DynamicScrollBarsView|FormDelegate|HTMLRepresentation|HTMLView|"
     r"IconDatabase|IconLoader|Inspector|JavaScriptTextInputPanel|KeyGenerator|KitStatistics|"
     r"PanelAuthenticationHandler|PluginDatabase|RenderNode|ScriptCallFrame|SecurityOrigin|"
     r"StringTruncator|TextView|URLsWithTitles)$",
     "private classes of WebKit (WebKitPrivate headers and internal views)"),
    (("OpenGL",), "c",
     r"^(CPP|str[A-Z]|mem_|OpsList_|gll_|glSRaster|glp_)|^glSamplePass(ARB)?$|"
     r"^CGL(AreContextsShared|BackDispatch|FrontDispatch|GetNextContext|GetSurface|SetSurface|"
     r"RestoreDispatch|RestoreDispatchFunction|SelectDispatch|SelectDispatchBounded|"
     r"SelectDispatchFunction|SetPBufferVolatileState)$",
     "internal names of OpenGL: the 3Dlabs GLSL preprocessor and compiler, the program "
     "assemblers, the software rasterizer, and the private CGL dispatch and surface "
     "functions (CGLPrivate.h)"),
    (("OpenGL",), "c",
     r"^("
     r"AddAtom|AddSymbol|Bail|ChkCorrectElseNesting|ComputeEllipsoid|CubeRoot|CurrentScope|"
     r"DecLineNumber|DeleteTokenStream|DumpTokenStream|FinalCPP|FinalizePreprocessor|"
     r"FindCoefficients|FindEigenvector|FreeAtomTable|FreeCPP|FreeCPPStruct|FreeMacro|"
     r"FreeScanner|GetAtomString|GetBehavior|GetChunkAllocationSize|GetLineNumber|"
     r"GetReversedAtom|GetStrfromTStr|GetStringNumber|GetStringOfAtom|GlobalScope|"
     r"HandlePragma|IncLineNumber|InitAtomTable|InitCPP|InitCPPStruct|InitPreprocessor|"
     r"InitScanner|LookUpAddString|LookUpLocalSymbol|LookUpSymbol|MacroExpand|"
     r"NewScopeInPool|NewSymbol|NewTokenStream|PerProcessGPA|PopScope|PrintAtomTable|"
     r"PushScope|ReadFromTokenStream|ReadToken|RecordToken|ResetPreprocessor|ResetTString|"
     r"RewindTokenStream|ScanFromString|ScopeList|SetLineNumber|SetStringNumber|StoreStr|"
     r"UngetToken|a|aplList|atable|b|binop|check_EOF|clip|compileErrorString|"
     r"compileUtilString|compressTexture|cpp|createAlphaBlock|createCompressedBlock|"
     r"createInterpAlphaBlock|deleteGenericTess|fastfloor|fpDclList|gPollAllocThreadData|"
     r"getRegister|glTypeNameStrings|gluDeleteNurbsTessellatorEXT|glu_LOD_eval_list|"
     r"linkErrorString|linkIntErrorString|linkUtilString|newGenericTess|operatorStrings|"
     r"pixelBoundaryBottomLeft|pixelBoundaryTopRight|ppstreamOpString|readCPPline|"
     r"remapPhysical|setAlphaInterp|setStackOffset|shaderString|shaderTypeNameStrings|"
     r"symbolUtilString|uShortRepIsGreater|unop|updateExtensionBehavior|vpDclList"
     r")$",
     "internal functions and tables of the GLSL compiler (symbol tables, scanner, atom "
     "table), the texture compressor and the GLU tessellator"),
    (("Automator",), "c", r".",
     "internal functions and constants of Automator: action categories, the media "
     "browser, split views, variables and pasteboard types; no public header "
     "declares them"),
    (("Automator",), "class",
     r"^(?!(AMAction|AMAppleScriptAction|AMBundleAction|AMShellScriptAction|AMWorkflow|"
     r"AMWorkflowController|AMWorkflowView)$)",
     "internal classes of Automator and of its media browser; the public classes are "
     "AMAction, AMBundleAction, AMAppleScriptAction, and from 10.5 AMShellScriptAction, "
     "AMWorkflow, AMWorkflowController and AMWorkflowView"),
    (("AppleScriptKit",), "c", r"^(?!ASKInitialize$)",
     "internal functions and constants of AppleScript Studio; the public C interface "
     "is ASKInitialize"),
    (("AppleScriptKit",), "class", r"^(?!ASKPluginObject$)",
     "internal classes of AppleScript Studio (event handlers, script parser, nib "
     "loader); the public class is ASKPluginObject"),
    (("PreferencePanes",), "c",
     r"^(?!NSPreferencePane(Cancel|Do)UnselectNotification$)",
     "internal functions and constants of System Preferences (nvram, hot keys, the "
     "old preference keys); the public names are the two unselect notifications"),
    (("PreferencePanes",), "class", r"^(?!NSPreferencePane$)",
     "internal classes of System Preferences; the public class is NSPreferencePane"),
    (("OSAKit",), "c", r"^(OSA_|scriptAssistant)|^(Active|Filter|Idle|Send)Proc$",
     "internal functions of OSAKit: text helpers, the script assistant and the OSA "
     "callback procedures"),
    (("OSAKit",), "class",
     r"^(?!(OSALanguage|OSAScript|OSAScriptController|OSAScriptView)$)",
     "internal classes of OSAKit (dictionary viewer, script assistant, script "
     "parser); the public classes are OSALanguage, OSAScript, OSAScriptController "
     "and OSAScriptView"),
    (("InstantMessage",), "c",
     r"^(FZ|kFZ|kFez)|^IM(Managed|ServiceAgent|AVChat|AuxVideo)|"
     r"^("
     r"IMAIMListPrefKey|IMAIMServiceName|IMBonjourListPrefKey|IMBonjourServiceName|"
     r"IMBuddyListSortChangedNotification|IMCustomStatusMessagesChangedNotification|"
     r"IMDisplayStatusTextNotification|IMJabberListPrefKey|IMJabberServiceName|"
     r"IMLocalObjectDidDisconnectNotification|IMMyInfoChangedNotification|"
     r"IMPersonAllowedCapabilitiesKey|IMPersonNicknameKey|IMPersonProfileKey|"
     r"IMRemoteObjectDidDisconnectNotification|IMServiceDefaultsChangedNotification|"
     r"IMServiceInitialSyncPerformedNotification|IMServiceStatusFromFZServiceStatus|"
     r"InstantMessageVersionNumber|InstantMessageVersionString|LoadRemoteObjectsPref|"
     r"SetupTypeTable|SizeOfObjCType|convertToPlainText|decodeEntities|kBufferIdKey|"
     r"kIMPersonSortOrder|kKeyPrefClientSignature|kPrefUseAlternateStatusIndicators|"
     r"kSharedPixelBufferBufferIDKey|kSharedPixelBufferPoolNameKey|kSharedPoolKey|"
     r"sSharedPoolLock"
     r")$",
     "internal names of iChat and of the InstantMessage agent: the FZ (Fez) daemon "
     "keys, service defaults, managed accounts, AV chat and shared pixel buffers"),
    (("InstantMessage",), "class", r"^(?!(IMService|IMAVManager)$)",
     "internal classes of iChat and of the InstantMessage agent; the public classes "
     "are IMService and, from 10.5, IMAVManager"),
    (("DVDPlayback",), "c",
     r"^DVD(Private|Copy|FastScan)|EQ|^DVD(Get|Set)(VideoColor|DeInterlace|Ac3|AppleVirtualizer|"
     r"DolbyHeadphone|DirtyScratched|Decoding|NativeVideo(Source)?CropRect|VideoOutputFeature|"
     r"Video(Device|Display)Capabilities|VideoNoiseLevel|VideoSharpness|VideoSurfaceID|VideoViewArea|"
     r"VideoStreaminfo|Parental|UOPState|ClosedCaption|DisplayStatus|Jacket|CurrentImage|"
     r"ImageInfo|GPRMValue|DVDDomainCode|ExtendedMediaType|MediaType$|DebugMsgCallBack|"
     r"StateCallBack)|^DVD(Disable|Remove)AllAudioFeatures$|^DVDGetAudioFeatures$|PopUpMenu",
     "private interface of DVD Player: equalizer, video color and filters, decoder "
     "modes, parental control, jacket pictures, pop-up menus and debug functions"),
    (("SystemConfiguration",), "c",
     r"^(SCD|SCP|SCN)[A-Z][a-z]|^kSCCache|^(Bond|VLAN|DeviceOnHold)[A-Z]|"
     r"^Is(Bond|VLAN|DeviceOnHold)Supported$|^NetworkInterfaceCopy|^SCUserPreferences|^kSCConsoleSession|^SCNetworkSignature|"
     r"^kSCNetworkSignature|^kSC(Prop|Pref)VirtualNetworkInterfaces|PPPOnDemand|"
     r"^SCDynamicStore(AddWatchedKey|CopyWatchedKeyList|RemoveWatchedKey|Lock|Unlock|"
     r"Notify(Callback|Cancel|FileDescriptor|MachPort|Signal|Wait)|"
     r"Snapshot|TouchValue|CopyConsoleInformation|SetConsoleInformation|SetConsoleUser|"
     r"KeyCreatePreferences|KeyCreateUserPreferences)$|"
     r"^SCNetworkConnection(CopyAllUserPreferences|CopyAvailableServices|CopyCurrentUserPreferences|"
     r"CreateUserPreferences|CreateWithService|GetService|Resume|StartWithUserPreferences|Suspend)$|"
     r"^SCNetworkInterface(CheckPassword|CopyPassword|RemovePassword|SetPassword|CreateWithBond|"
     r"CreateWithVLAN|SupportsBonding)$|^SCBondInterface(Get|Set)Mode$|"
     r"^SCNetworkReachability(CopyResolvedAddress|CreateWithOptions)$|"
     r"^SCNetworkSetEstablishDefault(Interface)?Configuration$|^SCPreferences(Get|Set)HostName$|"
     r"^(SCLog|SCPrint|SCTrace|SystemConfigurationVersionNumber|SystemConfigurationVersionString|"
     r"kSCEntNetEAPOL|kSCPropNetIgnoreLinkStatus|kSCPropSystemHostName|"
     r"kSCValNetIPv4ConfigMethodFailover)$",
     "private interfaces of configd: the old SCD/SCP/SCN interface of 10.1 and 10.2, "
     "the Bond and VLAN preferences, user preferences, the dynamic store notifier and "
     "console session functions, network signatures, passwords, on-demand PPP and "
     "the private schema keys (SCDynamicStorePrivate.h, SCPreferencesPrivate.h, "
     "SCNetworkConfigurationPrivate.h, SCSchemaDefinitionsPrivate.h)"),
    (("GLUT",), "c", r"^gleCreateGC$",
     "internal graphics context of GLE (tube_gc.h)"),
    (("AudioToolbox",), "c",
     r"^(DLS|NewDLS|QTMusicEventDispatcher_|SharedGraphMgr_|AudioQueueServer)|"
     r"^(Float32To(Native|Swap)Int(16|24|32)|(Native|Swap)Int(16|24|32)ToFloat32)$|"
     r"^(AUGraphDisonnectNodeInput|AUGraphGetConnectedSources|AUGraphGetOutputNodeInfo|"
     r"AUGraphNodeCountSourceNodes|AUGraph(Set|Remove)RenderNotification|AUMIDIControllerHandleMIDI|"
     r"AudioServicesCreateSystemSoundIDWithPath|AudioServices(Start|Stop)SystemSound|"
     r"CAClockGetTime|CAShowStreamDescription|GetNameFromSoundBankFile|kDefaultModulationEnvelope)$",
     "internal functions of AudioToolbox: the DLS sound bank and QuickTime music glue, "
     "the audio queue server, sample format converters and old AUGraph and system "
     "sound functions that no public header declares"),
    (("DiskArbitration",), "c",
     r"^DiskArb|^(DARegisterIdleCallback|kDAApprovalRunLoopMode)$",
     "the old DiskArb interface of Mac OS X 10.0 to 10.3, which had no public header, "
     "and private functions of the DiskArbitration framework of 10.4"),
    # The open-source libraries of Mac OS X 10.5 (headers/darwin-10.5.manifest).
    (("libsvn_client", "libsvn_delta", "libsvn_diff", "libsvn_fs", "libsvn_fs_fs", "libsvn_ra",
      "libsvn_ra_dav", "libsvn_ra_local", "libsvn_ra_svn", "libsvn_repos", "libsvn_subr",
      "libsvn_wc"), "c",
     r"^(?!svn_(cmdline__getopt_init|error__locate|sort__hash)$)svn_[a-z0-9_]*?[a-z0-9]__[a-z]",
     "internal functions of Subversion: a name with two underscores after the library "
     "name (svn_wc__..., svn_fs_fs__...) is private to the Subversion libraries, but not "
     "svn_cmdline__getopt_init, svn_error__locate and svn_sort__hash, which the public "
     "headers declare"),
    (("libsvn_subr",), "c", r"^uri_autoescape_chars$",
     "internal table of the URI functions of libsvn_subr (path.c)"),
    (("libapr",), "c",
     r"^apr__SHA(256|384|512)_|^apr_unix_|^apr_(filepath_list_(merge|split)_impl|inet_ntop|"
     r"inet_pton|proc_mutex_unix_setup_lock|sockaddr_vars_set)$",
     "internal functions of APR: the SHA-2 code of the random functions and the functions "
     "of the include/arch headers, which are not installed"),
    (("libaprutil",), "c", r"^apu__sdbm_|^apr_(dbd_sqlite3_driver|dbm_type_sdbm|posix_perms2mode)$",
     "internal functions and driver tables of APR-util (sdbm_private.h, apr_dbd_internal.h, "
     "apr_dbm_private.h)"),
    (("libexpat",), "c", r"^Xml[A-Z]",
     "internal functions of expat (xmltok.h, xmlrole.h); the public names start with XML_"),
    (("libwrap",), "c", r"^(fix_options|percent_m|skip_ipv6_addrs|tcpd_buf|main|sccsid)$",
     "internal functions and variables of tcp_wrappers that tcpd.h does not declare"),
    (("libffi",), "c",
     r"^ffi_(call_(AIX|DARWIN|SYSV)|closure_ASM|closure_helper_DARWIN|prep_args)$",
     "the assembly and helper functions of the PowerPC and Intel ports of libffi"),
    (("libdtrace",), "c", r"^ctf_",
     "the CTF type library that libdtrace contains (libctf); its headers are not installed"),
    (("libdtrace",), "c",
     r"^(Pstate|Pstatus|Pxlookup_by_addr|dtrace_(aggregate_hash|analyze|collect|farm|"
     r"ld_create_dof|setup|sprintf))$",
     "internal functions of libdtrace and of its libproc layer (libproc.h, dt_impl.h, dt_ld.h)"),
    (("libxar",), "c",
     r"^xar_(1VersionNumber|1VersionString|arcmod_(archive|extract|verify)|arcmods|attr_(free|new)|"
     r"attrcopy_(from_heap|from_heap_to_heap|to_heap)|(bzip|gzip)_(fromheap|toheap)_(done|in)|"
     r"(darwinattr|ext2attr|fbsdattr|linuxattr|stat)_(archive|extract)|"
     r"data_(archive|extract|read|verify|write)|datamods|file_(find|free|new|replicate|serialize|"
     r"unserialize)|(from|to)_base64|hash_(archived|archived_in|done|out_done|unarchived|"
     r"unarchived_out)|heap_to_archive|macho_(done|in)|prop_(find|free|new|replicate_r|serialize|"
     r"unserialize)|(read|write)_fd|script_(done|in)|set_perm|signature_(remove|serialize|"
     r"unserialize)|subdoc_(serialize|unserialize)|swap32|underbar_check)$",
     "internal functions of libxar (the headers of xar/lib, which are not installed) and the "
     "version variables that Xcode makes"),
    (("Kerberos",), "c",
     r"^(decomp_ticket|is_coll_proof_cksum|is_keyed_cksum|valid_cksumtype|valid_enctype|"
     r"krb5_auth_con_(getivector|getpermetypes|set_req_cksumtype|set_safe_cksumtype|"
     r"setivector|setpermetypes)|krb5_cc_register|krb5_(de|en)crypt_data|krb5_decode_kdc_rep|"
     r"krb5_free_(ap_rep|authenticator_contents|config_files|cred|cred_enc_part|"
     r"enc_kdc_rep_part|kdc_rep|ktypes|last_req|pwd_data|pwd_sequences|tickets|tkt_authent)|"
     r"krb5_gen_replay_name|krb5_generate_(seq_number|subkey)|"
     r"krb5_get_cred_(from_kdc|from_kdc_renew|from_kdc_validate|via_tkt)|"
     r"krb5_get_default_(config_files|in_tkt_ktypes)|krb5_get_notification_message|"
     r"krb5_get_realm_domain|krb5_get_tgs_ktypes|krb5_kdc_rep_decrypt_proc|krb5_make_fulladdr|"
     r"krb5_net_read|krb5_random_confounder|krb5_rd_req_decoded|krb5_send_tgs|"
     r"krb5_set_config_files|krb5_set_debugging_time|krb5_set_default_(in_tkt|tgs)_ktypes|"
     r"krb5_set_time_offsets|krb5_use_natural_time)$",
     "names that krb5.h and krb.h declare only when KRB5_PRIVATE or KRB_PRIVATE is set "
     "(the build of Kerberos sets them; programs do not)"),
    (("Kerberos",), "c",
     r"^(krb5int_|gssint_|spnego_gss_|generic_gss_|gss_krb5int_|apple_gss_|kg_|asn1|"
     r"encode_krb5_|decode_krb5_|ccapi_|cci_|kipc_|KLIPC|com_err_thread_|krb5_stdcc|"
     r"krb5_ser_|krb5_rc_|krb5_ktfile|krb5_os_(?!localaddr$)|mit_|pki[A-Z]|pkinit_|shs[A-Z]|"
     r"krb5_MD[45](Init|Update|Final)$|krb5_(dk|arcfour|old|raw)_|profile_(add_node|close_file|create|dereference|find|"
     r"flush_file|free_file|free_node|get_node|get_value$|is_node|lock_global|make_|node_|"
     r"open_file|parse_file|remove_node|rename_node|ser_|set_relation|unlock_global|"
     r"update_file|verify_node|write_tree))|^krb5_gss_(?!register_acceptor_identity$|oid_array$)",
     "internal layers of Kerberos for Macintosh: the krb5int, GSS-API mechanism (krb5_gss, "
     "kg, gssint, SPNEGO), ASN.1 encoder, CCAPI server and IPC, replay cache, keytab file, "
     "serializer, crypto, PKINIT and profile parser layers (k5-int.h and the other "
     "headers of the build)"),
    (("Kerberos",), "c",
     r"^krb5_\w+_ops$|^krb5_(max_dgram_size|max_skdc_timeout|skdc_timeout_1|skdc_timeout_shift|"
     r"overridekeyname|secure_config_files|default_pwd_prompt[12]|enctypes_(list|length)|"
     r"cksumtypes_(list|length)|derive_key|derive_random|nfold|hmac|encrypt_helper|"
     r"auth_to_rep|create_secure_file|sync_disk_file|unlock_file|do_preauth|do_preauth_tryagain|"
     r"obtain_padata|process_padata|preauth_\w+|init_preauth_context|free_preauth_context|"
     r"clear_preauth_context_use_counts|find_serializer|register_serializer|size_opaque|"
     r"externalize_(data|opaque)|internalize_opaque|free_(enc_)?sam_\w+|"
     r"free_predicted_sam_response_contents|free_krbhst|free_pa_enc_ts|free_priv|"
     r"free_priv_enc_part|free_safe|get_init_creds|libdefault_boolean|locate_kdc|sendto_kdc|"
     r"try_realm_txt_rr|validate_times|tgtname|cc_retrieve_cred_default|change_set_password|"
     r"chpw_result_code_string)$",
     "internal functions, operation tables and variables of the krb5 library (k5-int.h)"),
    (("Kerberos",), "c",
     r"^(KP[A-Z]\w*|FSp_\w+|kDefault\w+|kKL\w+|kNoDefaultRealm|kEmptyStringArray|"
     r"gAddressChangeTime|gAddresses|gCCVersion|gCntrlBlock|gUnusedContext|stdccCredsMatch|"
     r"copy_cc_cred_union_to_krb5_creds|copy_krb5_creds_to_cc_cred_union|cred_union_release|"
     r"os_get_default_config_files|des_(FP|IP|SP)_table|des_(3cbc_encrypt|3ecb_encrypt|crypt|"
     r"fcrypt|debug|generate_random_block|set_key|set_random_generator_seed|"
     r"set_sequence_number)|make_key_sched|dest_all_tkts|krb_(delete_cred|get_nth_cred|"
     r"get_num_cred)|des_read_pw_string|krb524_convert_creds_kdc|krb524_init_ets)$",
     "internals of Kerberos for Macintosh that the headers of the 10.4 SDK do not declare: "
     "the KerberosPreferences layer, the FSSpec calls, the KerberosLogin defaults, the "
     "CCAPI glue and the DES and Kerberos 4 internals, and three old names that the headers "
     "only use in macros (krb524_init_ets, krb524_convert_creds_kdc, read_pw_string)"),
    (("PCSC",), "c",
     r"^(SYS_|DYN_|DebugLog|TP[A-Z]|tp[_a-z]|msc[A-Z]|MSG[A-Z])|"
     r"^(LTPBundleFindValueWithKey|MSCReEstablishConnection|PCSCVersionNumber|"
     r"PCSCVersionString|SCardUnload|atrToString|debug_msg|debug_xxd|pcscToMSC|"
     r"stringToBytes)$",
     "internals of the PC/SC daemon and of the MUSCLE card layer: the system, dynamic "
     "library, debug log, token bundle and token parser layers (sys_generic.h, "
     "dyn_generic.h, debuglog.h, tokenfactory.h) and the version symbols of the build"),
    (("Security",), "c",
     r"^(AuthorizationBindPrivilegedPort|MDS_(InstallFile|RemoveSubservice)|"
     r"SSLGet(Certificate|EncryptionCertificate|PeerSecTrust|ResumableSessionInfo)|"
     r"SSLInternal(ClientRandom|MasterSecret|ServerRandom|_PRF)|"
     r"SecAccessCreateWithTrustedApplications|SecCertifcateBundleExport|"
     r"SecCertificate(BundleImport|CopyFieldValues|CopyFirstFieldValue|FindByEmail|"
     r"FindByIssuerAndSN|FindBySubjectKeyID|FindRequest|GetCommonName|GetEmailAddress|"
     r"InferLabel|ReleaseFieldValues|ReleaseFirstFieldValue|Request\w+)|"
     r"SecDigestGetData|SecGenericPasswordCreate|SecPasswordAction|SecInferLabelFromX509Name|"
     r"SecIdentity(AddPreferenceItem|Compare|CopyFromPreferenceItem|FindPreferenceItem|"
     r"SearchCreateWithPolicy|UpdatePreferenceItem)|"
     r"SecKey(Create|GetAlgorithmID|GetStrengthInBits|ImportPair)|"
     r"SecKeychain(AddDBToKeychainList|AddIToolsPassword|ChangePassword|CopyBlob|CopyLogin|"
     r"CopySignature|CreateNew|DBIsInKeychainList|ErrFromOSStatus|IsValid|"
     r"ListCopyKeychainAtIndex|ListGetCount|ListRemoveKeychain|Login|Logout|"
     r"MakeFromFullPath|OpenWithGuid|RecodeKeychain|RemoveDBFromKeychainList|"
     r"RemoveFromSearchList|ResetLogin|SearchCreateForCertificateByEmail|"
     r"SearchCreateForCertificateByIssuerAndSN|SearchCreateForCertificateBySubjectKeyID|"
     r"SearchCreateFromAttributesExtended)|"
     r"SecKeychainItem(Add|AddNoUI|CopyAttributesAndEncryptedData|CopyFromPersistentReference|"
     r"CopyFromRecordIdentifier|CopyRecordIdentifier|CreateFromEncryptedContent|CreateNew|"
     r"CreatePersistentReference|FindFirst|GetAttribute|GetData|ModifyEncryptedData|"
     r"SetAttribute|SetData|Update)|SecManifest\w+|SecPolicyCopy(All)?|"
     r"SecTrustedApplication(IsUpdateCandidate|MakeEquivalent|RemoveEquivalence|"
     r"UseAlternateSystem|ValidateWithPath)|"
     r"Session(GetDistinguishedUser|SetDistinguishedUser|SetUserPreferences)|"
     r"checkpw|checkpw_internal|cssmErrorString)$",
     "private interfaces of the Security framework of 10.4: the *Priv.h headers of "
     "libsecurity_keychain, libsecurity_ssl, libsecurity_authorization and "
     "libsecurity_mds, the certificate request, certificate bundle, password, "
     "manifest and checkpw interfaces"),
    (("Security",), "c",
     r"^(SecCode|SecStaticCode|SecRequirement|SecHost|kSecCode|kSecCFError|kSecGuestAttribute)"
     r"|^(SecGetRootCode|SecItem(Add|CopyDisplayNames|CopyMatching|Delete|Update))$",
     "the code signing (libsecurity_codesigning) and SecItem interfaces: Mac OS X 10.5 "
     "exports them, but their headers are public only from 10.6"),
    (("Security",), "c",
     r"^(CMS(De|En)coder(GetCmsMessage|SetDecoder|GetDecoder|SetEncoder|GetEncoder)|"
     r"SecTrustSettings(EvaluateCert|CopyQualifiedCerts|CopyUnrestrictedRoots|"
     r"SetTrustSettingsExternal)|SecKeychainItem(CopyAllExtendedAttributes|"
     r"CopyExtendedAttribute|SetExtendedAttribute)|"
     r"SecKeychain(SetBatchMode|SetServerMode|CreateWithBlob)|SecPasswordSetInitialAccess|"
     r"SecTrustSetUserTrustLegacy|SecTrustedApplication(CopyExternalRepresentation|"
     r"CreateWithExternalRepresentation|CopyRequirement|CreateFromRequirement|"
     r"CreateApplicationGroup)|SecIdentitySearchCreateWithAttributes|"
     r"SecCertificate(IsSelfSigned|CopySubjectComponent)|SSL(Get|Set)AllowAnonymousCiphers|"
     r"SSLGetCipherSizes|SSLInternalSetMasterSecretFunction|SSLInternalSetSessionTicket|"
     r"SSLSetSessionCacheTimeout)$",
     "private interfaces of the Security framework of 10.5 (CMSPrivate.h, "
     "SecTrustSettingsPriv.h, SecKeychainItemExtendedAttributes.h and the other "
     "*Priv.h headers)"),
    (("SecurityFoundation",), "c", r".",
     "internals of SecurityFoundation: the FileVault (SecFileVault), certificate "
     "authority and certificate assistant layers. The public interface is "
     "SFAuthorization.h, which has no C names"),
    (("SecurityFoundation",), "class", r"^(?!SFAuthorization$)",
     "classes of the certificate assistant and of the sync manager; the public "
     "class is SFAuthorization"),
    (("SecurityInterface",), "class",
     r"^(?!SF(AuthorizationView|AuthorizationPluginView|CertificatePanel|"
     r"CertificateTrustPanel|CertificateView|ChooseIdentityPanel|KeychainSavePanel|"
     r"KeychainSettingsPanel)$)",
     "classes that hold the parts of the public views and panels (the lock button, "
     "the password assistant, the certificate data and the token plug-in support); "
     "the public classes are the eight classes of the headers"),
    # The libraries and small frameworks of round 4.
    (("libSystem",), "c",
     r"^(xdr__lu_\w+|lu_\w+|LI_\w+|lookupd_(make_)?query|libinfoDSmig_\w+|DSlibinfoMIG\w+|"
     r"memberdDSmig_\w+|kvbuf_\w+|kvarray_free|gethostbynameerrno|gai_files|rpcdata|NETGROUP|"
     r"(gethostbyaddr|gethostbyname|getipnodebyaddr|getipnodebyname|getaddrinfo|getnameinfo)"
     r"_async_\w+|(get|put)_(long|short|rdata|uint16|uint32)|put_string|res_getshort|"
     r"inet_ntop[46]|getgrouplist_2|parseUser|putpwpasswd|bootp_getby(ether|ip)|"
     r"ni_(host_domain|parse_url|property_merge|proplist_merge))$",
     "internal functions of Libinfo: the lookupd and DirectoryService clients, the "
     "asynchronous lookups of the private netdb_async.h and the resolver helpers"),
    (("libSystem",), "c",
     r"^(xdr_(keydat|valdat|x_passwd|yppasswd)|ypresp_(allfn|data)|set_rpc_maxgrouplist|"
     r"svc_maxfd|clnttcp_create_timeout|bindresvport(_sa)?|get_myaddress|getrpcport|"
     r"pmap_wakeup|multi_call|(set|get|end)netgrent|rcmd_af|rcmdsh|iruserok_sa|h_errlist|"
     r"h_nerr|getdiskbyname|getfsbyname|offtime|timeoff|rinttoll|s_wrde_err|popen_oe|"
     r"ConvertHeaderBytes|mkcomplex|uuid_(pack|unpack))$",
     "BSD, RPC and NIS functions that the Darwin headers of the release (Libc and "
     "Libinfo) do not declare"),
    (("libSystem",), "c",
     r"^((?!mach_msg_trap$|task_self_trap$)\w+_trap|host_self|mach_init_\w+|mig_init|mig_fork_child|fork_mach_init|mach_host_self_|"
     r"task_self_|thread_recycle_port|reply_port_lock|mach_reply_port|bootstrap_ports|"
     r"clock_port|clock_sem|exc_server(_routine)?|internal_catch_exc_subsystem|"
     r"exception_raise(_state|_state_identity)?|mach_notify_\w+|mk_timer_\w+|"
     r"mach_error_full_diag|error_system_count|syscall_thread_switch|thread_stack_pcs|"
     r"processor_facilities_used|swap_(hppa|i860|m68k|m88110|m88k|sparc)_\w+|"
     r"msg_(send|receive|rpc)|kqueue_(from_)?portset_np|macx_\w+|ktrace|init_process|"
     r"cthread_\w+|ur_cthread_self|mutex_(try|wait)_lock|spin_(lock|unlock)|"
     r"MKGetTimeBaseInfo|OSSystemInfo|CHUDCall|diagCall|perfmon_control|ppcNull(inst)?|"
     r"bb_(disable_bluebox|enable_bluebox|settaskenv)|vmm_\w+|gL1CacheEnabled|pmsCPUCntrl|"
     r"csops|reboot2|setprivexec|semconfig|modwatch|waitevent|watchevent|kvm_uread|"
     r"moncount|sigcatch|f_prealloc|(l|f)?statv|dummy_dyld_symbol|start_wqthread|"
     r"thread_start|pthread_workqueue_\w+|pthread_key_init_np|"
     r"posix_spawn_(create|destroy|grow)portactions_np)$",
     "internal Mach, kernel and threading interfaces of libSystem: the system call "
     "traps, the MIG stubs of the exception and notification servers, the old "
     "cthreads and the thread work queues"),
    (("libSystem",), "c",
     r"^(malloc_(check_\w+|debug|debug_flags|error|freezedry|jumpstart|logger|num_zones|"
     r"singlethreaded|zones)|set_malloc_singlethreaded|create_scalable_zone|"
     r"scalable_zone_\w+|szone_\w+|stack_logging_\w+|vfree)$",
     "the debug globals of malloc and the internal scalable zone (malloc.c, "
     "scalable_malloc.c, stack_logging.h)"),
    (("libSystem",), "c",
     r"^NX(AddRegion|ChangeBuffer|Close|CloseMemory|CreateChildZone|DefaultRead|"
     r"DefaultWrite|Fill|Flush|GetMemoryBuffer|GetStreamOnSection\w*|Is[A-Z][A-Za-z]+|"
     r"MallocCheck|MapFile|MergeZone|OpenFile|OpenMemory|OpenPort|OpenSmallMemory|Printf|"
     r"ProtectZone|RegisterPrintfProc|RemoveRegion|SaveToFile|Scanf|Seek|StreamCreate|"
     r"StreamCreateFromZone|StreamDestroy|Tell|ToAscii|ToLower|ToUpper|Ungetc|VPrintf|"
     r"VScanf|ZonePtrInfo)$",
     "the NeXTSTEP streams and character class functions (streams.h, NXCType.h), "
     "which the SDK does not have"),
    (("libSystem",), "c",
     r"^((Sin|Cos|Cot|Tan|Tanh|Trig|asin|atan)(Coeff16Entry|CoeffEntry|Coeff|TblEntry|Tbl|"
     r"tblEntry)|atanCore(Inv)?)$",
     "internal coefficient tables of the math library"),
    (("libSystem",), "c",
     r"^(CC_(MD4|MD5|SHA1)_Transform|CC_CAST_\w+|CC_DES_\w+|CC_RC4(_set_key)?|aes_\w+|"
     r"cast_cc_\w+|ccBlockCipherCallouts|ccRC4Callouts|commonCryptoVersion(Number|String)|"
     r"osDes3?(Decrypt|Encrypt|Setkey)|gen_tabs|i224|t_(fl|fn|il|im|in|rc))$",
     "internal functions and tables of CommonCrypto (the block functions of the "
     "digests, the cipher cores and the AES tables)"),
    (("libSystem",), "c",
     r"^(ATP(getreq|getrsp|sndreq|sndrsp)|ATgetmsg|ATputmsg|ATsocket)$",
     "the AppleTalk transport calls of libSystem; programs use AppleTalk.framework"),
    (("libSystem",), "c",
     r"^(DNSService\w+_rpc|DNSServiceDiscovery(LookupServer|Reply_server(_routine)?)|"
     r"internal_DNSService\w+|VersionString_SCCS_libdnssd)$",
     "the MIG stubs of the DNSServiceDiscovery and dns_sd clients"),
    (("libSystem",), "c", r"^(UNC[A-Z]\w+|kUNC\w+Key)$",
     "the old user notification interface of the kernel (UNCUserNotification.h); "
     "programs use CFUserNotification"),
    (("libSystem",), "c",
     r"^(acl_(delete_fd_np|delete_file_np|delete_link_np|set_link_np|valid_link)|"
     r"asl_(msg_cmp|msg_from_string|msg_string|msg_to_string|parse_time|"
     r"syslog_faciliy_name_to_num|syslog_faciliy_num_to_name|add_output|remove_output|"
     r"format_message|list_from_string|list_to_string)|copyfile_(init|free)|"
     r"notify_(check_addr|get_access|get_event|get_owner|get_val|monitor_file|peek|"
     r"register_plain|release_name|set_access|set_owner|set_val)|"
     r"mbr_(check_membership_by_id|group_name_to_uuid|reset_cache|string_to_uuid|"
     r"user_name_to_uuid|uuid_to_string|uuid_to_sid_type))$",
     "private functions of the ACL, ASL, copyfile, notify and membership interfaces "
     "(asl_private.h, notify_private.h, membershipPriv.h) and ACL functions that "
     "sys/acl.h does not declare"),
    (("libSystem",), "c",
     r"^(launchd_\w+|launch_data_(array_pop_first|pack|unpack)|"
     r"bootstrap_(look_up2|look_up_per_user|register2|set_policy)|vproc_\w+|"
     r"create_and_switch_to_per_session_launchd|load_launchd_jobs_at_loginwindow_prompt|"
     r"mpm_(uncork_fork|wait)|re_init(_c)?|NSFindSectionAndOffsetInObjectFileImage|"
     r"getsectbynamefromheaderwithswap|dyld_register_image_state_change_handler|"
     r"libmacho_version)$",
     "private functions of launchd (launch_priv.h, bootstrap_priv.h, vproc_priv.h) "
     "and of dyld (dyld_priv.h)"),
    (("libobjc",), "c",
     r"^(NX(Compare|Count|Create|Free|Reset)MapTable\w*|NXMap(Get|Insert|Member|Remove)|"
     r"NX(Init|Next)MapState|NX(Object|PtrValue|StrValue)MapPrototype)$",
     "the map tables of objc4 (maptable.h), which the build installs in "
     "/usr/local/include, not in the SDK"),
    (("libobjc",), "c",
     r"^(do_not_remove_this_dummy_function|instrumentObjcMessageSends|"
     r"objc_assign_\w+_(generic|CF)|objc_collect_(init|generation)|objc_getOrigClass|"
     r"objc_isAuto|objc_copyStruct|objc_(get|set)Property|"
     r"object_(get|set)Property_by(copy|ref)|objc_msgSend\w*_fixup_rtp)$",
     "internal functions of the Objective-C runtime: the write barrier and "
     "collector variants of the garbage collector, the property accessors that "
     "the compiler calls and the messengers of the runtime pages"),
    (("libedit",), "c",
     r"^((c|ce|ch|cv|ed|em|vi|key|map|parse|prompt|re|search|sig|term|tty|hist|fn|"
     r"libedit)_\w+|read_(finish|init|prepare)|(c|ce|cv|key|parse|term|help|func)__\w+|"
     r"el_(editmode|match|read_getfn|read_setfn)|"
     r"vis|svis|strvis|strvisx|strsvis|strsvisx|unvis|strunvis|strunvisx)$",
     "internal functions of libedit (the editor commands, the terminal, key map and "
     "tty layers and its own copies of the vis functions); the 10.5 library exports "
     "all of its functions"),
    (("libedit",), "c",
     r"^(history_(expansion_char|inhibit_expansion_function|no_expand_chars|subst_char)|"
     r"rl_(catch_signals|done|event_hook|linefunc|startup1_hook))$",
     "variables of the readline emulation that readline.h of libedit does not declare"),
    (("libncurses",), "c", r"^SP$",
     "the current screen of ncurses, which only the private curses.priv.h declares"),
    (("libresolv",), "c",
     r"^(res_9_(dst_\w+|freeupdrec|get_nsaddr|key_file_fmt_str|mkupdrec|nmkupdate|"
     r"nsend_2|nupdate|ourserver_p)|res_(build|build_finish|build_sortlist|build_start|"
     r"client_open|client_close|next_word|nquery_2|nquerydomain_2|nsearch_2|state_new|"
     r"vinit_from_file|delete_interrupt_token|init_interrupt_token|interrupt_request|"
     r"interrupt_requests_disable|interrupt_requests_enable)|"
     r"dns_(all_server_addrs|async_\w+|build_reply|clients_for_name|search_list_count|"
     r"server_list_address|server_list_count|lookup_soa_min|res_once|res_send))$",
     "internal functions of libresolv: the DNSSEC key code (dst.h), dynamic update, "
     "the client and interrupt functions of res_private.h and the asynchronous and "
     "server list functions of dns_private.h"),
    (("libcupsimage",), "c", r"^(Image[A-Z]\w+|sgi(Close|GetRow|Open|OpenFile|PutRow))$",
     "the image library of the CUPS 1.1 filters and the SGI image functions; their "
     "header (filter/image.h) needs the config.h of the CUPS build and is not in the "
     "SDK. CUPS 1.2 renamed the public functions (cupsImage..., cups/image.h)"),
    (("libcups",), "c", r"^cups_strcpy$",
     "an internal string function of CUPS (string.h of the CUPS sources)"),
    (("IOKit",), "c",
     r"^((?!IOAccelFindAccelerator$)IOAccel\w+|IOHID(Event|EventQueue|EventSystem|EventSystemClient|Session|Service|"
     r"Notification)\w*|IOHIDElementGetDuplicateIndex|IOFBCreateModeInfoDictionary|"
     r"IODisplayForFramebuffer|IOFBGetInterruptSemaphore|IOFramebufferServerStart|"
     r"IOLoadPEFsFromURL|IODispatchCalloutFromCFMessage|IOMakeMatching|IOServiceGetState|"
     r"iokit_user_client_trap|io_connect_(async_method|method|map_memory_into_task|"
     r"unmap_memory_from_task)|ioCallout|gIOCFPlugInInterfaceID|IOCFURLWriteDataAndPropertiesToResource|"
     r"IOCatlogueGetGenCount|IOCloseConnection|IOOpenConnection|IORegisterClient|"
     r"IOSetNotificationPort|IOInitContainerClasses|IORegistryCreateEnumerator|"
     r"IORegistryEnumeratorNextConforming|IORegistryEnumeratorReset|"
     r"IOPM(ActivatePMPreference|ActivateSystemPowerSettings|CancelAllRepeatingPowerEvents|"
     r"ClaimADBDevice|CopyActivePMPreferences|CopyActivePowerProfiles|CopyCustomPMPreferences|"
     r"CopyPMPreferences|CopyPowerProfiles|CopyRepeatingPowerEvents|CopySystemPowerSettings|"
     r"CopyUPSShutdownLevels|CopyUnabridgedActivePMPreferences|FeatureIsAvailable|"
     r"FindADBController|PrefsNotificationCreateRunLoopSource|ReadADBDevice|ReleaseADBDevice|"
     r"ScheduleRepeatingPowerEvent|SetActivePowerProfiles|SetCustomPMPreferences|"
     r"SetPMPreferences|SetSystemPowerSetting|SetUPSShutdownLevels|SleepSystemWithOptions|"
     r"SystemPowerEventOccurred|WriteADBDevice)|"
     r"IOPS(CopyInternalBatteriesArray|CopyUPSArray|GetActiveBattery|GetActiveUPS|"
     r"GetProvidingPowerSourceType|PowerSourceSupported)|"
     r"copyKextUUID|copyMachoUUIDFromMemory|uuid_callback|createCFStringForPlist|printPList|"
     r"showPList|rem3_remangle_name|fill_backward_load_order|log_level)$",
     "private functions of IOKitUser: the accelerator surfaces (IOAccelSurfaceControl.h), "
     "the private HID event system, the graphics, power management and power source "
     "functions of IOGraphicsLibPrivate.h, IOPMLibPrivate.h, IOPMUPSPrivate.h and "
     "IOPowerSourcesPrivate.h, IOKitLibPrivate.h, the MIG stubs of iokitmig.defs of "
     "10.5, the old connection functions of 10.0 and the kext tool helpers"),
    (("IOKit",), "c", r"^IOCreateDisplayInfoDictionary$",
     "the old name of IODisplayCreateInfoDictionary; IOGraphicsLib.h gives it as a macro"),
    (("IOBluetooth",), "c",
     r"^(IOBluetooth(AllowRoleSwitchForDevice|AudioDeviceIsRunning|ClearCachedValues|"
     r"ClearIncomingChannelRules|CoalesceSniffIntervals|ConfigureHIDDevice|"
     r"ControllerCreateWithCallbackRefCon|ControllerDelete|ControllerGetUserRefCon|"
     r"ControllerSetUserRefCon|DisallowRoleSwitchForDevice|"
     r"GainAdministrationPrivileges|HCIControllerDisableL2CAPKernelDrivers|"
     r"HardcopyCableReplacementConnectionWithTransport|IgnoreHIDDevice|InitForAsync|"
     r"IsBluetoothSecured|IsConfiguredDevice|IsConfiguredHIDDevice|L2CAPChannelCreate|"
     r"ModifyPersistentSerialPort|ObjectServiceTerminated|OpenBluetoothHelpAtPath|"
     r"PANDevices|RegisterForNotifications|RegisterForPairingNotifications|"
     r"SecureBluetooth|SetPANConnectionState|SetPANSupportedConnections|"
     r"SetRunInactivityTimer|SetSupervisionTimeout|ShouldRunInactivityTimer|"
     r"TearDownPreferencesServer|UnCoalesceSniffIntervals|"
     r"UnregisterForPairingNotifications|UnregisterHIDDevice|"
     r"UpdateAllowedDeviceForL2CAPChannel|UpdateAllowedDeviceForRFCOMMChannel|"
     r"UpdateSystemActivity)|IOBluetoothAdd(AllowedDeviceForL2CAPChannel|"
     r"AllowedDeviceForRFCOMMChannel|AllowedDeviceToService|"
     r"AllowedIncomingL2CAPChannel|AllowedIncomingRFCOMMChannel|"
     r"DeniedDeviceForL2CAPChannel|DeniedDeviceForRFCOMMChannel|Headphones|Headset|"
     r"PANDevice|PersistentSerialPort|PersistentSerialPortWithService|"
     r"SecureIncomingRFCOMMChannel)|IOBluetoothDevice(ConnectionComplete|"
     r"CreateWithService|DestroyRFCOMMChannel|GetConfigurableTypes|GetConfiguredTypes|"
     r"Inquiry_SearchResultsCallback|OpenConnectionWithTimeout|"
     r"RemoteNameRequestComplete|RequestAuthentication|SearchCreate|SearchDestroy|"
     r"SearchGetSDPData|SearchStartInquiry|ServiceAdded)|"
     r"IOBluetoothGet(AddressFromService|AllOpenL2CAPChannelsForPSM|"
     r"AllOpenRFCOMMChannelsForID|AllowedIncomingL2CAPChannels|"
     r"AllowedIncomingRFCOMMChannels|BluetoothHCIVersionString|"
     r"BluetoothModemPortDictionary|BluetoothStackVersionString|CachedValues|"
     r"ConfiguredDeviceAddresses|ConfiguredDevices|LocalServices|"
     r"NumberOfPANVendedServices|ObjectIDFromIOService|PANConnectionState|"
     r"PANSecurityModel)|IOBluetoothLocalDevice(CancelInquiry|GetConfigState|"
     r"GetFeatureFlags|GetUSBProductID|GetUSBVendorID|HCIReset|"
     r"InitializeForNewHostController|ReadExtendedInquiryResponse|ReadStoredLinkKey|"
     r"RegisterDaemon|SetConfigState|SetDiscoverable|SetPowerState|StartInquiry|"
     r"SupportsPowerOff|TearDownHostController|WriteAuthenticationEnable|"
     r"WriteClassOfDevice|WriteConnectionAcceptTimeout|WriteEncryptionMode|"
     r"WriteExtendedInquiryResponse|WriteName|WritePageScanMode|"
     r"WritePageScanPeriodMode|WritePageTimeout|WriteScanEnable)|"
     r"IOBluetoothRemoteDevice(ChangeConnectionPacketType|CloseConnection|"
     r"CreateConnection|CreateConnectionWithOptions|GetLinkQuality|NameRequest|"
     r"NameRequestWithTimeout|PINCodeRequestReply|QualityOfServiceSetup|"
     r"ReadLinkPolicySettings|ReadRSSI|ReadRemoteSupportedFeatures|"
     r"ReadRemoteVersionInformation|RequestAuthentication|RoleDiscovery|"
     r"SetEncryptionMode|SwitchRole|WriteLinkPolicySettings)|"
     r"IOBluetoothRemove(AllowedDeviceForL2CAPChannel|AllowedDeviceForRFCOMMChannel|"
     r"AllowedDeviceFromService|AllowedIncomingL2CAPChannel|"
     r"AllowedIncomingRFCOMMChannel|CachedValue|ConfiguredDevice|"
     r"DeniedDeviceForL2CAPChannel|DeniedDeviceForRFCOMMChannel|Headphones|Headset|"
     r"IgnoredHIDDevice|LinkKeyForDevice|PANDevice|PersistentSerialPort|"
     r"RegistrationForNotifications)|IOBluetoothSCOAudioDevice(DisconnectedError|"
     r"DoneWithSCOLink|MuteChanged|NeedsSCOLink|SCOLinkDestroyed|SCOLinkEstablished|"
     r"SCOLinkInUseError|VolumeChanged)|OBEX(CreateVCalendar|"
     r"FolderListingCreateFromFile|FolderListingGetObjectArray|"
     r"FolderListingPrintDictionary|PatchXMLData|SetDebugLogVerbosity)|"
     r"OBEXFileTransferServices(Abort|ChangeCurrentFolderBackward|"
     r"ChangeCurrentFolderForward|ChangeCurrentFolderToRoot|ConnectToFTPService|"
     r"ConnectToObjectPushService|CopyRemoteFile|CreateFolder|CreateWithSession|"
     r"CurrentPath|Delete|Disconnect|GetDefaultVCard|GetUserRefCon|IsBusy|IsConnected|"
     r"RemoveItem|RetrieveFolderListing|SendData|SendFile|SetAbortCallback|"
     r"SetConnectCallback|SetCopyRemoteFileCompleteCallback|"
     r"SetCopyRemoteFileProgressCallback|SetCreateFolderCallback|SetDisconnectCallback|"
     r"SetFilePreparationCompleteCallback|SetPathChangeCallback|SetRemoveItemCallback|"
     r"SetRetrieveFolderListingCallback|SetSendFileCompleteCallback|"
     r"SetSendFileProgressCallback|SetUserRefCon)|"
     r"k(Basic_Imaging_Image_Pull_Profile_UUID|"
     r"Basic_Imaging_Image_Pull_Profile_UUID_Size|"
     r"Basic_Imaging_Image_Push_Profile_UUID|"
     r"Basic_Imaging_Image_Push_Profile_UUID_Size|File_Transfer_Profile_UUID|"
     r"File_Transfer_Profile_UUID_Size))$",
     "private functions of IOBluetooth that IOBluetoothUserLib.h and OBEXBluetooth.h "
     "do not declare: the local and remote device commands of the Bluetooth "
     "preferences and daemon, the channel rules, the serial port, headset and PAN "
     "configuration, the SCO audio device and the C interface of "
     "OBEXFileTransferServices"),
    (("IOBluetooth",), "class",
     r"^(IOBluetooth(AutomaticDeviceSetup|Controller|DeviceDiscovery|"
     r"DeviceInfoGatherer|DeviceManager|DevicePairing|DeviceSearch|HandsFreeController|"
     r"HandsFreeDevice|HandsFreeGateway|HardcopyCableReplacement|HeadsetDevice|"
     r"LocalSDPServiceRecord|Notification|NotificationData|RFCOMMAudioController|"
     r"RFCOMMConnection|SCOAudioDevice|SerialPort|SerialPortManager|TransferProgress)|"
     r"OBEX(FileAction|FileGet|FilePut|FileTransferServicesCShim))$",
     "private classes of IOBluetooth that are not in the IOBluetooth class "
     "references of 10.4 and 10.5 (controllers, device managers, serial port, "
     "hands-free and the OBEX file transfer helpers)"),
    (("IOBluetoothUI",), "c",
     r"^(IOBluetooth(AlertHCIControllerPublished|AlertHCIPowerStateOn|"
     r"DecodeManufacturerName|IsOptionKeyDown|IsServiceUsableByUser|"
     r"OpenBluetoothHelpAtPath)|IOBluetoothGet(DefaultNameOfL2CAPPSMString|"
     r"DefaultNameOfServiceString|GenericTypeStringForDevice|"
     r"GenericTypeStringForDeviceClasses|LocalizedUIStringForKey|"
     r"MajorClassOfDeviceString|MajorClassOfDeviceStringClass|MinorClassOfDeviceString|"
     r"MinorClassOfDeviceStringClass)|BluetoothPreferencesChanged|"
     r"DeviceControllerHCIControllerNotificationHandler|"
     r"DeviceControllerSearchResultsCallback|ObjectTableDataSource_ColumnSorter|"
     r"gAppleObjectPushServiceClassUUID|sOBEXObjectPushSupportFormatsListNameMapping)$",
     "private functions of IOBluetoothUI: string helpers, alerts and callbacks "
     "that IOBluetoothUIUserLib.h does not declare"),
    (("IOBluetoothUI",), "class",
     r"^(IOBluetooth(DeviceImageVault|DeviceInquiryTableView|HardwareValidation|"
     r"PasskeyWindowController|TransferProgressUI)|"
     r"IOBluetoothConcrete(DeviceController|DeviceSelectorController|ObjectPush|"
     r"PairingController|ServiceBrowserController)|"
     r"OBEX(ObjectReceiveConcreteWindowController|ObjectReceiveWindowController)|"
     r"ObjectTableDataSource|PlainFormatter|TerminateEnabledModalPanel)$",
     "private classes of IOBluetoothUI (the concrete controllers behind the public "
     "panel classes, and their views and helpers)"),
    (("XgridFoundation",), "c",
     r"^(Db(Blob|DateTime|Integer|RowId|RowIdType|String)|"
     r"XGConnectionMIMEUtilities_(GetCipherFromString|GetStringFromCipher|MD5HMAC_Init|"
     r"MD5HMAC_InputBytes|MD5HMAC_Output|MD5_CreateEncryptedBytes|MD5_Crypto_Init|"
     r"MD5_Crypto_Release|MD5_Init|MD5_InputBytes|MD5_Output)|XGLoggerLevel(Alert|"
     r"Critical|Debug|Emergency|Error|Info|Notice|Warning)|"
     r"XgridFoundationVersion(Number|String)|XGConnectionMIMEUtilitiesGetRandomBytes|"
     r"XGConnectionObserverKey|XGConnectionSelectorKey|"
     r"agentItemAvailableReverseCPUPowerSort|createOrVerifyDirectoryPath|dbWeakRef|"
     r"do_agent_exit|do_controller_exit|do_exit|dynamicStoreDidChange|gControllerItem|"
     r"obfuscate|parsePredicate|recv_fd|stringIsFalse|stringToBool|"
     r"taskItemIdentifierSort|xgaPowerManagerCallback|xgsPowerManagerCallback)$",
     "internal functions and variables of XgridFoundation: the MIME and MD5 helpers "
     "of the connection, the logger, the agent and controller code of the 10.5 "
     "framework and the version symbols"),
    (("XgridFoundation",), "class",
     r"^(XG(Agent|CachedFile|Log|Logger|PrivateConnection|TarWrapper))$",
     "classes that are not in the class list of the Xgrid Foundation reference"),
    (("libpam",), "c", r"^pam_misc_copy_env$",
     "pam_misc.h says that it no longer declares this function; programs use "
     "pam_getenvlist"),
    (("libsasl2",), "c", r"^sasl_config_(getstring|init)$",
     "internal configuration functions of Cyrus SASL (config.c)"),
    (("libpcap",), "c",
     r"^(pcap_(alloc|realloc|free|close_common|lex_destroy|lineno|version|"
     r"(get|set)_(debug|in|out|lineno)|get_(leng|text)|(pop|push)_buffer_state))$",
     "internal functions of libpcap: the filter lexer that flex makes, the memory "
     "and close helpers and the version string of pcap-int.h"),
    (("libipsec",), "c", r"^ipsec_dump_policy_withports$",
     "an internal function of libipsec that the racoon tools use; ipsec.h does not "
     "declare it"),
    (("libbz2",), "c",
     r"^BZ2_(blockSort|bsInitWrite|bz__AssertH__fail|compressBlock|crc32Table|decompress|"
     r"hbAssignCodes|hbCreateDecodeTables|hbMakeCodeLengths|indexIntoF|rNums)$",
     "internal functions and tables of bzip2 (bzlib_private.h)"),
    (("libiconv", "libcharset"), "c",
     r"^(iconv|iconv_open|iconv_close|iconvctl|iconvlist|iconv_canonicalize)$",
     "the plain names of the libiconv functions; iconv.h and localcharset.h rename "
     "them to libiconv... and libcharset... names, which they declare"),
    (("libiconv", "libcharset"), "c",
     r"^(aliases2?_lookup|utf8_(decodestr|encodestr)|utf_extrabytes|"
     r"lib(iconv|charset)_relocate)$",
     "internal functions of libiconv: the alias tables, the UTF-8 helpers of Apple "
     "and the relocation helper"),
    (("Cocoa", "AppKitScripting", "Scripting", "InputMethodKit"), "c",
     r"^(Cocoa|NSAppKitScripting|NSScripting|IMKInputMethodKit)Version(Number|String)$",
     "the version symbols that the build of the framework makes; no header declares "
     "them"),
    (("vecLib",), "c", r"^InitMachOLib$",
     "the initialization routine of the vecLib library"),
    (("libAPSimple", "libgermantok", "liblangid"), "c",
     r"^(APShimEnableWPAEnterprise|germantok_tokenize|langid_\w+|textcat_(Classify|Init))$",
     "private libraries of Mac OS X 10.5 (the AirPort shim and the language "
     "identification and German tokenizer of Spotlight); the SDK has no headers "
     "for them"),
    (("libutil",), "c",
     r"^(freemntopts|getmnt_silent|getmntoptnum|getmntopts|getmntoptstr|humanize_number|"
     r"pidfile_(close|open|remove|write)|properties_(free|read)|property_find|"
     r"realhostname(_sa)?|trimdomain|uu_lock(_txfr|err)?|uu_unlock)$",
     "libutil of Mac OS X 10.5, whose headers (libutil.h, mntopts.h) the build "
     "installs in /usr/local/include, not in the SDK"),
    (("OpenAL",), "c",
     r"^(alBufferDataStatic|alMacOSX(Get)?RenderChannelCount|alSet(Double|Integer)|"
     r"alcASA(Get|Set)(Listener|Source)|alcMacOSX(Get)?(MixerMaxiumumBusses|"
     r"MixerOutputRate|RenderingQuality))$",
     "the Mac OS X extensions of OpenAL, which programs get with alGetProcAddress "
     "or alcGetProcAddress (MacOSX_OALExtensions.h gives only their pointer types), "
     "and internal setters"),
    (("DiscRecordingUI",), "class",
     r"^(DRDeviceArrayController|DRDeviceChooser|DRDeviceChooserCell|DRDeviceFilter|"
     r"DRDeviceObjectController|DRMediaEraseController|DROpticalDiscEraseView)$",
     "private classes of DiscRecordingUI behind the public panels"),
    (("DiscRecordingUI",), "c", r"^DRMediaEraseControllerDidFailToEjectNotification$",
     "a notification of the private DRMediaEraseController class"),
    (("CoreMIDI",), "c",
     r"^(MIDIConfig(CheckVirginState|Delete|Duplicate|Exists|GetCurrent|GetList|Install|"
     r"New|Rename)|MIDIDeviceDB(GetManufModelProperties|GetManufacturers|GetModels))$",
     "private functions of the MIDI configuration and device database of the Audio "
     "MIDI Setup application"),
    (("AGL",), "c", r"^agl(ChoosePixelFormat|Configure|CreateContext|CreatePixelFormat|"
     r"QueryRendererInfo)CFM$",
     "the variants of the AGL functions for CFM programs, which the CFM glue calls"),
    (("libcurl",), "c", r"^tftp_set_timeouts$",
     "an internal function of the TFTP code of curl 7.16 (tftp.c); no header "
     "declares it"),
    (("libsqlite3",), "c", r"^sqlite3_(io_trace|mallocHasFailed)$",
     "internal names of SQLite 3.4 (sqliteInt.h): the I/O trace hook and the "
     "malloc failure test"),
    (("libiodbcinst",), "c", r"^iodbcinst_version$",
     "the version string of the iODBC installer library; no header declares it"),
    (("AppleTalk",), "c",
     r"^(ASYNCread_complete|asp_init|aurpd|at_(open_dev|savecfgdefaults|send_nowait_request|"
     r"send_request|send_to_dev)|check(ATStack|Seeds)|ddp_config|deleteSess|"
     r"get(ConfigInfo|IFInfo|ZoneInfo)|homePort|ifcompare|in_list|initSess|"
     r"nbp_(iswild|reg_lookup)|pap_(can_request|open2|send_request|start_tickle|"
     r"status_(get|str|update)|timeout)|pap(fd|m|s)|pram_file|seed_(ind|names)|"
     r"show(Cfg|Routes|Zones)|zip_getzonesfrombridge)$",
     "internal functions and variables of the AppleTalk library that the appletalk, "
     "atlookup and atprint tools use: the stack configuration, the routing seeds, "
     "the device calls and the PAP state"),
    (("InputMethodKit",), "c",
     r"^(asl_(init|stop)|kCandidateWindowFudgeFactor|kEventPending|"
     r"InputMethodServer(ControllerClass|DelegateClass|ModeDictionary))$",
     "internal names of Input Method Kit: its log helpers, the layout and event "
     "values of the candidate window and the names of the Info.plist keys, which "
     "an input method uses as strings"),
    (("InputMethodKit",), "class",
     r"^(BorderlessWindow|IMCandidate\w*|IMKMultiCandidates|IMKNodeInformation|"
     r"IMKPreferences|IMScrollingCandidateView|IMSelectionView|"
     r"IMSteppingCandidateView|IPMD\w+)$",
     "internal classes of Input Method Kit: the views and windows of the candidate "
     "panel and the connection to the input method server"),
    (("Collaboration",), "c",
     r"^(Sidebar(AddressBook|NetworkGroups|NetworkUsers|UsersGroups)|"
     r"Sort(ABGroupsByName|ABPeopleByFirstName|IdentitiesByFirstName)|"
     r"dynamicStoreCallback)$",
     "internal functions and variables of the identity picker: its sidebar and "
     "sort helpers"),
    (("Collaboration",), "class",
     r"^(CBIdentityQuery|IdentityDataSource|IdentityPickerInfo|ListObject|"
     r"SidebarDataSource)$",
     "internal classes of the Collaboration framework that the identity picker "
     "uses; no header declares them"),
    (("CoreAudioKit",), "class", r"^AUGenericViewFactory$",
     "the internal factory class of the generic view of Core Audio Kit"),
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

def apple_declared(release):
    """Return the set of exported names that Apple's SDK of RELEASE declares, or None.

    The file exports/RELEASE/declared is a measurement of Apple's SDK
    (--sdk and --declared, refer to docs/parity.md). It has one name on
    each line, with "@" before an Objective-C class.
    """
    path = os.path.join(HERE, "exports", release, "declared")
    if not os.path.exists(path):
        return None
    with open(path) as f:
        return {line.strip() for line in f if line.strip()}


def measured_private(cnames, classes, idents, iclasses, ref):
    """Return the names that no header declares and that REF does not have.

    These names are private: Apple's SDK does not declare them. The
    result is a dict: C name or "@class" -> reason.
    """
    reason = "Apple's SDK does not declare it (exports/RELEASE/declared)."
    out = {n: reason for n in cnames - idents if n not in ref}
    out.update({"@" + c: reason for c in classes - iclasses if "@" + c not in ref})
    return out


def lib_includes(name):
    """Return the headers of the /usr/lib library NAME that exist in include/.

    An entry "DIR/*" stands for every header in include/DIR. libxml2's
    headers are in include/libxml2/libxml and are included as <libxml/...>.
    An entry "NAME.framework/HEADER" is a header of a framework in
    frameworks/, included as <NAME/HEADER>.
    """
    inc = INCLUDE
    out = []
    for h in USR_LIB_HEADERS.get(name, []):
        m = re.match(r"([^/]+)\.framework/(.+)$", h)
        if m:
            fw = os.path.join(HERE, "frameworks", m.group(1) + ".framework")
            if (os.path.exists(os.path.join(fw, "Headers", m.group(2))) or
                    glob.glob(os.path.join(fw, "Versions", "*", "Headers", m.group(2)))):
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


# The /usr/include folder of the release that the script measures.
# make_tree sets it.
INCLUDE = os.path.join(HERE, "include")


def release_include(root, release):
    """Make the /usr/include folder of RELEASE in ROOT and return its path.

    Mac OS X 10.4 and 10.5 use include/. For 10.0 to 10.3, the script
    copies include/ and then the headers of include-10.2/ (OpenSSL
    0.9.6, 10.0 to 10.2) or include-10.3/ (OpenSSL 0.9.7b, 10.3) over
    it, and for 10.0 and 10.1 also the headers of include-10.1/
    (curses.h). For 10.6 to 10.8, the script
    copies include/ and then the headers of include-10.6/,
    include-10.7/, include-libs-10.6/, include-libs-10.7/ and
    include-10.8/ over it, and removes the headers of
    headers/darwin-10.6.removed (10.6 and later),
    headers/darwin-10.7.removed (10.7 and later) and
    headers/darwin-10.8.removed (10.8 and later). For 10.9 and later,
    it also copies include-10.9/ and removes the headers of
    headers/darwin-10.9.removed, and for 10.10 and later include-10.10/
    and headers/darwin-10.10.removed, and the same for 10.11 to 10.15, as
    build-sysroot.sh does.
    """
    if release in ("10.0", "10.1", "10.2", "10.3"):
        # The headers of include-10.2/ (10.0 to 10.2), include-10.3/
        # (10.3) and include-10.1/ (10.0 and 10.1) replace those of
        # include/.
        inc = os.path.join(root, "include-" + release)
        shutil.copytree(os.path.join(HERE, "include"), inc, symlinks=True)
        if release == "10.3":
            over = ["include-10.3"]
        else:
            over = ["include-10.2"] + ([] if release == "10.2" else ["include-10.1"])
        for d in over:
            shutil.copytree(os.path.join(HERE, d), inc, symlinks=True, dirs_exist_ok=True)
        return inc
    if version_key(release) < version_key("10.6"):
        return os.path.join(HERE, "include")
    inc = os.path.join(root, "include-" + release)
    shutil.copytree(os.path.join(HERE, "include"), inc, symlinks=True)
    later = [r for r in ("10.7", "10.8", "10.9", "10.10", "10.11", "10.12", "10.13", "10.14", "10.15") if version_key(r) <= version_key(release)]
    over = ["include-10.6"] + ["include-" + r for r in later if r == "10.7"]
    over += ["include-libs-10.6"] + (["include-libs-10.7"] if "10.7" in later else [])
    over += ["include-" + r for r in later if r in ("10.8", "10.9", "10.10", "10.11", "10.12", "10.13", "10.14", "10.15")]
    if version_key(release) >= version_key("10.10"):
        over.append("include-11")
    for d in over:
        shutil.copytree(os.path.join(HERE, d), inc, symlinks=True, dirs_exist_ok=True)
    for rel in ["10.6"] + later:
        with open(os.path.join(HERE, "headers", "darwin-%s.removed" % rel)) as f:
            for line in f:
                h = line.strip()
                if not h or h.startswith("#"):
                    continue
                path = os.path.join(inc, h)
                if os.path.isdir(path) and not os.path.islink(path):
                    shutil.rmtree(path)
                elif os.path.lexists(path):
                    os.remove(path)
    return inc


def use_sdk(sdk):
    """Measure the headers of the SDK at SDK. Return its Frameworks folder."""
    global INCLUDE
    INCLUDE = os.path.join(sdk, "usr", "include")
    return os.path.join(sdk, "System", "Library", "Frameworks")


def version_key(version):
    """Return a sort key for a framework version such as "2.7" or "A"."""
    return [int(x) if x.isdigit() else -1 for x in re.split(r"[.]", version)]


def release_headers(vdir, release):
    """Return the headers folder of the framework version VDIR for RELEASE.

    A Headers.R folder has the headers of the releases up to R (as
    build-sysroot.sh selects them). The release takes the first Headers.R
    that is not older than it, and else Headers.
    """
    olds = sorted((version_key(d[len("Headers."):]), d) for d in os.listdir(vdir)
                  if d.startswith("Headers."))
    for key, d in olds:
        if version_key(release) <= key:
            return os.path.join(vdir, d)
    return os.path.join(vdir, "Headers")


def make_tree(root, release="10.4", versions=None):
    """Lay out the headers of the repository as a sysroot of RELEASE in ROOT.

    A framework of the repository with headers for each version
    (NAME.framework/Versions/V/Headers, for example Python) gets the
    headers of the latest version that VERSIONS (framework name -> set
    of versions in the export file of the release) has, as the
    Versions/Current link of the system selects.
    """
    global INCLUDE
    INCLUDE = release_include(root, release)
    os.makedirs(os.path.join(root, "usr"))
    os.symlink(INCLUDE, os.path.join(root, "usr", "include"))
    fwroot = os.path.join(root, "System", "Library", "Frameworks")
    os.makedirs(fwroot)
    src = os.path.join(HERE, "frameworks")
    for fw in sorted(os.listdir(src)):
        vdir = os.path.join(src, fw, "Versions")
        if not glob.glob(os.path.join(vdir, "*", "Headers")):
            os.symlink(os.path.join(src, fw), os.path.join(fwroot, fw))
            continue
        have = [v for v in (versions or {}).get(fw[:-len(".framework")], ())
                if os.path.isdir(os.path.join(vdir, v, "Headers"))]
        if have:
            vpath = os.path.join(vdir, max(have, key=version_key))
            os.makedirs(os.path.join(fwroot, fw))
            os.symlink(release_headers(vpath, release), os.path.join(fwroot, fw, "Headers"))
            # The frameworks in the umbrella framework (CFOpenDirectory in
            # OpenDirectory) have the same layout.
            for sub in sorted(glob.glob(os.path.join(vpath, "Frameworks", "*.framework",
                                                     "Versions", "A"))):
                sdir = os.path.join(fwroot, fw, "Frameworks", sub.split(os.sep)[-3])
                os.makedirs(sdir)
                os.symlink(release_headers(sub, release), os.path.join(sdir, "Headers"))
    if version_key(release) >= version_key("10.9"):
        # The frameworks that are new in 10.9 and later
        # (docs/frameworks-11.md).
        src11 = os.path.join(HERE, "frameworks-11")
        for fw in sorted(os.listdir(src11)):
            dest = os.path.join(fwroot, fw)
            # From 10.12, the SDK declares only QTMovieModernizer of QTKit.
            if fw == "QTKit.framework" and version_key(release) >= version_key("10.12") \
                    and os.path.lexists(dest):
                if os.path.isdir(dest) and not os.path.islink(dest):
                    shutil.rmtree(dest)
                else:
                    os.remove(dest)
            if not os.path.lexists(dest):
                os.symlink(os.path.join(src11, fw), dest)
        # From 10.9, some frameworks of an umbrella framework are also at
        # the top level (CoreGraphics, CoreText and ImageIO).
        for name in sorted(versions or {}):
            fw = name + ".framework"
            if os.path.lexists(os.path.join(fwroot, fw)):
                continue
            for sub in sorted(glob.glob(os.path.join(src, "*.framework", "Frameworks", fw))):
                os.symlink(sub, os.path.join(fwroot, fw))
                break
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
    # The sysroots of 10.0 to 10.3 set the default of
    # MAC_OS_X_VERSION_MAX_ALLOWED to their release (build-sysroot.sh).
    # The tree of make_tree uses include/, which has the default of 10.4.
    if release in ("10.0", "10.1", "10.2", "10.3"):
        flags = ["-DMAC_OS_X_VERSION_MAX_ALLOWED=%d" % (1000 + 10 * int(release[3:]))] + list(flags)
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
                # An SDK can have links to headers that it does not have.
                out |= raw_idents_file(os.path.join(dp, f))
    return out


def raw_idents_file(path):
    """Return the identifiers in the text of the header at PATH, or an empty set."""
    try:
        with open(path, errors="replace") as fh:
            return set(re.findall(r"[A-Za-z_][A-Za-z0-9_]*", fh.read()))
    except OSError:
        return set()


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
                    help="print the public exported names that no header declares "
                         "(ALL: of every framework and library, with its name)")
    ap.add_argument("--private", metavar="FRAMEWORK", nargs="?", const="",
                    help="print the private names that the public parity excludes "
                         "(all frameworks when FRAMEWORK is not given)")
    ap.add_argument("--sdk", metavar="SYSROOT",
                    help="measure the headers of the SDK at SYSROOT, not the headers of this repository")
    ap.add_argument("--declared", metavar="OUT.json",
                    help="write the exported names that the headers declare, for each framework and library")
    args = ap.parse_args()
    only = args.missing or args.private or None
    names_out = {}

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
            # From 10.7, libSystem re-exports the libraries of
            # /usr/lib/system. Programs link libSystem and the C headers
            # declare their interface, thus they count as libSystem.
            if name.startswith("/usr/lib/system/"):
                base = "libSystem"
            key = ("lib", base)
        else:
            continue
        groups.setdefault(key, set()).update(lib.symbols)

    table = compile_private()
    # With a measurement of Apple's SDK, the private names are the names
    # that it does not declare, and the patterns are not used.
    ref = None if args.sdk or args.declared else apple_declared(args.release)
    tmp = tempfile.mkdtemp(prefix="parity-")
    rows = []
    try:
        if args.sdk:
            fwroot = use_sdk(args.sdk)
            root = args.sdk
        else:
            versions = {}
            for lib in libs:
                m = re.match(r"/System/Library/Frameworks/([^/]+)\.framework/Versions/([^/]+)/", lib)
                if m:
                    versions.setdefault(m.group(1), set()).add(m.group(2))
            fwroot = make_tree(tmp, args.release, versions)
            root = tmp
        measured = []
        for (kind, name) in sorted(groups, key=lambda k: (k[0] != "framework", k[1].lower())):
            # With a measurement of Apple's SDK, every group is measured,
            # because a name counts as declared when any header declares it.
            if only and only != "ALL" and name != only and ref is None:
                continue
            cnames, classes = classify(groups[(kind, name)])
            if kind == "framework":
                includes = headers_of(os.path.join(fwroot, name + ".framework"), name)
                flags = FLAGS.get(name, []) + ARCH_FLAGS.get((name, args.arch), [])
            else:
                includes = lib_includes(name)
                flags = LIB_FLAGS.get(name, [])
            flags = [f.replace("FW", fwroot) for f in flags]
            idents, iclasses, ok = declared(args.clang, root, includes, args.release, args.arch, flags)
            for extra in SEPARATE.get(name, []):
                # Headers that cannot go in one file with the others (gl3.h).
                more = [h for h in includes[:1] + ["%s/%s" % (name, x) for x in extra]
                        if os.path.exists(os.path.join(fwroot, name + ".framework", "Headers",
                                                       h.split("/", 1)[1]))]
                if len(more) > 1:
                    m_idents, m_classes, m_ok = declared(args.clang, root, more, args.release,
                                                         args.arch, flags)
                    idents |= m_idents
                    iclasses |= m_classes
                    ok = ok and m_ok
            # The names that the preprocessed headers declare, for the
            # other groups (not the text of every header of libSystem).
            preprocessed = set(idents)
            if kind == "lib" and name == "libSystem":
                # The C library has no umbrella header: read every header.
                idents |= raw_idents(INCLUDE)
                ok = True
            measured.append((kind, name, cnames, classes, includes, flags, idents, iclasses, ok,
                             preprocessed))
        # Apple's measurement (exports/RELEASE/declared) is one list for the
        # whole SDK: a name counts when any header of the SDK has it. Thus a
        # name that a library exports also counts as declared when the
        # header of another framework or library declares it (for example
        # the NSStream keys that CoreFoundation exports and Foundation
        # declares).
        everywhere, everywhere_classes = set(), set()
        if ref is not None:
            for m in measured:
                everywhere |= m[9]
                everywhere_classes |= m[7]
        for (kind, name, cnames, classes, includes, flags, idents, iclasses, ok, _) in measured:
            if only and only != "ALL" and name != only:
                continue
            if ref is not None:
                idents = idents | (everywhere & cnames & ref)
                iclasses = iclasses | {c for c in everywhere_classes & classes if "@" + c in ref}
            if args.declared:
                # The names in the text of the headers, also those that
                # the umbrella header does not include.
                if kind == "framework":
                    text = raw_idents(os.path.join(fwroot, name + ".framework"))
                else:
                    text = set()
                    for h in includes:
                        text |= raw_idents_file(os.path.join(INCLUDE, h))
                text |= idents
                label = name + (".framework" if kind == "framework" else "")
                names_out[label] = {
                    "declared": sorted((cnames & idents) | {"@" + c for c in classes & iclasses}),
                    "text": sorted((cnames & text) | {"@" + c for c in classes & text}),
                }
            if ref is not None:
                priv, kept = measured_private(cnames, classes, idents, iclasses, ref), {}
            else:
                priv, kept = private_names(name, cnames, classes, idents, iclasses, table)
            have = len(cnames & idents) + len(classes & iclasses)
            total = len(cnames) + len(classes)
            rows.append((kind, name, bool(includes), ok, total, have, len(priv)))
            if args.missing is not None:
                # With "--missing ALL", each line also names the group.
                prefix = name + "\t" if args.missing == "ALL" else ""
                for n in sorted(cnames - idents):
                    if n not in priv:
                        print(prefix + n)
                for n in sorted(classes - iclasses):
                    if "@" + n not in priv:
                        print(prefix + "@" + n)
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
    if args.declared:
        with open(args.declared, "w") as f:
            json.dump({"release": args.release, "arch": args.arch, "names": names_out}, f,
                      indent=0, sort_keys=True)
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
