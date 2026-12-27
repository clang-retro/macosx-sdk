# The headers

The headers come from two sources:

- The Darwin open source projects of Mac OS X 10.4 (Apple Public Source
  License and BSD licenses). These give the C library, the kernel, Mach,
  the Objective-C runtime and CoreFoundation headers.
- Headers that we wrote. These give Foundation, the small files in
  `headers/own/` and the CoreFoundation headers that CF-368.28 does not
  have, in `headers/own-frameworks/`.

The generated headers are in `include/` and
`frameworks/CoreFoundation.framework/Headers/`. They are kept in the
repository, so you do not need the Darwin sources to build a sysroot.

## Making the headers again

Do these steps:

1. Get the Darwin sources:

       tools/fetch-sources.sh build/src

   The script clones each tag of `headers/sources` from
   <https://github.com/apple-oss-distributions>.

2. Build MIG (the Mach interface generator):

       tools/build-migcom.sh build/src/bootstrap_cmds-60 build/src/xnu-792.25.20 build/migcom

3. Install the headers:

       python3 tools/install-headers.py build/src include

`clang` must be on `PATH`. The script uses it as the C preprocessor
for MIG.

## The files that control the headers

| File | Contents |
|------|----------|
| `headers/sources` | The Darwin projects and their tags. |
| `headers/darwin.manifest` | One row for each header: the destination in `include/`, the source file, and the change to make (`copy`, `striplibc`, `xnu`, `carboncore`, `carbonconfig` or `rpcgen`). |
| `headers/darwin-10.5.manifest` | The headers of the Mac OS X 10.5 libraries, in the same format, with the changes `copy`, `xnu`, `configure` and `autoheader` (refer to [The libraries of Mac OS X 10.5](#the-libraries-of-mac-os-x-105)). |
| `headers/configure/` | The configure values of the `configure` and `autoheader` changes. |
| `headers/kernel.manifest` | The Kernel.framework headers, in the same format as `headers/frameworks.manifest` (refer to [Kernel.framework](#kernelframework)). |
| `headers/mig.list` | The Mach interface headers to make with MIG, the `.defs` file of each, and optional C preprocessor flags. A destination that starts with `../frameworks/` is a framework header. |
| `headers/own/` | Headers that we wrote. The script copies them into `include/`. |
| `headers/own-frameworks/` | Framework headers that we wrote. The script copies them into `frameworks/`. A header here replaces a Darwin header of the same name. |
| `headers/patches/` | Patches that the script applies to `include/` at the end, and patches in `headers/patches/frameworks/` that it applies to `frameworks/`. Each patch adds a notice with the change and its date. |
| `headers/patches/libs/` | Patches that `tools/install-libheaders.py` applies to the headers of a library after it installs them, one folder for each library (for example `libs/cups`). They add the names of Mac OS X 10.5. |
| `headers/carbon/` | The definitions of the Carbon headers (refer to [The Carbon headers](carbon.md)). |

The changes are these:

- `copy`: the file is not changed.
- `striplibc`: the `//Begin-Libc` to `//End-Libc` blocks are removed,
  as the Libc build does.
- `xnu`: the kernel-only and private blocks are removed with
  `tools/unifdef.py`, as the xnu build does. The script removes only
  blocks with simple conditions, as the `unifdef` of Darwin did.
- `xnukernel`, `xnuversion` and `ionetkernel`: the changes for the
  Kernel.framework headers (refer to [Kernel.framework](#kernelframework)).
- `rpcgen`: the source is an RPC protocol file (`.x`). `rpcgen -h -C`
  makes the C header from it, as the Libinfo build does. The script
  removes the prototypes of the server (`_svc`) functions, because
  libSystem has only the client functions, and puts the license
  comment of the source at the top. `rpcgen` must be on `PATH`.
- `carbonconfig`: in `TargetConditionals.h`, the values
  `@CONFIG_EMBEDDED@`, `@CONFIG_IPHONE@` and `@CONFIG_IPHONE_SIMULATOR@`
  become `0`, as the CarbonHeaders build does for Mac OS X. Without this
  change, `#if TARGET_OS_IPHONE` does not compile.

A changed file starts with a notice that gives the change and its date.
The Apple Public Source License tells us to do this.

The headers of Libinfo are the `PUBLIC_HEADERS` of its subprojects:
`netdb.h`, `aliasdb.h`, `bootparams.h`, `printerdb.h`, `ifaddrs.h`,
`membership.h`, `ntsid.h`, `dns_sd.h`, the `rpc/` and `rpcsvc/`
headers, `DNSServiceDiscovery/DNSServiceDiscovery.h` and the resolver
compatibility headers. Include `<rpc/rpc.h>` before
`<rpcsvc/yp_prot.h>`. `netdb_async.h` is a private header of
Libinfo-222.4.12, thus it is not in the SDK.

The NetInfo headers are `netinfo/ni.h`, `netinfo/ni_util.h`,
`netinfo/ni_prot.h` and `netinfo/nibind_prot.h`. Libinfo-222.4.12
installs them in `/usr/local/include/netinfo`, but the headers of
Mac OS X 10.3 and earlier had them in `/usr/include/netinfo`, and
libSystem has the NetInfo functions in all releases. `ni_prot.h` and
`nibind_prot.h` are made from `ni_prot.x` and `nibind_prot.x` with the
`rpcgen` change. A patch puts the names after `#endif` in `ni.h` and
`ni_util.h` into comments.

Patches add prototypes of libSystem functions that the Darwin headers
do not declare: `xdr_opaque_auth` (`rpc/auth.h`), `xdr_accepted_reply`
and `xdr_rejected_reply` (`rpc/rpc_msg.h`), `svcfd_create`,
`svcudp_enablecache` and `registerrpc` (`rpc/svc.h`), `xdr_sizeof`
(`rpc/xdr.h`, 10.4 and later), `malloc_good_size`
(`malloc/malloc.h`), and `mbr_sid_to_string`, `mbr_string_to_sid` and
`mbr_check_service_membership` (`membership.h`, when
`MAC_OS_X_VERSION_MAX_ALLOWED` is 1050 or more, as in the 10.5 header).

These libSystem headers are in `headers/own/`, written from the
documentation:

- `notify.h` and `notify_keys.h`: the notification functions of 10.3
  and later (`notify_post`, `notify_register_check` and the others) and
  the names of the system notifications.
- `CommonCrypto/CommonDigest.h`: the MD2, MD4, MD5, SHA-1 and SHA-2
  digests of 10.4. The one-call functions (`CC_MD5` and the others) and
  SHA-224 are for 10.5 and later.
- `CommonCrypto/CommonCryptor.h` and `CommonCrypto/CommonHMAC.h`: the
  ciphers and HMAC of 10.5 and later.
- `libkern/OSCacheControl.h`: `sys_cache_control` and
  `sys_icache_invalidate` (10.3 and later), and `sys_dcache_flush`
  (10.5 and later).

The patch `rpcsvc-yp_prot.h.patch` changes the `typedef` of `bool` in
`rpcsvc/yp_prot.h`. The `typedef` is only for C without `<stdbool.h>`.
Without the change, C++ and a C file that includes `<stdbool.h>` do
not compile.

## Headers for 10.0 to 10.3

All sysroots have the headers of 10.4. They declare some functions that
the older releases do not have. A program that calls such a function
does not link. The patches change the headers where a macro or an
inline function of 10.4 calls a function that 10.0 or 10.1 does not
have:

- `ctype.h`: `__maskrune`, `__toupper` and `__tolower` are inline
  functions for 10.0 and 10.1.
- `architecture/ppc/math.h`: `fpclassify` uses the builtin of clang and
  `math_errhandling` is a constant for 10.0 and 10.1.

In each SDK of Apple, the default of `MAC_OS_X_VERSION_MAX_ALLOWED` is
the release of the SDK. Thus `build-sysroot.sh` sets the default to
1000, 1010, 1020 or 1030 in the `AvailabilityMacros.h` of the 10.0 to
10.3 sysroots (the 10.4 headers have 1040). A header can then declare an
interface only for the releases that have it:

- `darwin-10.3-routines.patch` adds the Mach traps and routines that
  10.0 to 10.3 declare (`mach_traps.h`, `message.h`, `vm_map.h`,
  `host_priv.h`, `task.h`) and the port set functions of 10.3
  (`sys/event.h`), when `MAC_OS_X_VERSION_MAX_ALLOWED` is less than 1040.
  It also adds the bootstrap routines (`mach/bootstrap.h`) and the RPC
  subsystem calls (`mach_port.h`, `task.h`, `rpc.h`) of 10.0 and 10.1,
  when `MAC_OS_X_VERSION_MAX_ALLOWED` is less than 1020.
- `NSPropertyList.h` and `NSKeyedArchiver.h` declare the property list
  formats and the keyed archives only from 10.2.
- `IOBluetoothUserLib.h` declares
  `IOBluetoothDeviceRequestAuthentication` for all releases, because
  10.2 has it.
- `Kerberos-old-releases.patch` adds the Kerberos functions that 10.1
  and 10.2 declare and that 10.3 or 10.4 removed (`profile.h`, `krb.h`,
  `des.h`, `krb5.h`). For 10.1, `Kerberos.h` also includes the
  KerberosSupport and KerberosPreferences frameworks (MoreFiles, the
  FSSpec path functions, the Mach server functions and the preference
  file functions). Only the 10.1 sysroot has these two frameworks.
- `debuglog.h`, `sys_generic.h` and `winscard_msg.h` of PCSC declare
  the internal functions of PC/SC Lite that only the 10.1 headers have.
  For a later release, these headers declare nothing.
- `Files.h` of CarbonCore declares `CSParam`, the AppleShare volume
  mount records (`AFPVolMountInfo`, `AFPXVolMountInfo`) and the bits of
  `vMAttrib` that MoreFiles uses.

`tools/parity.py` also sets `MAC_OS_X_VERSION_MAX_ALLOWED` to the
release for 10.0 to 10.3. For 10.1 and 10.2, the schema keys of
SystemConfiguration are `CFSTR` macros, as in the 10.4 SDK of Apple.
The script thus counts the macro names of SystemConfiguration.

Some headers of 10.0 to 10.3 are not in 10.4. They come from older
Darwin projects: `netinfo/_lu_types.h` (Libinfo-129.4),
`netiso/iso.h` and `netns/ns.h` (xnu-201.19), and `sys/ktrace.h` and
`sys/disklabel.h` with its `machine/`, `ppc/` and `i386/` headers
(xnu-517.12.7). `rpcsvc/yp.h` and `rpcsvc/yppasswd.h` are our own
headers (`headers/own/rpcsvc`), written from the NIS protocol. IOKit
gets `adb/IOADBLib.h` (xnu-201.19) and
`graphics/IOAccelSurfaceControl.h` (IOKitUser-67.15).

Mac OS X 10.0 and 10.1 have the BSD `curses.h` of Libcurses-24, not
the `curses.h` of ncurses. `headers/darwin-10.1.manifest` and
`headers/patches-10.1` make `include-10.1/`, and `build-sysroot.sh`
copies it over `include/` for the sysroots of 10.0 and 10.1.

Mac OS X 10.0 to 10.2 have OpenSSL 0.9.6, not OpenSSL 0.9.7. The
headers of OpenSSL 0.9.6e (OpenSSL-12) are for all three releases.
`headers/darwin-10.2.manifest` and `headers/patches-10.2` make
`include-10.2/`, and `build-sysroot.sh` copies it over `include/` for
the sysroots of 10.0 to 10.2. The patch declares the IDEA functions and
`COMP_zlib`, which the libcrypto of 10.2 has.

Mac OS X 10.3 has OpenSSL 0.9.7b, not OpenSSL 0.9.7i. In 0.9.7b, the
CFB ciphers (`EVP_des_cfb` and others) are functions, not macros.
`tools/install-libheaders.py SRC SYSROOT include-10.3 openssl097b`
makes `include-10.3/` from OpenSSL-22, and `build-sysroot.sh` copies it
over `include/` for the sysroot of 10.3.

Some interfaces are only in 10.0 to 10.3, or have a different form
there. Our headers, written from the published documentation, declare
them for the releases that export them:

- New headers: `OpenGL/gluContext.h` (the GLU functions with a CGL
  context), `GLUT/tube_gc.h`, `CoreAudio/AudioHardwarePlugIn.h` (the
  HAL plug-in interface), `AudioUnit/AUNTComponent.h` (the render
  callbacks of 10.0 to 10.5), `AppleShareClient/afpClient.h`,
  `AppleShareClientCore/afpURL.h` (and `afpHLMount.h` of 10.6), the
  JavaEmbedding headers of 10.1 to 10.3, and `CarbonCore/fenv.h` of
  10.0 and 10.1.
- In 10.0, `AudioDeviceID` is a pointer and `kAudioDeviceUnknown` is a
  null pointer. `CoreMIDI.h` includes the driver interface
  (`CoreMIDIServer/MIDIDriver.h`), as in 10.0.
- The JavaEmbedding headers need `<JavaVM/jni.h>`. If the sysroot does
  not have it, they declare a small set of JNI types.
- The Carbon YAML adds the PMTicket interface of PrintCore, the
  calibrator callbacks of `ColorPicker.h`, the video card gamma of
  ColorSync, and the functions that 10.0 to 10.3 export and later
  releases removed (`Displays.h`, `Quickdraw.h`, `Drag.h`,
  `DataBrowser.h`, `QuickTimeMusic.h`, `QuickTimeStreaming.h` and
  others). The key `upp_if` of a callback gates only its UPP
  functions.
- The upper case BLAS names of `vBLAS.h` (`SDOT` and others) are the
  Fortran entry points of vecLib.
- In 10.0, the OpenGL framework does not re-export `libGLU.dylib`. A
  program that calls GLU links `libGLU.dylib` itself.

For the C99 functions that 10.0 to 10.2 do not have, use libc99 of
clang-retro/dos-sdk (`scripts/build-c99-macosx.sh`).

## The libraries of Mac OS X 10.5

`headers/darwin-10.5.manifest` lists the headers of the open source
libraries that only Mac OS X 10.5 has. `tools/install-headers.py`
installs them into `include/` as it does for `headers/darwin.manifest`.
`build-sysroot.sh` removes them from the sysroots of 10.0 to 10.4.

| Library | Headers | Project |
| --- | --- | --- |
| libapr, libaprutil (APR 1.2.7) | `apr-1/` | apr-12 |
| libsvn_* (Subversion 1.4.4) | `subversion-1/` | subversion-16 |
| libneon (neon 0.26.3) | `neon/` | neon-8 |
| libexpat (expat 2.0.0) | `expat.h`, `expat_external.h` | expat-6 |
| libfcgi (FastCGI 2.4.0) | `fastcgi.h`, `fcgi_config.h`, `fcgi_stdio.h`, `fcgiapp.h`, `fcgimisc.h`, `fcgio.h`, `fcgios.h` | FastCGI-4 |
| libwrap (tcp_wrappers 7.6) | `tcpd.h` | tcp_wrappers-18 |
| libxar | `xar/xar.h` | xar-36.1 |
| libffi | `ffi/` | libffi-10 |
| libdtrace | `dtrace.h`, `sys/dtrace.h`, `sys/dtrace_glue.h` | dtrace-48, xnu-1228.5.20 |

The configure script of a library makes some of its headers from a
template. Two changes make these headers in the same way, with the
values of the configure script for Mac OS X 10.5 in
`headers/configure/` (one file for each header):

- `configure`: each `@NAME@` of the template becomes its value, as
  `config.status` does (`apr.h`, `apu.h`, `apu_want.h`, `apr_ldap.h`).
  A name without a value, or a value that the template does not use,
  stops the script.
- `autoheader`: each `#undef NAME` line becomes `#define NAME VALUE`,
  or `/* #undef NAME */` when the file gives no value, as
  `config.status` does for a configuration header (`fcgi_config.h`).

The values come from the configure scripts and from the libraries of
10.5: for example, libaprutil has the SQLite 3 driver but no LDAP
functions, thus `APU_HAVE_SQLITE3` is 1 and `APR_HAS_LDAP` is 0.

Mac OS X 10.6 and 10.7 have newer versions of APR, APR-util and
Subversion. `headers/darwin-10.6.manifest` and
`headers/darwin-10.7.manifest` install their headers into
`include-10.6/` and `include-10.7/`, in place of those of 10.5:

| Release | APR | APR-util | Subversion | Projects |
| --- | --- | --- | --- | --- |
| 10.6 | 1.3.5 | 1.3.7 | 1.6.5 | apr-23, subversion-35 |
| 10.7 | 1.4.5 | 1.3.12 | 1.6.18 | apr-30, subversion-52 |

The `configure106` and `configure107` changes do the same as
`configure`, with the values for 10.6 and 10.7. A fifth column of the
manifest can give an ed script of the project. The change applies the
script after the values, as the Makefile of the project does. For
example, `fix-apr.h.ed` of the APR project makes the 64-bit types and
the byte order of `apr.h` from `__LP64__` and `__BIG_ENDIAN__`. The
APR-util of 10.7 has the LDAP functions (`--with-ldap`, OpenLDAP),
thus `APR_HAS_LDAP` is 1 in 10.7.

The audit library (libbsm) of 10.6 and 10.7 is OpenBSM 1.1 (OpenBSM-21),
in place of bsm-2.11 of 10.5. The manifests install `bsm/libbsm.h`,
`bsm/audit_filter.h` and `bsm/audit_uevents.h`, as the Xcode project
does. `headers/patches-10.7/bsm-libbsm.h.patch` adds the functions of
the audit session flags of 10.7 (`audit_get_sflags`, `au_sflagstostr`
and others), which OpenBSM 1.1 does not have.

Mac OS X 10.6 and 10.7 have libiconv 1.11. This libiconv exports
`iconv`, `iconv_open` and the other names without the `lib` prefix,
thus its `iconv.h` does not rename them. `headers/darwin-10.6.manifest`
copies `iconv.h` and `localcharset.h` from libiconv-30, which has the
installed headers. Mac OS X 10.7 also has zlib 1.2.5 (zlib-37.2), which
`headers/darwin-10.7.manifest` copies.

Mac OS X 10.6 and 10.7 have libpcap 1.0.0 (libpcap-23.1).
`headers/darwin-10.6.manifest` copies `pcap.h`, `pcap-bpf.h`,
`pcap-namedb.h` and the `pcap/` headers, as the Makefile of the project
installs them.

The Objective-C runtime headers of 10.6 and 10.7 come from objc4-437.3
and objc4-493.11, in place of objc4-274 and the headers of this project
of 10.5. The manifests copy the headers that the Xcode project of
objc4 makes public. objc4-493 does not install `objc/error.h`, thus
`headers/darwin-10.7.removed` removes it from the 10.7 sysroot.

Use the headers as the projects tell:

- APR and Subversion: give `-I$SDK/usr/include/apr-1` (the output of
  `apr-1-config --includes`). Some APR-util headers, such as
  `apr_dbd.h`, need `apu.h` and `apr_pools.h` first.
- libffi: give `-DMACOSX` and include `<ffi/ffi.h>`.
- DTrace: give `-D_LONGLONG_TYPE`, as the dtrace project does, for the
  32-bit `GElf` types of `dtrace.h`.
- `fcgio.h` is a C++ header.

These headers are not installed: `mod_dav_svn.h` of Subversion (it
needs the Apache httpd headers), the headers of the SWIG bindings of
Subversion, Net-SNMP (the net_snmp Makefile sets
`GnuNoInstallHeaders`), libzfs (its source is not in
apple-oss-distributions) and libutil (it installs its headers in
`/usr/local/include`).

## Frameworks from the Darwin sources

`headers/frameworks.manifest` lists the framework headers that come
from the Darwin projects of Mac OS X 10.4. Each row gives the
destination under `frameworks/`, the source and the change. The script
removes each Headers folder that the manifest names before it installs
the headers again. These frameworks come from Darwin:

| Framework | Darwin projects |
| --- | --- |
| IOKit | IOKitUser, xnu (`iokit/IOKit`), IOHIDFamily, IOUSBFamily, IOGraphics, IOStorageFamily, IOSerialFamily, IONetworkingFamily, IOAudioFamily, IOFireWireFamily, IOSCSIArchitectureModelFamily, IOCDStorageFamily, IODVDStorageFamily |
| DiskArbitration | DiskArbitration |
| SystemConfiguration | configd |
| Security | libsecurity_keychain, libsecurity_cssm, libsecurity_authorization, libsecurity_ssl, libsecurity_mds, libsecurity_asn1 |
| CFNetwork (in CoreServices) | CFNetwork |
| DirectoryService | DirectoryService |
| PCSC | SmartCardServices |
| CarbonCore (in CoreServices): `ConditionalMacros.h`, `MacTypes.h`, `MacErrors.h`, `Endian.h` | CarbonHeaders |

The headers of each framework are the headers that the build of the
project installs in the public Headers folder of the framework (the
copy phases of the Xcode project, `PUBLIC_HEADERS` of a ProjectBuilder
project, or `INSTALL_MI_LIST` of xnu). For Security, they are
`Security.h` of libsecurity_keychain, the headers that it includes,
`AuthorizationPlugin.h`, `AuthSession.h`, `eisl.h`, `SecAsn1Coder.h`
and the ASN.1 template headers of libsecurity_asn1 (`asn1Templates.h`,
`X509Templates.h`, `certExtensionTemplates.h`, `csrTemplates.h`,
`keyTemplates.h`, `nameTemplates.h`, `ocspTemplates.h` and
`osKeyTemplates.h`). `Security.h` does not include `AuthSession.h`,
`SecAsn1Coder.h` and the template headers. Include them directly. The
other headers of the Security projects (`SecManifest.h`, the
`*Priv.h` headers) are private. They are not in the SDK.

The CMS headers (`SecCmsBase.h`, `SecCmsContentInfo.h`,
`SecCmsDecoder.h`, `SecCmsDigestContext.h`, `SecCmsDigestedData.h`,
`SecCmsEncoder.h`, `SecCmsEncryptedData.h`, `SecCmsEnvelopedData.h`,
`SecCmsMessage.h`, `SecCmsRecipientInfo.h`, `SecCmsSignedData.h`,
`SecCmsSignerInfo.h` and `SecSMIME.h`) are in
`headers/own-frameworks/Security.framework/Headers/`, written from the
documentation. Their declarations are for 10.4 and later
(`MAC_OS_X_VERSION_MAX_ALLOWED` 1040 or more): 10.3 has an older form
of some of the functions. `SecCmsContentInfoSetContentOther` is for
10.5 and later. `SECOidTag` gives only the first values of the list.

Patches in `headers/patches/frameworks/` change these framework headers:

- `AUTH_TYPE_FIX_` of `Security/SecKeychain.h` shifts an unsigned
  value. The original macro shifts a signed value past 32 bits on
  i386, and then C++ does not accept the enum values.
- `SecBase.h`, `SecCertificate.h`, `SecIdentity.h`, `SecKey.h`,
  `SecPolicy.h` and `SecTrust.h` get the functions that their 10.5
  versions add (for example `SecCertificateCopyPublicKey`,
  `SecTrustSetPolicies` and `SecCopyErrorMessageString`), when
  `MAC_OS_X_VERSION_MAX_ALLOWED` is 1050 or more.
- `SecureTransport.h` gets the SSL functions of 10.5
  (`SSLCopyPeerCertificates`, `SSLCopyTrustedRoots`,
  `SSLSetCertificateAuthorities`, `SSLCopyCertificateAuthorities` and
  `SSLCopyDistinguishedNames`), `oidsalg.h`, `oidscert.h` and
  `oidsattr.h` get the object identifiers of 10.5, and
  `certExtensionTemplates.h` gets the templates of the qualified
  certificate statements, when `MAC_OS_X_VERSION_MAX_ALLOWED` is 1050
  or more.
- `Security.h` includes the headers of 10.5 that we wrote
  (`headers/own-frameworks`): `SecTrustSettings.h`, `CMSDecoder.h`,
  `CMSEncoder.h` and `SecureDownload.h`. Their declarations are for
  `MAC_OS_X_VERSION_MAX_ALLOWED` 1050 or more. The code signing
  (`SecCode`, `SecStaticCode`, `SecRequirement`) and `SecItem` names
  that 10.5 exports are not declared: their headers are public only
  from 10.6.

The patch `CFNetwork-additions.patch` adds names of Mac OS X 10.5 to
the CFNetwork headers of CFNetwork-129 (10.4): `CFNetServiceGetPortNumber`,
`kCFStreamPropertyHTTPFinalRequest`, `kCFStreamErrorDomainWinSock` and
`kCFStreamPropertySSLPeerTrust`. It also makes `CFNetwork.h` include
`CFProxySupport.h`, which we wrote (`headers/own-frameworks`). The 10.5
names are only for `MAC_OS_X_VERSION_MAX_ALLOWED` 10.5 or later.

The IOKit framework has these changes:

- MIG makes `IOKit/iokitmig_c.h` from `iokitmig.defs` of IOKitUser
  with `-DIOKIT`, as the IOKitUser build does. A patch makes
  `iokitmig.h` include `IOKit/IOTypes.h` first, which gives the
  `io_name_t` types.
  `IOKit-iokitmig.h.releases-10.5.patch` adds the routines that MIG
  makes from `device.defs` of 10.5 (xnu-1228), 10.6 (xnu-1456) and
  10.7 (xnu-1699): `io_connect_method`, `io_connect_async_method`,
  `io_connect_map_memory_into_task` and
  `io_connect_unmap_memory_from_task` (10.5), and
  `io_registry_entry_get_registry_entry_id` (10.6), in
  `MAC_OS_X_VERSION_MAX_ALLOWED` blocks. In 10.7, the inband output of
  the two method routines comes before the scalar output.
  `device-device_types.h.patch` adds the 64-bit scalar and reference
  types of 10.5 that these routines use (`io_scalar_inband64_t` and
  `io_async_ref64_t`).
- `IOKit/hidsystem/event_status_driver.h` comes from IOKitUser, and
  `drivers/event_status_driver.h` comes from xnu.
- The HID Manager headers of Mac OS X 10.5 (`hid/IOHIDBase.h`,
  `IOHIDDevice.h`, `IOHIDElement.h`, `IOHIDValue.h`, `IOHIDQueue.h`,
  `IOHIDTransaction.h` and `IOHIDManager.h`) were written for this SDK
  (`headers/own-frameworks/IOKit.framework`). A patch makes
  `hid/IOHIDLib.h` include `IOHIDManager.h`, as the 10.5 header does.
- Patches add functions that IOKit exports and that later SDKs
  declare: the `IOObjectCopy...Class` functions of 10.4 to
  `IOKitLib.h`, and these functions of 10.5: `IOConnectCall...Method`
  and `IOConnect(Un)MapMemory64` to `IOKitLib.h`, `IODataQueueEnqueue`
  to `IODataQueueClient.h`, and the power assertion functions to
  `pwr_mgt/IOPMLib.h`. Each group has a `MAC_OS_X_VERSION_MAX_ALLOWED`
  guard.

The CarbonHeaders files include each other as `<MacTypes.h>`. The
change `carboncore` makes these includes name the framework
(`<CarbonCore/MacTypes.h>`). `usr/include/CarbonCore/MacTypes.h`
includes the `MacTypes.h` of the framework, because `CFBase.h`
includes `<CarbonCore/MacTypes.h>`.

`CoreServices.h` was written for this SDK. It includes the headers of
CarbonCore, OSServices and CFNetwork. Include it, not the headers of a
framework in CoreServices. Mac OS X 10.0 has no CFNetwork, thus
`CoreServices.h` includes CFNetwork only if it is there. It also
includes AE and LaunchServices when they are in Core Services (10.5).
In the same way, it includes SearchKit (10.3 and later), Metadata
(10.4 and later) and DictionaryServices (10.5 and later). We wrote the
headers of these three frameworks from the published documentation
(`frameworks/CoreServices.framework/Frameworks/*/Headers`).

The other headers of CarbonCore and OSServices are made from
definition files. Refer to [The Carbon headers](carbon.md).

## Kernel.framework

Kernel.framework has the headers for kernel extensions (kexts). It has
no library, thus `build-sysroot.sh` makes its folder
(`Versions/A/Headers` and the `Headers` link). The headers come from
xnu-792.25.20, the kernel of Mac OS X 10.4.11. Thus only the 10.4
sysroot has Kernel.framework. The kernel of 10.5 (xnu-1228) has other
kernel programming interfaces, and its source is not in
`headers/sources`.

`headers/kernel.manifest` lists the headers. They come from these
sources:

- xnu: the files of `INSTALL_KF_MI_LIST` and `INSTALL_KF_MD_LIST`
  (default: `EXPORT_MI_LIST` and `EXPORT_MD_LIST`) in each folder that
  the `installhdrs` pass of xnu visits (`INSTINC_SUBDIRS` and the
  `_PPC` and `_I386` lists). These are the `sys`, `net`, `netinet`,
  `netinet6`, `netat`, `nfs`, `vfs`, `hfs`, `ufs`, `miscfs`, `mach`,
  `mach_debug`, `kern`, `vm`, `ipc`, `device`, `default_pager`,
  `UserNotification`, `IOKit`, `libkern`, `libkern/c++`, `libsa`,
  `pexpert`, `architecture`, `mach-o`, `machine`, `ppc` and `i386`
  headers, and `stdarg.h`, `stdbool.h`, `stdint.h` and `string.h`.
  The change `xnukernel` removes the blocks of `MACH_KERNEL_PRIVATE`,
  `BSD_KERNEL_PRIVATE` and the other private macros, `KERNEL_PRIVATE`
  and `PRIVATE`, and keeps the blocks of `KERNEL`, as
  `KINCFRAME_UNIFDEF` of `makedefs/MakeInc.def` does. The xnu build does
  not install a file that has only comments after this change (for
  example `kern/lock.h`), thus the manifest does not list these files.
- `libkern/version.h` is made from `version.h.template`. The change
  `xnuversion` puts in the version 8.11.1 of `config/MasterVersion`, as
  `config/newvers.pl` does.
- MIG makes the kernel MIG headers from the `.defs` files of xnu with
  the defines of the xnu build (`-DKERNEL -DKERNEL_PRIVATE
  -DXNU_KERNEL_PRIVATE -DPRIVATE`): the user headers `mach/clock.h`,
  `mach/task.h`, `mach/vm_map.h`, `mach/upl.h` and the others of
  `MIG_UUHDRS`, the server headers `mach/exc_server.h`,
  `mach/notify_server.h` and the others of `MIG_USHDRS`, and
  `default_pager/default_pager_object.h` (see `headers/mig.list`).
- The IOKit families: the headers of the copy phases of each Xcode or
  Project Builder project that go to `Kernel.framework/Headers`. These
  are `IOKit/usb` (IOUSBFamily), `IOKit/storage` (IOStorageFamily,
  IOCDStorageFamily and IODVDStorageFamily), `IOKit/scsi`
  (IOSCSIArchitectureModelFamily), `IOKit/network` (IONetworkingFamily),
  `IOKit/serial` (IOSerialFamily), `IOKit/graphics`, `IOKit/i2c` and
  `IOKit/ndrvsupport` (IOGraphics), `IOKit/hid`, `IOKit/hidevent` and
  `IOKit/hidsystem` (IOHIDFamily), `IOKit/audio` (IOAudioFamily) and
  `IOKit/firewire` (IOFireWireFamily). The IONetworkingFamily build
  makes its headers with a shell script. The change `ionetkernel` does
  the same: it removes the `__MBUF_TRANSITION` blocks and replaces
  `__MBUF_PROTO` with `mbuf_t`.

The patches `headers/patches/frameworks/Kernel-*.patch` correct
errors of the source files that clang does not accept or warns about:

- `sys/kpi_socketfilter.h`, `net/init.h`, `net/kpi_interfacefilter.h`,
  `net/kpi_protocol.h` and `netat/aurp.h` do not close their first
  `#if` block. The patches add the `#endif`.
- `sys/kpi_socket.h`, `net/if_ether.h`, `netinet/in_arp.h`,
  `IOKit/IOKitDebug.h`, `IOKit/hidsystem/IOHIKeyboardMapper.h` and
  `IOKit/usb/IOUSBCompositeDriver.h` have a name after `#endif`. The
  patch puts the name in a comment.
- `IOKit/IODMACommand.h` (`walkAll`) and `IOKit/graphics/IOFramebuffer.h`
  (`probe`) declare a member with an extra qualification. The patches
  remove it.
- `IOKit/storage/IOCDTypes.h` and `IOKit/audio/IOAudioStream.h` have a
  `typedef` without a name. The patches remove the `typedef`.

To compile a kernel extension, give the headers with `-I` and use the
flags of a kext:

    K=sysroots/macosx10.4/System/Library/Frameworks/Kernel.framework/Headers
    clang --target=powerpc-apple-macosx10.4 -std=gnu99 -DKERNEL -nostdinc \
      -fno-builtin -fno-common -mkernel -I$K -c start.c
    clang -x c++ --target=powerpc-apple-macosx10.4 -std=gnu++98 -DKERNEL \
      -nostdinc -fno-builtin -fno-common -mkernel -fapple-kext -fno-rtti \
      -fno-exceptions -I$K -c driver.cpp

Clang does not accept `-mkernel` and `-fapple-kext` for C++ on i386.
Compile C++ for i386 without them. `tests/kext-check.sh` compiles the
kext of `tests/kext` in this way (refer to [Tests](tests.md)).

Know these limits:

- Many BSD headers (for example `sys/socket.h` and `netinet/in.h`) do
  not include the headers that give their types, as in xnu. Include
  `sys/types.h` and `sys/param.h` first.
- Some headers include a file that the xnu build does not put in
  Kernel.framework (for example `sys/ucontext.h` includes
  `machine/ucontext.h`, and `sys/termios.h` includes
  `sys/ttydefaults.h`). Do not use these headers.
- With `-Wall`, clang warns about the C++ headers of xnu and the
  families: overloaded virtual functions, `struct` and `class` tags of
  one class, access declarations and the `apple_kext_compatibility`
  attribute. Use `-Wno-overloaded-virtual -Wno-mismatched-tags
  -Wno-deprecated -Wno-unknown-attributes`.
- On PowerPC, `OSMetaClassBase` has the `apple_kext_compatibility`
  attribute of GCC. It gives the vtable layout of GCC 2.95 that the
  PowerPC kernel of 10.4 uses for kexts. Clang ignores the attribute.
  Thus make sure that the vtables of a C++ kext for PowerPC agree with
  the kernel before you load it.

## The headers of the /usr/lib libraries

`tools/install-libheaders.py SRC SYSROOT include` installs the headers
of the libraries in `/usr/lib` from the Darwin projects of Mac OS X
10.4. For each library, it does the steps that the Makefile of the
project does before the build: it unpacks the source archive and
applies the patches of the project. Some libraries make headers with
their configure scripts (`xmlversion.h`, `iconv.h`, `curses.h` and the
other ncurses headers). For these, the script runs configure for
PowerPC Mac OS X 10.4 with clang and the sysroot SYSROOT. Then it copies
the public headers and applies the patches of
`headers/patches/libs/LIBRARY`. These patches add the functions of the
newer versions in Mac OS X 10.5 (libedit, CUPS 1.3, curl 7.16.3,
SQLite 3.4 and iODBC 3.52), in `MAC_OS_X_VERSION_MAX_ALLOWED >= 1050`
blocks.

| Library | Project | Headers |
| --- | --- | --- |
| zlib 1.2.3 | zlib-18 | `zlib.h`, `zconf.h` |
| bzip2 | bzip2-16 | `bzlib.h` |
| libiconv 1.9 | libiconv-13.2 | `iconv.h`, `libcharset.h`, `localcharset.h` |
| libxml2 2.6.16 | libxml2-16 | `libxml2/libxml/` |
| libxslt 1.1.12 | libxslt-8.4.3 | `libxslt/`, `libexslt/` |
| OpenSSL 0.9.7i | OpenSSL-26.2 | `openssl/` (10.6 and 10.7 have OpenSSL 0.9.8, see below) |
| OpenSSL 0.9.7b | OpenSSL-22 | `openssl/` of 10.3, in `include-10.3/` (recipe `openssl097b`) |
| curl 7.13.1 | curl-28.0.3 | `curl/` |
| ncurses 5.4 | ncurses-15 | `curses.h`, `ncurses.h`, `term.h`, `form.h`, `menu.h`, `panel.h` and others |
| libedit 2.6.9 | libedit-5.1 | `histedit.h`, `readline/` |
| libpcap 0.9.4 | libpcap-16 | `pcap.h`, `pcap-bpf.h`, `pcap-namedb.h` |
| Linux-PAM | pam-14 | `pam/` |
| HTML Tidy | tidy-14 | `tidy/` |
| iODBC | iodbc-28 | `sql.h`, `sqlext.h`, `iodbcinst.h` and others |
| CUPS 1.1 | cups-86 | `cups/` |
| BSM | bsm-2.11 | `bsm/` |
| SQLite 3.1.3 | sqlite.org (public domain) | `sqlite3.h` |
| Kerberos for Macintosh 5.5.3 | Kerberos-65.18 | `krb5.h`, `com_err.h`, `profile.h`, `des.h`, `krb.h`, `kerberosIV/`, `gssapi/`, and the headers of the Kerberos framework |
| OpenLDAP 2.2.19 | OpenLDAP-69.1.2 | `ldap.h`, `lber.h`, `lber_types.h`, `ldap_cdefs.h`, `ldap_features.h`, `ldap_schema.h`, `ldap_utf8.h`, `slapi-plugin.h` |

The libxslt configure script needs an installed libxml2, so the script
makes `xsltconfig.h` and `exsltconfig.h` from their templates with the
values of the release. The CUPS Makefile also installs `cups/image.h`,
but that header includes the `config.h` of the build. Thus the SDK does
not have it.

The OpenLDAP recipe does not run configure. It makes `lber_types.h` and
`ldap_features.h` from their templates with the values that configure
gives on Mac OS X: the version of `build/version.var`, POSIX threads,
and no LDAPv2 referrals or Kerberos IV bind (the defaults). As the
Makefile of the project does, it also copies `ldap.h` and `lber.h` into
the LDAP framework. It also copies `ldap_schema.h` and `ldap_utf8.h`
into the framework, because the LDAP framework of 10.5 exports their
functions. In C, include `<stddef.h>` before `ldap_utf8.h`,
because it uses `wchar_t` and does not include a header for it.

The Kerberos recipe does what the build phases of the KerberosFramework
and Kerberos5 Xcode projects do, without configure. It has a Python
copy of the `compile_et` script of the project, which makes the error
table headers from the `.et` files with 32-bit signed codes. Then it
puts the codes of the error tables before `krb5.hin`, `profile.hin` and
`gssapi.hin`, as the `CatHeader` step does. `gssapi.h` takes the
`SIZEOF` values of configure, which are the same for ppc and i386.
`gssapi_krb5.h` takes the prologue of its Makefile with `<stdint.h>`.
The framework copies name the framework in their includes
(`<Kerberos/krb5.h>`), as the `MakeFrameworkHeader` step does. The 19
framework headers are the public headers of the Xcode project; the
recipe writes them into `frameworks/Kerberos.framework/Headers`. Then
it applies the patches of `headers/patches/kerberos` to them. The
patches add the names of Kerberos for Macintosh 6.0 (Mac OS X 10.5) to
`krb5.h` (the extended error messages, the allocated initial
credentials options, `krb5_cc_new_unique` and the credentials cache
cursor), `gssapi.h` and `gssapi_krb5.h`, in blocks
`#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050`. `Kerberos-releases-10.6.patch`
adds the functions of MIT Kerberos 1.7 (KerberosLibraries-81, Mac OS X
10.6) to `krb5.h` (the name flags, the credentials cache locks and
configuration, and the initial credentials options), `profile.h` and
`gssapi_krb5.h`, in blocks `#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060`.
The patch also adds the AD-IF-RELEVANT functions of 10.5 to
`gssapi_krb5.h`.

CI runs the script after it builds the sysroots and compares the result
with `include/`, `include-libs-10.6/` and `include-libs-10.7/`.

### The libraries that are newer in 10.6 and 10.7

Mac OS X 10.6 and 10.7 have newer versions of some libraries. For these,
the script installs the headers of each version, not patches with
`MAC_OS_X_VERSION_MAX_ALLOWED` blocks. The headers of 10.6 go into
`include-libs-10.6/`, and those of 10.7 into `include-libs-10.7/`.
`build-sysroot.sh` copies `include-libs-10.6/` over `include/` for 10.6
and 10.7, then `include-libs-10.7/` for 10.7.

| Library | 10.6 | 10.7 | Source |
| --- | --- | --- | --- |
| SQLite | 3.6.12 | 3.7.5 | sqlite.org (public domain) |
| libxml2 | 2.7.3 | 2.7.3 | libxml2-21.15.1 (Darwin project) |
| libxslt | 1.1.24 | 1.1.24 | libxslt-10.10 (Darwin project) |
| CUPS | 1.4.6 (cups-218.28) | 1.5.4 (cups-297.11) | Darwin projects |
| ncurses | 5.7 (ncurses-27) | same | Darwin project |
| libedit | libedit-13 | 3.0 (libedit-28) | Darwin projects |

The SQLite recipe makes `sqlite3.h` as the Makefile of each version
does. For 3.7, it does what `tool/mksqlite3h.tcl` does: it adds the
source identifier and `SQLITE_API`, and appends `sqlite3rtree.h`.

The libxml2 and libxslt projects of 10.6 have the source with the
changes of Apple, and no patches. The recipes make `xmlversion.h`,
`xsltconfig.h` and `exsltconfig.h` from their templates with the values
that configure gives with the flags of the Makefiles: for libxml2, ICU
but no iconv (`--with-icu=yes --with-iconv=no`). The libxml2 of Apple
declares the ICU converter type in `encoding.h`, thus the headers do not
need the ICU headers.

The headers of two more libraries need no configure step.
`headers/darwin.manifest` copies them from their Darwin projects without
change:

| Library | Project | Headers |
| --- | --- | --- |
| libresolv (BIND 9 resolver) | libresolv-19 | `resolv.h`, `nameser.h`, `arpa/nameser.h`, `dns.h`, `dns_util.h` |
| Cyrus SASL 2.1.18 | passwordserver_sasl-59.4 | `sasl/` |

On Mac OS X, `arpa/nameser.h` and `arpa/nameser8_compat.h` are links to
the headers of the same name in `usr/include`. The SDK has copies.

## Foundation

The Foundation headers in `frameworks/Foundation.framework/Headers/`
were written for this SDK from the published Foundation programming
interface. No text was taken from Apple's headers. They hold the common
classes: `NSObject`, `NSString`, `NSArray`, `NSDictionary`, `NSSet`,
`NSValue`, `NSNumber`, `NSData`, `NSDate`, `NSNull`, `NSException`,
`NSAutoreleasePool` and `NSEnumerator`.

`NS_DURING` puts an `NSHandler2` record on the stack. The record starts
with a `jmp_buf`. Foundation reads the exception from the word after the
`jmp_buf`, so do not change the start of the record.

Foundation of 10.0 to 10.4 uses `unsigned int` for counts and indexes.
`NSInteger` and `NSUInteger` (from 10.5) are `int` and `unsigned int` on
all releases.

The Foundation headers also have `NSGeometry`, `NSMethodSignature`,
`NSInvocation`, `NSProcessInfo`, `NSNotification`, `NSRunLoop`,
`NSAttributedString` and the path functions of `NSPathUtilities.h`.

They also have these groups:

- Values and text: `NSCharacterSet`, `NSScanner`, `NSIndexSet`,
  `NSIndexPath`, `NSDecimal`, `NSDecimalNumber`, `NSAffineTransform`,
  `NSByteOrder.h` and `NSError`.
- Formatters, dates and locales: `NSFormatter`, `NSNumberFormatter`,
  `NSDateFormatter`, `NSCalendarDate`, `NSCalendar`, `NSTimeZone` and
  `NSLocale`.
- Collections: `NSSortDescriptor`, `NSValueTransformer`, the hash and
  map table functions, and the 10.5 classes `NSHashTable`, `NSMapTable`,
  `NSPointerArray` and `NSPointerFunctions`. On 10.0 to 10.4,
  `NSHashTable` and `NSMapTable` are opaque structs, as before 10.5.
- Archives and preferences: `NSCoder`, `NSArchiver`, `NSUnarchiver`,
  `NSKeyedArchiver`, `NSKeyedUnarchiver`, `NSPropertyListSerialization`,
  `NSUserDefaults` and `NSURL`.
- Files and processes: `NSFileManager`, `NSFileHandle`, `NSPipe`,
  `NSBundle`, `NSTask`, the search path functions of
  `NSPathUtilities.h` and `NSDebug.h`.
- Threads and run loops: `NSThread`, `NSLock`, `NSConditionLock`,
  `NSRecursiveLock`, `NSCondition`, `NSTimer`, `NSNotificationQueue`,
  `NSDistributedNotificationCenter`, `NSDistributedLock`, `NSUndoManager`
  and the delayed perform methods of `NSRunLoop.h`.
- Streams and ports: `NSStream`, `NSInputStream`, `NSOutputStream`,
  `NSHost`, `NSPort`, `NSMachPort`, `NSMessagePort`, `NSSocketPort`,
  `NSPortMessage`, the port name servers and `NSProxy`.
- URL loading (10.3 and later): `NSURLRequest`, `NSURLResponse`,
  `NSURLConnection`, `NSURLDownload`, `NSURLProtocol`, `NSURLCache`, the
  credential and authentication classes, `NSHTTPCookie`,
  `NSHTTPCookieStorage` and the error codes of `NSURLError.h`.
  `NSURLHandle` is there from 10.0.
- Key-value coding, and key-value observing (10.3 and later).
- Network services (10.2 and later): `NSNetService` and
  `NSNetServiceBrowser`.
- Distributed objects: `NSConnection`, `NSDistantObject`,
  `NSDistantObjectRequest`, `NSProtocolChecker` and `NSPortCoder`.
- Predicates (10.4 and later): `NSPredicate`, `NSComparisonPredicate`,
  `NSCompoundPredicate` and `NSExpression`.
- XML: `NSXMLParser` (10.3 and later), and the XML tree classes
  `NSXMLNode`, `NSXMLElement`, `NSXMLDocument`, `NSXMLDTD` and
  `NSXMLDTDNode` (10.4 and later).
- Apple events and scripts: `NSAppleEventDescriptor`,
  `NSAppleEventManager` and `NSAppleScript`. `NSAppleEventDescriptor.h`
  includes `CoreServices.h`. Before 10.5, the Apple Event Manager is in
  ApplicationServices, thus the header also includes
  `ApplicationServices.h` on those releases.
- Spotlight (10.4 and later): `NSMetadataQuery`, `NSMetadataItem` and
  the result classes.
- `NSOperation`, `NSInvocationOperation`, `NSOperationQueue` and
  `NSGarbageCollector` (10.5 and later).
- `NSClassDescription` and `NSSpellServer`.
- Scripting: `NSScriptClassDescription`, `NSScriptCommandDescription`,
  `NSScriptCommand` and the commands of the standard suite,
  `NSScriptSuiteRegistry`, `NSScriptCoercionHandler`,
  `NSScriptExecutionContext`, the object specifiers, the whose tests,
  and the scripting categories of `NSObject`.
- Other functions: the garbage collector allocation functions of
  `NSZone.h`, `NSMakeCollectable` (10.5), the HFS file type functions of
  `NSHFSFileTypes.h` and the Java bridge of `NSJavaSetup.h`.

A class that programs can subclass has instance variables of the size
that it has on 10.4, or more. Some classes do not have the same size on
all releases. A header gives the largest size, so that the instance
variables of a subclass do not overlap the instance variables of the
class. The class does not exist before the release that first exports
it (for example `NSError` is 10.3 and later).

## AppKit and Cocoa

The AppKit headers in `frameworks/AppKit.framework/Headers/` were
written for this SDK from the published AppKit programming interface.
No text was taken from Apple's headers. They hold the classes that a
program needs to open windows, draw and get events: `NSApplication`,
`NSResponder`, `NSView`, `NSWindow`, `NSScreen`, `NSEvent`, `NSCursor`,
`NSImage`, `NSImageRep`, `NSBitmapImageRep`, `NSColor`,
`NSGraphicsContext`, `NSPasteboard`, `NSMenu`, `NSMenuItem` and
`NSInputManager` with the `NSTextInput` protocol. `Cocoa.h` includes
Foundation and AppKit.

The headers also hold the controls and their cells: `NSCell`,
`NSActionCell`, `NSControl`, `NSButton`, `NSTextField`,
`NSSecureTextField`, `NSSlider`, `NSImageView`, `NSBox`, `NSScroller`,
`NSClipView`, `NSScrollView`, `NSProgressIndicator`, `NSMenuItemCell`,
`NSPopUpButton`, `NSStepper`, `NSMatrix`, `NSForm`,
`NSSegmentedControl`, `NSComboBox`, `NSSearchField`, `NSColorWell`,
`NSLevelIndicator`, `NSDatePicker`, `NSSplitView` and `NSTabView`, with
`NSFont`, `NSText` and `NSParagraphStyle`.

The text system is there too: `NSAttributedString` (the AppKit
attributes and the string drawing methods), `NSTextStorage`,
`NSLayoutManager`, `NSTextContainer`, `NSTypesetter`,
`NSATSTypesetter`, `NSGlyphGenerator`, `NSGlyphInfo`, `NSTextView`,
`NSTextAttachment`, `NSTextList`, `NSTextTable`, `NSRulerView` and
`NSRulerMarker`, with `NSFontManager`, `NSFontDescriptor`,
`NSSpellChecker` and the `NSUserInterfaceValidations` protocol.

For lists and trees there are `NSTableView`, `NSTableColumn`,
`NSTableHeaderView`, `NSTableHeaderCell`, `NSOutlineView`, `NSBrowser`
and `NSBrowserCell`, with the informal protocols of their data sources
and delegates.

The panels are `NSPanel` (with the alert panel functions), `NSAlert`,
`NSSavePanel`, `NSOpenPanel`, `NSColorPanel`, `NSFontPanel`,
`NSPrintPanel`, `NSPageLayout` and `NSDrawer`. For printing there are
`NSPrintInfo`, `NSPrintOperation` and `NSPrinter`. `NSApplication.h`
has modal sessions, sheets, the services functions and
`NSAppKitVersionNumber`. `NSNibLoading.h` loads nib files.

For drawing there are `NSBezierPath`, `NSShadow`, `NSGradient` (10.5),
`NSColorList`, `NSColorSpace` and the AppKit methods of
`NSAffineTransform`. The other services are `NSWorkspace`, `NSSound`,
`NSStatusBar`, `NSStatusItem`, `NSHelpManager` and `NSFileWrapper`.

A document-based application can use `NSDocument`,
`NSDocumentController` and `NSWindowController`. A window can have an
`NSToolbar` with `NSToolbarItem` and `NSToolbarItemGroup` (10.5) items.

For Cocoa bindings there are `NSKeyValueBinding.h` (the binding
methods and names), `NSController`, `NSObjectController`,
`NSArrayController`, `NSTreeController`, `NSUserDefaultsController`,
`NSDictionaryController` (10.5) and `NSTreeNode` (10.5). `NSNib` loads
a nib file more than one time.

`psops.h` declares the 463 Display PostScript operator functions
(`PSmoveto`, `PSsetgray`, `PSwindow` and the others), and
`dpsOpenStep.h` the `DPSContext` type, the DPS exception names and the
DPS client functions. They were written from the PostScript Language
Reference and the Display PostScript client library documentation. An
operand of an operator is an argument (`float` for a number, `int` for
an integer or a boolean, a C string for a name or a string), and a
result is a pointer argument. Mac OS X has no Display PostScript
server, so these functions are only for old programs. `AppKit.h` does
not include `psops.h`. `NSFont.h` has the `NSAFM` keys of the font
metrics.

`NSOpenGL.h` has `NSOpenGLPixelFormat`, `NSOpenGLContext` and
`NSOpenGLPixelBuffer`. `NSOpenGLView` draws with them. The other image
representations are `NSCachedImageRep`, `NSCustomImageRep`,
`NSEPSImageRep`, `NSPDFImageRep`, `NSPICTImageRep` and `NSCIImageRep`.
`NSAnimation.h` has `NSAnimation` and `NSViewAnimation` (10.4).
`NSGraphics.h` also has the window depth functions, the bezel and
tiled-rectangle functions and the screen update functions.

`NSTokenField` and `NSTokenFieldCell` (10.4) show tokens in a text
field. These classes are in Mac OS X 10.5 only: `NSViewController`,
`NSDockTile`, `NSTrackingArea` (with the tracking area methods of
`NSView`), `NSAnimationContext`, `NSCollectionView` and
`NSCollectionViewItem`, `NSPathControl`, `NSPathCell` and
`NSPathComponentCell`, `NSRuleEditor`, `NSPredicateEditor` and
`NSPredicateEditorRowTemplate`.

`NSMovie` and `NSMovieView` play QuickTime movies. `NSQuickDrawView`
draws with QuickDraw. `NSInputServer.h` has the server side of an
input method. `NSColorPicker` and the `NSColorPicking.h` protocols make
a color picker for `NSColorPanel`. `NSSpeechSynthesizer` and
`NSSpeechRecognizer` (10.3) speak text and recognize spoken commands.
`NSPersistentDocument` (10.4) is a document that keeps its data with
Core Data. `NSMenuView`, `NSSimpleHorizontalTypesetter` and the nib
connectors (`NSNibConnector`, `NSNibOutletConnector`,
`NSNibControlConnector`) are the older classes that a program of 10.0
to 10.4 can use. `NSInterfaceStyle.h` has the interface style
functions.

`NSAccessibility.h` (10.2) has the accessibility methods of the user
interface elements, the helper functions, and the names of the
attributes, roles, subroles, actions and notifications. Each name has
the availability of the first release that exports it. The scripting
methods of the application, documents, windows and text storage are in
`NSApplicationScripting.h`, `NSDocumentScripting.h`,
`NSWindowScripting.h` and `NSTextStorageScripting.h`.

`NSErrors.h` has the names of the exceptions of the Application Kit.

AppKit of 10.6 adds these classes: `NSRunningApplication` (a running
application and its activation), `NSPasteboardItem` (with the
`NSPasteboardWriting` and `NSPasteboardReading` protocols and the new
methods of `NSPasteboard`), `NSTextInputContext`, `NSTouch` and
`NSOpenGLLayer`. AppKit of 10.7 adds `NSPopover`,
`NSLayoutConstraint` (Auto Layout, with the constraint methods of
`NSView` and `NSWindow`), `NSDraggingItem`, `NSDraggingImageComponent`,
`NSDraggingSession` (with the `NSDraggingSource` protocol),
`NSTableRowView`, `NSTableCellView` and `NSTextFinder`. The constants
of 10.6 and 10.7 (accessibility names, image names, pasteboard types,
workspace notifications and the other keys) are in the headers of their
classes. All of these names are in blocks of 1060 and 1070.
`NSGeometry.h` of Foundation has `NSEdgeInsets` (10.7).

These classes hold an array `_retro_<class>_reserved` in place of their
instance variables. The instance sizes of the 10.6 and 10.7 classes
were not measured. On i386, do not make subclasses of them. On x86_64
the runtime moves the instance variables of a subclass, so subclasses
are safe there.

The 32-bit Objective-C runtime keeps the instance variables of a class
at fixed offsets. A subclass puts its instance variables after the
instance variables of its superclass. Thus each header must give the
class the same size as on Mac OS X 10.4. The headers declare the first
instance variable that programs use (for example `_nextResponder` of
`NSResponder`). They hold the other bytes in an array with the name
`_retro_<class>_reserved`. Do not use these arrays.

These are the instance sizes, in bytes, from the classes of Mac OS X
10.4. `tests/link/cocoa.m` makes sure that the headers agree.

| Class | Size | Class | Size |
| --- | --- | --- | --- |
| `NSObject` | 4 | `NSResponder` | 8 |
| `NSView` | 80 | `NSWindow` | 132 |
| `NSApplication` | 76 | `NSEvent` | 60 |
| `NSScreen` | 32 | `NSCursor` | 20 |
| `NSImage` | 28 | `NSImageRep` | 28 |
| `NSBitmapImageRep` | 52 | `NSPasteboard` | 48 |
| `NSMenu` | 28 | `NSMenuItem` | 64 |
| `NSInputManager` | 64 | `NSColor` | 4 |
| `NSGraphicsContext` | 4 | | |

The sizes of the other classes were checked against the classes of
Mac OS X 10.4 and 10.5 systems, with the program of
`tools/gen-classsizes.py` (see below). The classes of 10.5 only were
checked on 10.5. Each class has the same size on 10.4 and 10.5.

| Class | Size | Class | Size |
| --- | --- | --- | --- |
| `NSFont` | 24 | `NSText` | 84 |
| `NSParagraphStyle` | 48 | `NSCell` | 20 |
| `NSActionCell` | 36 | `NSControl` | 92 |
| `NSButtonCell` | 68 | `NSButton` | 92 |
| `NSTextFieldCell` | 48 | `NSTextField` | 100 |
| `NSSliderCell` | 104 | `NSImageView` | 104 |
| `NSBox` | 136 | `NSScroller` | 120 |
| `NSClipView` | 132 | `NSScrollView` | 120 |
| `NSProgressIndicator` | 144 | `NSMenuItemCell` | 116 |
| `NSPopUpButtonCell` | 128 | `NSMatrix` | 176 |
| `NSTabView` | 148 | `NSFontManager` | 52 |
| `NSFontDescriptor` | 28 | `NSTextStorage` | 28 |
| `NSTextContainer` | 28 | `NSGlyphInfo` | 8 |
| `NSTextAttachment` | 16 | `NSTextAttachmentCell` | 24 |
| `NSTextList` | 20 | `NSRulerMarker` | 32 |
| `NSRulerView` | 144 | `NSLayoutManager` | 216 |
| `NSTypesetter` | 12 | `NSATSTypesetter` | 100 |
| `NSTextView` | 84 | `NSSpellChecker` | 84 |
| `NSTableColumn` | 40 | `NSTableHeaderView` | 116 |
| `NSTableHeaderCell` | 48 | `NSTableView` | 228 |
| `NSOutlineView` | 332 | `NSBrowserCell` | 20 |
| `NSBrowser` | 160 | `NSPanel` | 132 |
| `NSSavePanel` | 248 | `NSOpenPanel` | 256 |
| `NSAlert` | 120 | `NSColorPanel` | 252 |
| `NSFontPanel` | 612 | `NSPrinter` | 48 |
| `NSPrintInfo` | 12 | `NSPrintOperation` | 4 |
| `NSDrawer` | 100 | `NSBezierPath` | 88 |
| `NSShadow` | 40 | `NSColorList` | 36 |
| `NSColorSpace` | 36 | `NSSound` | 40 |
| `NSStatusBar` | 20 | `NSStatusItem` | 44 |
| `NSHelpManager` | 32 | `NSWorkspace` | 20 |
| `NSFileWrapper` | 28 | `NSGradient` | 32 |
| `NSWindowController` | 40 | `NSDocument` | 52 |
| `NSDocumentController` | 24 | `NSToolbar` | 64 |
| `NSToolbarItem` | 72 | `NSToolbarItemGroup` | 84 |
| `NSController` | 60 | `NSObjectController` | 92 |
| `NSArrayController` | 132 | `NSTreeController` | 140 |
| `NSUserDefaultsController` | 84 | `NSNib` | 32 |
| `NSTreeNode` | 32 | `NSDictionaryController` | 184 |
| `NSOpenGLPixelFormat` | 24 | `NSOpenGLPixelBuffer` | 16 |
| `NSOpenGLContext` | 12 | `NSOpenGLView` | 100 |
| `NSCachedImageRep` | 44 | `NSCustomImageRep` | 40 |
| `NSEPSImageRep` | 44 | `NSPDFImageRep` | 44 |
| `NSPICTImageRep` | 48 | `NSCIImageRep` | 32 |
| `NSAnimation` | 76 | `NSViewAnimation` | 120 |
| `NSTokenFieldCell` | 128 | `NSTokenField` | 120 |
| `NSViewController` | 52 | `NSDockTile` | 60 |
| `NSTrackingArea` | 40 | `NSAnimationContext` | 32 |
| `NSCollectionViewItem` | 68 | `NSCollectionView` | 272 |
| `NSPathComponentCell` | 76 | `NSPathCell` | 104 |
| `NSPathControl` | 112 | `NSRuleEditor` | 204 |
| `NSPredicateEditor` | 240 | `NSPredicateEditorRowTemplate` | 36 |
| `NSMovie` | 24 | `NSMovieView` | 112 |
| `NSQuickDrawView` | 92 | `NSInputServer` | 12 |
| `NSColorPicker` | 16 | `NSSpeechSynthesizer` | 8 |
| `NSSpeechRecognizer` | 8 | | |

`tools/gen-measure.py` checks the instance size of every class of the
headers of all frameworks (refer to [tests.md](tests.md)). On 10.4 and 10.5,
all of them agree with the classes of the system. Classes whose layout
is not public have reserved words (`_retro_Class_reserved`) in place of
their instance variables.

To compare the AppKit sizes above with a real system, make the check
program and run it on that release:

    python3 tools/gen-classsizes.py classsizes.m
    clang --target=ppc-apple-macosx10.4 -isysroot sysroots/macosx10.4 \
        classsizes.m -framework Cocoa -lobjc -o classsizes

The program prints `OK` or `DIFF` for each class. It reads only the
class structures of the runtime.

`NSPrintPanel` (248 bytes) and `NSPageLayout` (188 bytes) are
subclasses of `NSObject` from 10.4. Before 10.4 they are panels.

`NSTextInputClient.h` is for 10.5 and later. Use it only when
`MAC_OS_X_VERSION_MAX_ALLOWED` is 1050 or more.

## ApplicationServices

The ApplicationServices umbrella framework holds CoreGraphics, ATS,
ColorSync, QD, AE, LaunchServices, HIServices, PrintCore,
SpeechSynthesis, ImageIO and CoreText in its `Frameworks` folder. Include `<ApplicationServices/ApplicationServices.h>`. Clang
finds a framework in an umbrella framework only from a header of the
umbrella framework.

- CoreGraphics: the Quartz 2D interface. It has `CGFloat` (a
  `float`), the geometry types, the affine transforms, paths, colors,
  color spaces, patterns, shadings, functions, fonts, images, data
  providers and consumers, the drawing context, bitmap contexts,
  layers, the PDF interface (documents, pages, objects, PDF contexts
  and the scanner), the PostScript converter, the OpenGL context and
  the window levels. It also has Quartz Display Services (displays,
  modes, gamma tables, capture, palettes, configuration and fades),
  Quartz Event Services (events, event sources and event taps), the
  remote operation functions, the session dictionary and the window
  list of 10.5. Each function has the availability macro of the first
  release that exports it. The blend modes of 10.5 are only declared
  when `MAC_OS_X_VERSION_MAX_ALLOWED` is 1050 or more. In the same
  way, `CGDirectDisplayID` is a pointer type before 10.5 and a
  `uint32_t` from 10.5, as in the SDKs of those releases. These headers
  were written for this SDK.
- ATS, ColorSync, QD, AE, LaunchServices, HIServices, PrintCore and
  SpeechSynthesis: Carbon headers made from definition files (see
  [The Carbon headers](carbon.md)). QuickDraw has the opaque port and
  region types of Carbon (`GrafPtr`, `RgnHandle`), the port accessors
  the Carbon Font Manager (`FM*`), ATSUI (`ATSUnicode.h`), FontSync
  (`FontSync.h`), the named and scaled cursors, the text rendering
  flags and the bottleneck procedures of `CQDProcs`. ATS
  has the font types, `ATSFont.h`, the layout types and the SFNT
  types. ColorSync has the profile, color world, conversion and
  device functions and the QuickDraw matching functions. PrintCore has
  `PMCore.h`, `PMDefinitions.h`, the job ticket core (`PMTicket.h`) and
  the ticket templates (`PMTemplate.h`).
  QD also has the Display Manager list callbacks and the classic
  low-memory accessors. HIServices has the Process Manager, Icon
  Services, Internet Config (`InternetConfig.h`), the Pasteboard
  Manager, Translation Services, the Accessibility API (`AXUIElement.h`,
  `AXValue.h` and the `AX*Constants.h` names) and Universal Access.
- ImageIO (10.4 and later): image sources (`CGImageSource.h`), image
  destinations (`CGImageDestination.h`) and the keys of the image
  property dictionaries (`CGImageProperties.h`). These headers were
  written for this SDK.
- CoreText (10.5 and later): fonts, font descriptors and collections,
  glyph info, attributed string keys, run delegates, paragraph styles,
  tabs, runs, lines, typesetters, frames and framesetters. Mac OS X 10.4
  has a private framework of the same name, but `build-sysroot.sh` puts
  the headers only in the 10.5 sysroot. All of the functions are marked
  10.5 and later, and
  `ApplicationServices.h` includes `CoreText.h` only when
  `MAC_OS_X_VERSION_MAX_ALLOWED` is 1050 or more. These headers were
  written for this SDK.

Mac OS X 10.5 moved AE and LaunchServices to Core Services. Then
`CoreServices.h` includes them, and `ApplicationServices.h` includes
them only if they are in ApplicationServices. Mac OS X 10.0 and 10.1
have no HIServices framework: their Process Manager is in HIToolbox of
Carbon. In those sysroots, the HIServices headers are in HIToolbox.

`MacTypes.h` of CarbonCore gives the basic types of Carbon (`UInt32`,
`OSStatus`, `Boolean`, `Str255`, `Point`, `Rect` and the others) to these
headers and to CoreFoundation.

CF-368.28 does not have all of the public CoreFoundation interface of
Mac OS X 10.4. Our headers in `headers/own-frameworks/` add
`CFAttributedString.h`, `CFCalendar.h`, `CFDateFormatter.h`,
`CFNumberFormatter.h` and `CFNotificationCenter.h`, and a full
`CFLocale.h` in place of the short Darwin header. The patch
`CoreFoundation-additions.patch` adds `CFStringCreateWithBytesNoCopy`,
`CFRunLoopGetMain`, the `FSRef` functions of `CFURL.h` and the new
headers to `CoreFoundation.h`.

For 10.5, our headers add `CFError.h`, `CFFileDescriptor.h` and
`CFStringTokenizer.h`. The patch `CoreFoundation-names.patch` adds the
10.5 names of `CFBundle.h`, `CFString.h`, `CFStream.h` and
`CFTimeZone.h`, and `CFPreferencesAppValueIsForced`. The patch
`SystemConfiguration-names.patch` adds the 10.5 names of
SystemConfiguration: Bond and VLAN interfaces, media options, the
schema keys and `SCCopyLastError`.

## Carbon

The Carbon umbrella framework holds HIToolbox and NavigationServices in
its `Frameworks` folder. Include `<Carbon/Carbon.h>`, which includes Core
Services and ApplicationServices first, as Apple's header does.

- HIToolbox: Carbon headers made from definition files (see
  [The Carbon headers](carbon.md)). It has Carbon Events, the Window,
  Menu, Control, Dialog and List Managers, TextEdit, the Carbon Scrap
  Manager, the Drag Manager, Appearance, Help Tags, Interface Builder
  nibs (`IBCarbonRuntime.h`) and the Apple Event interaction functions.
  `HIGeometry.h` gives the coordinate conversion functions. HIObject,
  HIView, HIToolbar and HITheme are the interfaces of 10.2 and
  later. HIShape (with `HIPoint`, `HISize` and `HIRect`) is in
  `HIServices/HIShape.h` for each release, because it moved from
  HIToolbox to HIServices in 10.5. The headers of HIToolbox include it. `DataBrowser.h` has the Data Browser control. `MacTextEditor.h`
  has MLTE (the TXN functions) and HITextView.
  `HIImageViews.h`, `HISlider.h` and `HITextViews.h` have the image
  view, slider and text view functions of 10.5. `HICocoaView.h` (written
  by hand) has the views that hold a Cocoa view and `HIViewDrawNSImage`.
  In C, `NSView` and `NSImage` are incomplete structs. `HIView.h` also
  has the functions of 10.5 that use a view or a theme type and that
  Apple's SDK has in `Menus.h` or `MacWindows.h`, so that these headers
  do not include each other. `MacWindows.h` has the window depth and
  color space functions of 10.6 and the full screen functions of 10.7.
  `TextServices.h`, `TSMTE.h`, `Keyboards.h`, `TypeSelect.h` and
  `Translation.h` have the Text Services Manager, the keyboard layout
  functions, type selection and the Translation Manager.
- NavigationServices: the Navigation Services functions of the classic
  Mac OS, and the dialog functions of 10.1 and later.
- CommonPanels: the color conversion functions of the Color Picker
  (`ColorPicker.h`), the font panel and font collections (`FontPanel.h`)
  and the NSL dialog (`NSL.h`).
- SecurityHI: the keychain dialogs (`KeychainHI.h`), the certificate and
  trust panels (`SecCertificateSupport.h`) and URL Access
  (`URLAccess.h`). `SecCertificateSupport.h` includes
  `<Security/Security.h>`.
- Help: the Apple Help functions (`AppleHelp.h`).
- CarbonSound: the Sound Manager (`Sound.h`).
- OpenScripting: the Open Scripting Architecture and AppleScript
  (`OSA.h`, `OSAComp.h`, `OSAGeneric.h`, `AppleScript.h`,
  `ASDebugging.h`). `OSAID` and the mode flags are 32-bit types, also
  in 64-bit code. `OSA.h` has the script data functions of 10.6.
- Print: the print dialogs and the page and document functions
  (`PMApplication.h`).
- HTMLRendering: the HTML Rendering Library (`HTMLRendering.h`).
- SpeechRecognition: the Speech Recognition Manager
  (`SpeechRecognition.h`).
- Ink: the handwriting recognition functions of 10.3 and later
  (`Ink.h`). `Carbon.h` includes it only if the release has Ink.
- ImageCapture: the classic Image Capture API (`ICAApplication.h`):
  the parameter blocks, objects, properties and the download
  functions, the session and upload functions of 10.4 and the `kICA*`
  string keys of 10.4 to 10.6, and the notification, object data and
  device browser functions of 10.5. `ICADevice.h` has the object and
  property calls of device modules. `ICACamera.h` has the camera
  property types and messages. Up to 10.4, `ICAObject`,
  `ICAProperty`, `ICAConnectionID`, `ICAEventDataCookie` and
  `ICAScannerSessionID` are opaque pointers. From 10.5 they are
  `UInt32`, and `ICAHeader` has an `ICAError` result and an
  `unsigned long` value of the caller.

QuickDraw (`Quickdraw.h`) declares `WindowRef` and `DialogRef`, so that
the headers of HIToolbox can use them without a circular include.

## OpenGL and GLUT

`tools/gen-gl.py` makes `gl.h`, `glext.h`, `gl3.h` and `gliDispatch.h`
of the OpenGL framework. It reads the Khronos OpenGL API registry
(`gl.xml`) and the names that libGL of 10.4 to 10.7 exports. Run it again when
you change the script:

    python3 tools/gen-gl.py path/to/OpenGL-Registry/xml/gl.xml

`gl.h` has OpenGL 1.0 to 1.5, and the functions of OpenGL 2.0 and 2.1
that libGL exports. libGL of 10.4 exports OpenGL 2.0 without
`glBlendEquationSeparate`; libGL of 10.5 exports all of 2.0 and 2.1.
`glext.h` has the extensions of which libGL exports half of the
functions or more, with only the exported functions, and three Apple
and ATI extensions that the registry does not have
(`GL_APPLE_flush_render`, `GL_ATI_blend_equation_separate` and
`GL_ATIX_pn_triangles`). A function that libGL of 10.4 does not export
is in a block `#if MAC_OS_X_VERSION_MAX_ALLOWED >= R` of the first
release R that exports it. An extension that only 10.6 or 10.7 exports
is in a block of that release.

`gl3.h` (10.7) has the core profile of OpenGL 3.2, with the functions
that libGL of 10.7 exports. A program includes `gl3.h` or `gl.h`, not
both. `gl3.h` uses the base types of `OpenGL/gltypes.h` when
`OpenGL.h` included it.
On Mac OS X 10.4, `GLint`, `GLuint`, `GLsizei`, `GLenum` and
`GLbitfield` are `long` types, as in the headers of Apple.

The other OpenGL headers were written for this SDK: `glu.h` (from
`include/GL/glu.h` of clang-retro/mac-sdk), `OpenGL.h` and the CGL
headers. `CGLIOSurface.h` (10.6) declares `CGLTexImageIOSurface2D`.
`CGLContext.h` declares the start of the CGL context: the
renderer and its dispatch table. A program can call a renderer function
directly, for example `ctx->disp.finish(ctx->rend)`.

The order of the entries in `gliDispatch.h` is the alphabetical order
of the OpenGL 1.0 and 1.1 functions. We did not examine this order on a
real Mac. Do not use entries other than `finish` and `flush` until a
test on Mac OS X 10.4 shows the order is correct.

`frameworks/GLUT.framework/Headers/glut.h` was written for this SDK from
the GLUT 3 specification. It declares the GLUT functions that
GLUT.framework of 10.4 exports. It does not declare the GLE and sphere
map functions of that framework.

## Accelerate and vecLib

`frameworks/vecLib.framework/Headers` holds the vecLib headers. They
were written for this SDK. `cblas.h` is written from the CBLAS
interface of the BLAS Technical Forum standard. `clapack.h` is made by
`tools/gen-clapack.py` from `clapack.h` of CLAPACK 3.2.1 (netlib), and
it is under the LAPACK license (`LICENSES/LAPACK.txt`). The functions
that only 10.6 or 10.7 exports (LAPACK 3.1 and 3.2) are in blocks of
`MAC_OS_X_VERSION_MAX_ALLOWED`. The other
headers are written from the published vecLib documentation. `vForce.h`,
`vDSP.h` and the vImage `Conversion.h` declare the functions of 10.7 in
`#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070` blocks. Accelerate (10.3 and
later) has vecLib as a sub-framework.
`frameworks/Accelerate.framework/Frameworks/vecLib.framework/Headers`
is a link to the same headers, and `build-sysroot.sh` copies the files
of the link.

| Header | Contents |
| --- | --- |
| `vecLib.h` | The umbrella header. |
| `vecLibTypes.h` | The vector types (`vFloat`, `vUInt32` and the others). On PowerPC they need `-maltivec`. |
| `cblas.h`, `vBLAS.h` | The BLAS. Mac OS X 10.0 has 11 functions. 10.2 and later have all of them. |
| `vDSP.h` | The signal processing functions: Fourier transforms, convolution, and vector and matrix arithmetic. The names with the `vDSP_` prefix are in 10.4 and later. The names without the prefix are in 10.0 and later. |
| `vForce.h` | The array math functions (`vvsinf` and the others) of 10.4 and later. |
| `clapack.h` | The LAPACK functions (`dgesv_` and the others) of 10.2 and later. Each function takes its arguments by address. A matrix is in column-major order. The header uses the type names `__CLPK_integer`, `__CLPK_real` and the others. |
| `vfp.h` | vMathLib: the libm functions (`vsinf`, `vpowf` and the others) on vectors of four floats. |
| `vBasicOps.h` | Integer arithmetic on vectors: division and multiplication of each element, and 64 bit and 128 bit add, subtract, shift and rotate. |
| `vBigNum.h` | Arithmetic on integers of 128 to 1024 bits (`vU256`, `vS512` and the others). |
| `vectorOps.h` | Matrix products of 4x4 to 32x32 matrices, and the BLAS on arrays of vectors (`vSdot`, `vSgemm` and the others). |

Each function has the availability of the first release that exports
it. The functions of `vfp.h`, `vBasicOps.h` and `vBigNum.h`, and the
vector functions of `vectorOps.h`, are declared only when the compiler
has AltiVec (`-maltivec`) or SSE2. `vectorOps.h` does not declare
`vec_sdot`, because the `vec_` names belong to the AltiVec compiler
interface.

CLAPACK 3.2.1 does not have `dlasd9_` and `slasd9_` of LAPACK 3.0, but
vecLib exports them. The vecLib of 10.6 also exports the routines of
LAPACK 3.1.1 under a `_311_` name (for example `dlarrv_311_`) and the
`xLAZQ3` and `xLAZQ4` routines of LAPACK 3.1. The table `EXTRA` of
`tools/gen-clapack.py` gives their declarations. The 10.7 sysroot does
not declare the routines of 10.6 that 10.7 does not export.

vecLib also exports each BLAS, LAPACK and vForce function under the
names that Fortran compilers use: without the underscore (`dgesv`), in
capitals (`DGESV`, `DGESV_`) and, for vForce, with an underscore
(`vvsqrtf_`). The headers do not declare these names, because a C
program calls the names with the underscore (LAPACK) or without it
(vForce), and because short names such as `second` and `lsame` can
conflict with the names of a program. `tools/parity.py` thus shows a
low parity for Accelerate. The functions of the C interface are all
declared, except the internal names (`ATLU_*`, `Init_vImage`,
`SetvImage*`, `SignalAtlasParamError`, `gMacBLAS*`, `InitMachOLib`).

`frameworks/Accelerate.framework/Frameworks/vImage.framework/Headers`
holds the vImage headers of 10.3 and later. They were written for this
SDK from the published vImage documentation. A program includes
`<Accelerate/Accelerate.h>`, which includes `vImage.h`.

| Header | Contents |
| --- | --- |
| `vImage.h` | The umbrella header. |
| `vImage_Types.h` | The pixel types, `vImage_Buffer`, `vImage_AffineTransform`, the error codes and the flags. |
| `Alpha.h` | Alpha compositing, premultiplication and clipping to alpha. |
| `Conversion.h` | Conversion between pixel formats, table lookup and channel operations. |
| `Convolution.h` | Convolution, box and tent filters, and Richardson-Lucy deconvolution. |
| `Geometry.h` | Rotation, scaling, affine warp, reflection, shear and resampling filters. |
| `Histogram.h` | Histograms, equalization and contrast stretch. |
| `Morphology.h` | Dilation, erosion, and maximum and minimum filters. |
| `Transform.h` | Color matrix, gamma, polynomial and table transforms. |

The headers do not declare `Init_vImage`, `SetvImageThreadState`,
`SetvImageThreadCount` and `SetvImageVectorAvailable`. Accelerate
exports them, but they are not part of the published interface.

Before 10.5, an umbrella framework names the libraries that it
re-exports with LC_SUB_UMBRELLA and LC_SUB_LIBRARY. The linker does not
find a symbol through two such umbrellas (Accelerate, then vecLib, then
libBLAS). Thus `tools/make-stubs.py` lets the stub of an umbrella also
load and name the libraries in the folder of each sub-framework.

## OpenAL

`frameworks/OpenAL.framework/Headers` holds the OpenAL headers of 10.4
and later. They were written for this SDK from the OpenAL 1.1
specification.

| Header | Contents |
| --- | --- |
| `al.h` | The core interface: the listener, sources, buffers and state. |
| `alc.h` | Devices, contexts and capture. Capture is in 10.5 and later. |
| `alut.h` | The utility functions of Mac OS X: `alutInit`, `alutExit` and the WAV loaders. |
| `MacOSX_OALExtensions.h` | The Mac OS X extensions of 10.5 and later (`alBufferDataStatic` and the mixer settings). |

The prototypes follow OpenAL 1.1. Mac OS X 10.4 implements OpenAL 1.0,
where some functions have other return types (for example,
`alcCloseDevice` returns no value). The calling convention is the same,
but do not use those return values on 10.4. The `alut` WAV loaders
of Mac OS X do not have the `loop` argument of other implementations.
The headers do not declare `alSetInteger` and `alSetDouble`, which are
not part of the published interface.

## OpenDirectory

`OpenDirectory.framework` (10.6 and 10.7) and the framework in it,
`CFOpenDirectory.framework`, have the public headers of the Darwin
projects OpenDirectory-57.1 (10.6, in `Versions/A/Headers.10.6`) and
OpenDirectory-144 (10.7, in `Versions/A/Headers`). The public headers
are those that `OpenDirectory.xcodeproj` marks as Public. The files are
not changed, except `CFOpenDirectoryConstants.h` of 10.7.

The OpenDirectory-144 build copies `CFOpenDirectoryConstants.h` from
another project, which is not in the Darwin sources.
`tools/install-libheaders.py opendirectory` makes it from the types,
errors and constants headers of OpenDirectory-57.1, with a notice. It
adds the declarations of the constants that 10.7 adds: the exported
`kOD` names of 10.7 that `exports/10.7/declared` has and that the other
10.7 headers do not declare.

Programs include `<OpenDirectory/OpenDirectory.h>`. `build-sysroot.sh`
puts `CFOpenDirectory.framework` in
`OpenDirectory.framework/Versions/A/Frameworks`, as on Mac OS X.

## CoreFoundation and Security of 10.6 and 10.7

`CoreFoundation.framework` of 10.6 and 10.7 has the public headers of
the Darwin projects CF-550.43 (10.6, in `Versions/A/Headers.10.6`) and
CF-635.21 (10.7, in `Versions/A/Headers`). `Versions/A/Headers.10.5`
is a link to the headers of 10.0 to 10.5 (CF-368.28). The open source
CF build does not have all the public headers and declarations of
Mac OS X. `tools/install-libheaders.py corefoundation` adds them:

- The headers `CFAttributedString.h`, `CFFileDescriptor.h`,
  `CFNotificationCenter.h` and `CFStringTokenizer.h` of
  `headers/own-frameworks`, and `CFURLEnumerator.h` and (10.7)
  `CFFileSecurity.h` of `headers/own-cf`. These are our own headers.
- The includes of these headers and of `CFMachPort.h` in
  `CoreFoundation.h`.
- The include of `CarbonCore/MacTypes.h` in `CFBase.h`, for the Mac
  types (for example `ItemCount`) that other frameworks use.
- `CFPreferencesAppValueIsForced`, `CFURLCreateFromFSRef` and
  `CFURLGetFSRef`.

Each changed file has a notice. The `CFBase.h` of CF-550 and later has
the LP64 types, so `tools/lp64-headers.py` does not change it.

`Security.framework` of 10.6 and 10.7 has the public headers of the
libsecurity projects of Security-36910 (10.6) and Security-55010 (10.7),
in the same folders. The public headers are those that
`Security.xcodeproj` marks as Public. Each header comes from the `lib`
folder of the first project in `SECURITIES` that has it. The changes
are:

- 10.7: the transform headers come from Security-55179.1 (10.7.4). The
  deprecations of 10.8 are removed.
- 10.6: `SecItem.h` gets the item classes other than
  `kSecClassInternetPassword`, and `SecCode.h` gets
  `kSecGuestAttributeHash`, `kSecCodeInfoSource`, `kSecCodeInfoUnique`
  and `kSecCodeSignerFlags`. `SecCodeHost.h` does not include the
  private header `System/sys/codesign.h`.

Each changed file has a notice. The code signing headers are not in
`Security.h`. Programs include `<Security/CodeSigning.h>`.

## OpenCL, IOSurface and CGLDevice.h

`OpenCL.framework` (10.6 to 10.8) has the OpenCL 1.0 headers on 10.6,
the OpenCL 1.1 headers on 10.7 and the OpenCL 1.2 headers on 10.8. The
headers of 10.8 are in `frameworks/OpenCL.framework/Versions/A/Headers`,
the headers of 10.6 and 10.7 in `Versions/A/Headers.10.6` and
`Versions/A/Headers.10.7` (see Ruby for this rule).

`tools/install-libheaders.py opencl` installs the Khronos files from the
snapshots of the OpenCL 1.0, 1.1 and 1.2 headers in
https://github.com/KhronosGroup/OpenCL-Headers. The files are not
changed. `cl.h`, `cl_gl.h` and `opencl.h` come from the snapshot of
the version. On 10.6, `cl_ext.h` and `cl_platform.h` come from the 1.1
snapshot, because only the 1.1 `cl_ext.h` has the Mac OS X
extensions of 10.6 (`clSetMemObjectDestructorAPPLE` and the logging
functions).

These files are our own, written from the OpenCL documentation of Mac
OS X:

- `cl_gl_ext.h`: the `cl_APPLE_gl_sharing` extension
  (`CL_CONTEXT_PROPERTY_USE_CGL_SHAREGROUP_APPLE`,
  `clGetGLContextInfoAPPLE`), and on 10.7 `clCreateEventFromGLsyncKHR`,
  `clCreateImageFromIOSurface2DAPPLE` and `clSetKernelArgByNameAPPLE`
  (Mac OS X declares the last one in `cl_ext.h`, which is the Khronos
  file here).
- `gcl.h` (10.7 and 10.8): the Grand Central Dispatch interface of OpenCL
  (`gcl_create_dispatch_queue`, `gcl_malloc`, `gcl_create_image`,
  `gcl_get_supported_image_formats` and the other documented functions).
- `gcl_priv.h` (10.7 and 10.8): the functions that only the code that Xcode makes
  from `.cl` files calls (`gclExecKernelAPPLE` and others), as in Mac
  OS X.
- `IOSurface.framework` (`IOSurface.h`, `IOSurfaceAPI.h`,
  `IOSurfaceBase.h`): the IOSurface interface of 10.6, and the use
  count and XPC functions of 10.7 in `MAC_OS_X_VERSION_MAX_ALLOWED >=
  1070` blocks.
- `OpenGL.framework/Headers/CGLDevice.h`: `CGLGetShareGroup` (10.6).

## Python

`Python.framework` has the headers of each Python version of the
release: Python 2.3 (10.3 and later), 2.5 (10.5), 2.6 (10.6) and 2.7
(10.7). They are in
`frameworks/Python.framework/Versions/VERSION/Headers`. `build-sysroot.sh`
copies the headers of each version into the versions that the release
has, and the `Headers` link of the framework selects
`Versions/Current`, as on Mac OS X. `tools/parity.py` measures the
latest version of the release.

`tools/install-libheaders.py python` makes the headers from the Darwin
projects python-16 (Python 2.3.5), python-30 (2.5.1), python-44 (2.6.1)
and python-57 (2.7.1):

1. It unpacks the Python tarball of the project and applies the ed
   scripts of the project to the headers (`pymactoolbox.h.ed`,
   `py_curses.h.ed`) and to `pyconfig.h.in` (`pyconfig.h.in.ed`).
2. It runs the configure script of Python 2.7.1 against the sysroot of
   the release, for Intel. The configure scripts of 2.5 and 2.6 cannot
   run their tests for another system. The script answers the tests
   that need a Mac with the values of Mac OS X (for example
   `ac_cv_have_long_long_format=yes`).
3. It writes `pyconfig.h` from `pyconfig.h.in` of the version with
   these values, and applies `pyconfig.ed` of the project.
   `pyconfig.ed` makes the sizes depend on `__LP64__`, thus one
   `pyconfig.h` is good for all processors. `_DARWIN_C_SOURCE` is
   defined, as `configure.in.ed` of the project does.
   Python 2.3 has only 32-bit processors, and its `pyconfig.ed`
   selects the byte order with `__BIG_ENDIAN__`. The script also sets
   the names of the 2.3 template that 2.7 does not test
   (`HAVE_LIMITS_H`, `WITH_UNIVERSAL_NEWLINES` and others).

Programs include `<Python/Python.h>` and link with `-framework Python`.

## Ruby

`Ruby.framework` has the headers of Ruby 1.8: Ruby 1.8.6 in 10.5 and
Ruby 1.8.7 in 10.6 and 10.7. All three releases have one framework
version, `1.8`, but the headers are not the same. The headers of 10.7
are in `frameworks/Ruby.framework/Versions/1.8/Headers`. The headers of
an older release R are in `Versions/1.8/Headers.R`. A release takes the
first `Headers.R` that is not older than it, and else `Headers`.
`build-sysroot.sh` and `tools/parity.py` use the same rule.

`tools/install-libheaders.py ruby` makes the headers from the Darwin
projects ruby-67.6 (Ruby 1.8.6-p287, 10.5), ruby-75.3 (1.8.7-p174,
10.6) and ruby-79 (1.8.7-p249, 10.7):

1. It copies the `ruby` folder of the project. This folder has the
   patches of the project and `dtrace.h`.
   For 10.6 and 10.7, it applies the patches of `headers/patches/ruby`.
   They add the thread switch hooks of Ruby 1.8.6
   (`rb_add_threadswitch_hook`), which these releases export and
   declare.
2. It runs the configure script of the project against the sysroot of
   the release, with the options of the Makefile of the project. The
   script answers the tests that need a Mac with the values of Mac OS
   X: the stack grows down, and the binaries are not ELF.
3. It applies `fix_config.ed` of the project to `config.h`. The sizes
   of `long`, `void *` and `time_t` then depend on `__LP64__`, thus one
   `config.h` is good for all processors.
4. It writes `dlconfig.h` as `ext/dl/extconf.rb` does. The project
   builds for several processors, thus the preprocessor tests of
   `extconf.rb` fail, and only the default types are set.
5. It installs the headers that the project installs: the headers of
   the top folder, `config.h`, `digest.h`, `dl.h` and `dlconfig.h`.

Programs include `<Ruby/ruby.h>` and link with `-framework Ruby`.
Extensions give `-I` with the `Headers` folder, because `dl.h` includes
`<ruby.h>`.

## Tcl and Tk

Tcl.framework and Tk.framework have the headers of each Tcl and Tk
version, in `frameworks/NAME.framework/Versions/VERSION/Headers`. As for
Python, `build-sysroot.sh` copies them into the versions that the
release has, and the `Headers` link selects `Versions/Current`:

| Version | Releases | Source |
| --- | --- | --- |
| 8.4 | 10.3 to 10.7 (current version of 10.3 to 10.5) | Tcl and Tk 8.4.7 of the Darwin project tcl-64 (Mac OS X 10.5), with `tcl.diff` and `tk.diff` of the project (`tools/install-libheaders.py tcl84`) |
| 8.5 | 10.6 and 10.7 (current version) | Tcl and Tk 8.5.9 of the Darwin project tcl-95 (Mac OS X 10.7), without change (`tools/install-libheaders.py tcl`). Mac OS X 10.6 has 8.5.7; the SDK uses 8.5.9 for both. |

Mac OS X 10.3 has Tcl 8.4 and no Tk. The scripts install the headers
that the Makefiles of the tcl project install:

| Header | Contents |
| --- | --- |
| `tcl.h`, `tclDecls.h`, `tclPlatDecls.h` | The Tcl interface. 8.4 also has `tclArch.h` (from `tcl.diff`), 8.5 has `tclTomMath.h` and `tclTomMathDecls.h`. |
| `tk.h`, `tkDecls.h`, `tkPlatDecls.h` | The Tk interface. |
| `X11/*.h`, `tkIntXlibDecls.h` | The Xlib subset that Tk for Mac OS X uses. |
| `tkMacOSX.h` | The Aqua interface of Tk: the embedding callback types and the `MAC_OSX_TK` functions of `tkPlatDecls.h`. For 8.4, written for this SDK (see below). For 8.5, the file of the Tk sources. |
| `tcl-private/*.h`, `tk-private/*.h` | The private headers of Tcl and Tk (`tclInt.h`, `tkInt.h` and others), for extensions. Apple's SDK has them in the same folders. |

The headers include each other by their short names (`<tcl.h>`,
`<X11/Xlib.h>`). Thus a program gives `-I` options for the two Headers
folders, as on Mac OS X. A program that uses Tk also defines
`MAC_OSX_TK`. `tkMacOSX.h` defines `MAC_OSX_TK` when it is not defined.
The two Mac OS X functions of `tclPlatDecls.h`
(`Tcl_MacOSXOpenBundleResources` and
`Tcl_MacOSXOpenVersionedBundleResources`) need `MAC_OSX_TCL`.

As on Mac OS X, the sysroot also has links in `usr/include` to the public
Tcl and Tk headers (`tcl.h`, `tclDecls.h`, `tclPlatDecls.h`, `tk.h`,
`tkDecls.h`, `tkPlatDecls.h` and `tkIntXlibDecls.h`). `build-sysroot.sh`
makes the links only for a release that has the framework.

The `tkMacOSX.h` of the Tk 8.4.7 sources includes the private header
`tkInt.h`. Thus the SDK has its own `tkMacOSX.h` for 8.4. It includes
`<Carbon/Carbon.h>` and `tk.h`, declares `TkWindow` as an incomplete
type (when `tkInt.h` is not included), and defines the five
`Tk_MacOSXEmbed...Proc` types. Then it includes `tkPlatDecls.h`.
A program that includes `tk.h` and `Carbon.h` must define `MAC_OSX_TK`
or include `tkMacOSX.h` first. If not, the X11 `Cursor` type of `tk.h`
and the QuickDraw `Cursor` type have the same name.

The `tkMacOSX.h` of Tk 8.5 uses the type `TkRegion` of `tkInt.h`. A
program includes `tk-private/tkInt.h` first, or declares
`typedef struct TkRegion_ *TkRegion;`, as in Apple's SDK.

The private headers need the values that `tclConfig.sh` and
`tkConfig.sh` give to extensions (for example `HAVE_UNISTD_H` and
`HAVE_LIMITS_H`) and `-I` options for the private folders.

## CoreMIDI

`frameworks/CoreMIDI.framework/Headers` holds the CoreMIDI headers. They
were written for this SDK from the published CoreMIDI documentation.

| Header | Contents |
| --- | --- |
| `CoreMIDI.h` | The umbrella header. |
| `MIDIServices.h` | Clients, ports, devices, entities, endpoints, properties, and sending and receiving packets. |
| `MIDISetup.h` | The MIDI setup: devices, external devices and serial ports. |
| `MIDIThruConnection.h` | Play-through connections (10.2 and later). |

Each name has the availability of the first release that exports it.
`MIDIPacket` and `MIDIPacketList` have an alignment of 4. On Intel,
`MIDIPacketNext` puts each packet on a 4-byte boundary. `MIDIDriver.h`
(the driver plug-in interface) is in CoreMIDI, where Mac OS X 10.6 put
it. `CoreMIDIServer/MIDIDriver.h` includes it. It does not declare
the `MIDIConfig` and `MIDIDeviceDB` functions, which are not part of the
published interface.

## CoreAudio

`frameworks/CoreAudio.framework/Headers` holds the CoreAudio headers.
They were written for this SDK from the published Core Audio
documentation.

| Header | Contents |
| --- | --- |
| `CoreAudio.h` | The umbrella header. |
| `CoreAudioTypes.h` | The data types: `AudioStreamBasicDescription`, `AudioBufferList`, `AudioTimeStamp`, `SMPTETime`, the format IDs and flags, and the channel layouts. |
| `HostTime.h` | The host time functions. |
| `AudioHardware.h` | The HAL: the system object, devices, streams, IOProcs and their properties. The `AudioObject` functions are in 10.4 and later. |

Each function has the availability of the first release that exports
it. The SDK does not have `AudioHardwarePlugIn.h` (the interface of HAL
plug-ins), and the headers do not declare its functions.

## AudioUnit

`frameworks/AudioUnit.framework/Headers` holds the AudioUnit headers.
They were written for this SDK from the published Audio Unit
documentation.

| Header | Contents |
| --- | --- |
| `AudioUnit.h` | The umbrella header. |
| `AUComponent.h` | The Audio Unit component interface: types, render flags, parameters and the `AudioUnit` functions. |
| `AudioOutputUnit.h` | The output unit start and stop functions. |
| `MusicDevice.h` | The music device functions: MIDI events, SysEx and notes. |
| `AudioUnitProperties.h` | The general property IDs and their data types. |
| `AudioCodec.h` | The audio codec component interface. |
| `AudioUnitCarbonView.h` | The Carbon view component: `AudioUnitCarbonViewCreate` and its event listener. `AudioUnit.h` does not include it, because it needs Carbon. |

Each function has the availability of the first release that exports
it. The SDK does not have the version 1 interface. The headers do not
declare the properties of the individual Apple units.

## AudioToolbox

`frameworks/AudioToolbox.framework/Headers` holds the AudioToolbox
headers. They were written for this SDK from the published Audio Toolbox
documentation.

| Header | Contents |
| --- | --- |
| `AudioToolbox.h` | The umbrella header, `CAShow` and the sound bank name functions. |
| `AUGraph.h` | The audio unit graph: nodes, connections and input callbacks. |
| `AudioConverter.h` | The audio converter. |
| `AudioFile.h` | The audio file functions, markers, regions and the global information. |
| `AudioFileStream.h` | The audio file stream parser (10.5 and later). |
| `AudioFormat.h` | The audio format and channel layout information (10.3 and later). |
| `AudioQueue.h` | The audio queue (10.5 and later). |
| `AudioServices.h` | The System Sound Services and the Audio Hardware Services (10.5 and later). |
| `AudioUnitUtilities.h` | The parameter and event listeners of audio units. |
| `AUMIDIController.h` | The MIDI controller of audio units. |
| `CoreAudioClock.h` | The Core Audio clock (10.4 and later). |
| `DefaultAudioOutput.h` | Open the default and the system sound output units. |
| `ExtendedAudioFile.h` | The extended audio file (10.4 and later). |
| `MusicPlayer.h` | The music player, sequences, tracks, events and event iterators. |

Each function has the availability of the first release that exports
it. `AudioQueue.h` has the dispatch queue functions of 10.6 (with
blocks) and the processing taps of 10.7. `AudioFileComponent.h` has the
interface of audio file plug-ins. The SDK does not have `CAFFile.h`. The headers do not declare the render
notification functions of the version 1 Audio Unit interface.

## Core Video, Core Image and Core Animation (QuartzCore)

`frameworks/QuartzCore.framework/Headers` holds the Core Video headers
of Mac OS X 10.4, the Core Image headers of 10.4 and 10.5 and the Core
Animation headers of 10.5. They were written for this SDK from the
published documentation.

| Header | Contents |
| --- | --- |
| `QuartzCore.h` | The umbrella header. It includes `CoreVideo.h`, `CABase.h` and `CATransform3D.h`, and in Objective-C `CoreImage.h` and `CoreAnimation.h`. |
| `CoreVideo.h` | The umbrella header of Core Video. |
| `CVBase.h`, `CVReturn.h` | Times, time stamps, option flags and the result codes. |
| `CVHostTime.h` | The host clock. |
| `CVBuffer.h`, `CVImageBuffer.h` | Buffers, image buffers and their attachments. |
| `CVPixelBuffer.h`, `CVPixelBufferPool.h` | Pixel buffers, the pixel formats and pools of pixel buffers. |
| `CVPixelBufferIOSurface.h` | The pixel buffers that an IOSurface backs (10.6 and later). If the sysroot has no IOSurface framework, `IOSurfaceRef` is an incomplete struct pointer. |
| `CVPixelFormatDescription.h` | The descriptions of the pixel formats. |
| `CVOpenGLBuffer.h`, `CVOpenGLBufferPool.h` | OpenGL pixel buffers and their pools. |
| `CVOpenGLTexture.h`, `CVOpenGLTextureCache.h` | OpenGL textures and texture caches. |
| `CVDisplayLink.h` | Display links. |
| `CoreImage.h` | The umbrella header of Core Image (Objective-C): `CIImage.h`, `CIContext.h`, `CIFilter.h`, `CIColor.h`, `CIVector.h`, `CIKernel.h`, `CISampler.h`, `CIFilterShape.h`, `CIImageAccumulator.h`, `CIImageProvider.h`, `CIPlugIn.h`, `CIPlugInInterface.h`, and for 10.5 `CIFilterGenerator.h` and `CIRAWFilter.h`. |
| `CoreAnimation.h` | The umbrella header of Core Animation (10.5, Objective-C): `CABase.h`, `CATransform3D.h`, `CAMediaTiming.h`, `CAMediaTimingFunction.h`, `CALayer.h`, `CAAnimation.h`, `CAConstraintLayoutManager.h`, `CAOpenGLLayer.h`, `CAScrollLayer.h`, `CATextLayer.h`, `CATiledLayer.h`, `CATransaction.h` and `CARenderer.h`. |

In Mac OS X 10.5, Core Video is a framework of its own. Each header of
`frameworks/CoreVideo.framework/Headers` includes the header of the
same name in QuartzCore, so that `<CoreVideo/CoreVideo.h>` works for
10.5.

The Core Animation headers use accessor methods, not `@property`, so
that they compile in each Objective-C mode. The instance variables of
`CIImage`, `CIFilter`, `CIContext`, `CIColor`, `CIVector` and the Core
Animation classes follow the published headers, except where the
instance sizes of a 10.5 system differ: there the class has reserved
words in place of its instance variables.

The Core Image headers also declare some interfaces of 10.8 to 10.13,
each in a `MAC_OS_X_VERSION_MAX_ALLOWED` block. Thus only the macOS 11
sysroot has them:

- `CIImage`: `properties`, the clamp, filter, composite and orientation
  methods, `imageWithMTLTexture:options:` (10.11) and the
  `CGImagePropertyOrientation` methods (10.13).
- `CIContext`: `context`, `contextWithOptions:`, the Metal contexts and
  the renders to Metal textures and pixel buffers (10.11).
- `CIDetector`: `featuresInImage:options:`, the face options and the
  rectangle, QR code and text detectors.
- `CIFeature`: the tracking, smile and closed eye data of faces, and
  `CIRectangleFeature`, `CIQRCodeFeature` and `CITextFeature`.

For 10.9 and later, `CGGeometry.h` declares `CGVector` and
`CGVectorMake`. For 10.12 and later, `CGImageProperties.h` declares
`CGImagePropertyOrientation`.

## QTKit

`frameworks/QTKit.framework/Headers` holds the QTKit headers: the
Objective-C interface of QuickTime 7, on Mac OS X 10.4 with QuickTime 7
and on 10.5. They were written for this SDK from the published QTKit
documentation. `QTKit.h` includes `QTTime.h`, `QTTimeRange.h`,
`QTUtilities.h`, `QTDataReference.h`, `QTMedia.h`, `QTTrack.h`,
`QTMovie.h` and `QTMovieView.h`, and for 10.5 `QTError.h`,
`QTMovieLayer.h` and the capture headers (`QTCaptureSession.h`,
`QTCaptureDevice.h` and the other `QTCapture*.h`, `QTFormatDescription.h`,
`QTSampleBuffer.h` and `QTCompressionOptions.h`). The names that only
QTKit of 10.5 exports are in blocks
`#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050`.

QTKit of 10.6 adds media types and movie attributes. QTKit of 10.7 adds
the metadata items (`QTMetadataItem.h`) and the export sessions
(`QTExportOptions.h` and `QTExportSession.h`). These names are in
blocks of 1060 and 1070. The instance sizes of the 10.7 classes were not
measured: do not make subclasses of them.

The QTKit classes hold an array `_retro_<class>_reserved` in place of
their instance variables. Its size gives each class the instance size
of the class on 10.4 and 10.5 systems.

## QuickTime

`frameworks/QuickTime.framework/Headers` holds the QuickTime headers.
`tools/gen-carbon.py` makes them from `headers/carbon/QuickTime`, as it
makes the Carbon headers (refer to [carbon.md](carbon.md)). The definitions
come from `defs/QuickTime.yaml` of clang-retro/mac-sdk, which was
written from Inside Macintosh: QuickTime and Inside Macintosh: QuickTime
Components.

| Header | Contents |
| --- | --- |
| `QuickTime.h` | The umbrella header. |
| `ImageCompression.h` | The Image Compression Manager, matrices and the codec types. |
| `Movies.h` | The Movie Toolbox, time bases, callbacks and the movie controller. |
| `QuickTimeComponents.h` | Clock components, the sequence grabber, video digitizers, the standard compression dialog, movie import and export, and preview components. |
| `MediaHandlers.h` | The media handler component interface. |
| `ImageCodec.h` | The codec capabilities and the compress and decompress parameters. |
| `QuickTimeMusic.h` | The QuickTime Music Architecture: music components, the note allocator, the tune player and QuickTime MIDI. |
| `QuickTimeStreaming.h` | QuickTime Streaming: presentations, streams, stream buffers, sourcers, RTP media packetizers, packet builders and reassemblers. |
| `QuickTimeVR.h` | The QuickTime VR Manager: panoramas, object movies, nodes, hot spots, views and the intercept procedures. |

The headers include `CoreServices.h` and `ApplicationServices.h`. They
include `Carbon.h` if they use a name of the Carbon frameworks. Each
function has the availability of the first release that exports it.

The files that end in `.own.yaml` add the interface of QuickTime 3 to 7
that the import does not give. They were written for this SDK from the
published QuickTime API reference.

- `Movies.h` has the movie storage functions, the movie, track and
  process properties, the audio and visual contexts, the audio
  extraction, the idle manager, atom containers, data references,
  sprites, tweens, the sample tables of QuickTime 7, the movie
  controller additions, `HIMovieView` and
  the effects functions.
- `ImageCompression.h` has the compression and decompression sessions
  of QuickTime 7, encoded frames, multipass storage, the image sequence
  functions of QuickTime 3 to 6 and the codec types. It includes
  `<QuartzCore/CoreVideo.h>` if the release has it. For 10.0 to 10.3 it
  declares the opaque Core Video types only.
- `ImageCodec.h` has the compressor side of the compression sessions,
  the image transcoders, the image codec component calls (base codecs,
  sub codecs, compressors and effects) and their callbacks. The sub
  codec and effect parameter blocks are incomplete types.
- `QuickTimeComponents.h` has graphics importers and exporters, data
  handlers, clocks, movie import and export, text export, the XML
  parser, the timecode media handler (with the 64-bit frame number
  functions of 10.5), tween and video output
  components, and the additions to the sequence grabber, video
  digitizers (with the video bottleneck callbacks), the standard
  compression component (with the audio buffer functions of 10.5)
  and the data codec components. `Movies.h` has the audio context
  inserts of 10.5.
- `QuickTimeVR.h` has all of the QuickTime VR Manager. It comes from
  `QuickTimeVR.own.yaml` only.
- `MediaHandlers.h` adds the media handler calls of QuickTime 3 to 7
  and the wired action call.
- `QuickTimeMusic.h` and `QuickTimeStreaming.h` come from
  `QuickTimeMusic.own.yaml` and `QuickTimeStreaming.own.yaml` only.
  The streaming parameter blocks (`QTSStreamBuffer`, `QTSMediaParams`
  and the others) are incomplete types: a program can use pointers to
  them, but not their fields. `QuickTimeStreaming.h` also has the
  statistics helpers, the streaming preferences and the settings panel
  filter callback.

The headers do not yet have the stream handler internals, the
Instrument and MusicExport calls and the private interfaces. `XMLDoc` is an
opaque type: the headers do not give the fields of the parsed document.

## Other frameworks

These headers were written for this SDK from the published
documentation. Each name has the availability of the first release
that exports it.

| Framework | Headers | Contents |
| --- | --- | --- |
| AGL (10.0 and later) | `agl.h`, `aglRenderers.h`, `glm.h` | The Carbon interface to OpenGL: pixel formats, contexts, drawables, renderer information and the renderer IDs. `glm.h` has the OpenGL memory manager. `aglContext.h`, `aglMacro.h` and the driver headers are not there yet. |
| DVComponentGlue (10.0 and later) | `IsochronousDataHandler.h`, `DeviceControl.h` | The DV components of QuickTime: the Isochronous Data Handler (device lists, reads, writes and notifications) and the AV/C transactions of Device Control. |
| AddressBook (10.2 and later) | `AddressBook.h`, `AddressBookUI.h` and the `AB*.h` headers | The C interface (`ABAddressBookC.h`) and the Objective-C classes: the address book, records, people, groups, multi-values, search elements, the people picker and the action plug-ins. The `kAB*` constants are `NSString *` in Objective-C and `CFStringRef` in C. |
| DVDPlayback (10.3 and later) | `DVDPlayback.h` | DVD playback: the player, the media, navigation, audio, subpictures and events. |
| CoreMIDIServer (10.0 and later) | `CoreMIDIServer.h`, `MIDIDriver.h` | The driver plug-in interface. `MIDIDriver.h` includes `<CoreMIDI/MIDIDriver.h>`, which has the declarations (Mac OS X 10.6 moved the header to CoreMIDI). The `kMIDIDriverTypeID` and `kMIDIDriverInterfaceID` UUIDs are not there yet. |
| DiscRecording, DiscRecordingUI (10.2 and later) | `DiscRecording.h`, `DiscRecordingEngine.h`, `DiscRecordingContent.h`, `DiscRecordingUI.h` and the `DR*.h` headers | The C and Objective-C interfaces: devices, burns, erases, tracks, the file system content objects, CD-Text, and the burn and erase panels. All headers are in `DiscRecording`, as in 10.5. |
| IOBluetooth, IOBluetoothUI (10.2 and later) | `IOBluetooth.h`, `Bluetooth.h`, `OBEX.h`, the `objc/` headers and `IOBluetoothUI.h` | The Bluetooth types and assigned numbers, the C interface, the device, inquiry, L2CAP, RFCOMM, SDP and OBEX classes, and the device selector, pairing, service browser and object push panels, and the passkey view of 10.7. |
| PreferencePanes (10.1 and later) | `PreferencePanes.h`, `NSPreferencePane.h` | The `NSPreferencePane` class. |
| WebKit (10.3 and later) | `WebKit.h`, `DOM.h`, `CarbonUtils.h`, `HIWebView.h` and the `Web*.h` and `DOM*.h` headers | `WebView`, `WebFrame`, `WebFrameView`, `WebDataSource`, `WebPreferences`, the history and back-forward list, downloads, the UI, frame load, resource load, policy and editing delegates, plug-ins, `WebScriptObject` and the error codes. The DOM classes (Core, HTML, Range, CSS, style sheets, events, traversal and views) are for 10.4 and later. On 10.4 a DOM method with more than one argument has unnamed arguments (`insertBefore::`); the named forms are for 10.5. |
| Quartz (10.4 and later) | `Quartz.h`, and `PDFKit.h` and `QuartzComposer.h` in `Quartz.framework/Frameworks` | PDF Kit: `PDFDocument`, `PDFPage`, `PDFView`, `PDFSelection`, `PDFOutline`, `PDFDestination`, `PDFBorder`, the annotations and the actions (`PDFThumbnailView` and the form widgets of 10.5). Quartz Composer: `QCView`, `QCRenderer`, `QCPatchController`, and from 10.5 `QCComposition`, `QCCompositionRepository`, the picker and parameter views and `QCPlugIn`. Image Kit (10.5): the image browser, image view, edit panel, picture taker, slideshow and filter browser, and `ImageKitDeprecated.h`. From 10.6: `IKImageBrowserCell`, `IKCameraDeviceView`, `IKDeviceBrowserView` and `IKScannerDeviceView`. Quick Look UI: `QLPreviewPanel` (10.6) and `QLPreviewView` (10.7). Quartz Filters and `QCCompositionLayer` (10.5). Include `<Quartz/Quartz.h>`. The classes of 10.6 and 10.7 have reserved instance variables: do not make a subclass of them on i386. |
| CoreData (10.4 and later) | `CoreData.h` and the `NS*.h` headers | The managed objects, contexts, models, entity and property descriptions, fetch requests, the persistent store coordinator, the store types, options and notifications, and the error codes. The atomic stores and the migration classes are for 10.5. |
| SyncServices (10.4 and later) | `SyncServices.h`, `ISync*.h`, `SyncServicesErrors.h` | `ISyncManager`, `ISyncClient`, `ISyncSession`, `ISyncChange`, `ISyncRecordSnapshot`, the filters, the exceptions and the client types. Mac OS X 10.5 adds `ISyncSessionDriver` and its data source and delegate methods, `ISyncRecordReference`, the `ISyncUIHelper` and `ISyncConflictPropertyType` protocols and the error codes. These names are not there because they are private: the names of the entities, attributes, relationships and enumeration values of the Apple schemas (`ISyncEntity_*`, `ISyncAttribute_*`, `ISyncRelationship_*`, `ISyncEnumValue_*`), the keys of the schema and client description files, the sync plan, conflict, truth pusher and airbag keys, the `ISD*` engine and the concrete classes. |
| ScreenSaver (10.0 and later) | `ScreenSaver.h`, `ScreenSaverView.h`, `ScreenSaverDefaults.h` | `ScreenSaverView`, `ScreenSaverDefaults` and the inline functions `SSRandomIntBetween`, `SSRandomFloatBetween`, `SSRandomPointForSizeWithinRect` and `SSCenteredRectInRect`. |
| ExceptionHandling (10.0 and later) | `ExceptionHandling.h`, `NSExceptionHandler.h` | `NSExceptionHandler`, its delegate methods and masks, and `NSExceptionHandlerResume`. |
| JavaFrameEmbedding (10.5) | `JavaFrameView.h` | `JavaFrameView`, a Cocoa view that shows a `java.awt.Frame`. |
| JavaScriptCore (10.4 and later) | `JavaScriptCore.h`, `JavaScript.h` and the `JS*.h` headers | The C interface of the JavaScript engine: contexts, values, objects, classes and strings. From 10.6: the context groups and `JSObjectMakeArray`, `Date`, `Error` and `RegExp`. From 10.7: the JSON functions. |
| Message (10.0 and later) | `Message.h`, `NSMailDelivery.h` | `NSMailDelivery` and the format and protocol names. |
| NetFS (10.6 and later) | `NetFSPlugin.h`, `NetFSUtil.h` | The helper functions of a network file system plug-in (`NetFS_CreateInterface`, `NetFSQueryInterface` and the reference count functions), and `NetFSCFStringtoCString`. |
| InstantMessage (10.4 and later) | `InstantMessage.h`, `IMService.h`, `IMAVManager.h`, `IMAVControl.h` | `IMService`, the status values, notifications and keys, `IMAVManager` with the video data source methods (10.5), and the controls of the iChat Theater control bar (10.6). |
| RubyCocoa (10.5 and later) | `RubyCocoa.h`, `RBRuntime.h`, `RBObject.h` | The functions that start Ruby in an application or a bundle, the `RubyCocoa` class and the `RBObject` proxy of a Ruby object. |
| ServerNotification (10.6 and later) | `ServerNotification.h`, `NSServerNotificationCenter.h` | `NSServerNotificationCenter`, the notification center of a Mac OS X Server notification server. |
| XgridFoundation (10.4 and later) | `XgridFoundation.h` and the `XG*.h` headers | Connections, authenticators, the controller, grids and jobs, action monitors, files and downloads, and the job specification keys. |
| Automator (10.4 and later) | `Automator.h`, `AM*.h`, `AutomatorErrors.h` | `AMAction`, `AMBundleAction`, `AMAppleScriptAction`, and from 10.5 `AMShellScriptAction`, `AMWorkflow`, `AMWorkflowController` and `AMWorkflowView`. |
| OSAKit (10.4 and later) | `OSAKit.h`, `OSA*.h` | `OSALanguage`, `OSAScript`, `OSAScriptController` and `OSAScriptView`. |
| AppleScriptKit (10.2 and later) | `AppleScriptKit.h`, `ASKPluginObject.h` | `ASKInitialize` and `ASKPluginObject` (10.3). |
| SecurityFoundation (10.3 and later) | `SFAuthorization.h` | `SFAuthorization`, with the `obtainWithRight...` methods of 10.5. |
| SecurityInterface (10.3 and later) | `SFAuthorizationView.h`, `SFCertificatePanel.h`, `SFCertificateTrustPanel.h`, `SFCertificateView.h`, `SFChooseIdentityPanel.h`, `SFKeychainSavePanel.h`, `SFKeychainSettingsPanel.h`, `SFAuthorizationPluginView.h` | The authorization lock view, the certificate panels and view, the identity chooser, the keychain save and settings panels, and the authorization plug-in view of 10.5. Include each header. |
| AppleTalk (10.0 and later) | `AppleTalk.h`, `at_proto.h` | The functions of the AppleTalk library: ADSP sockets, ATP, NBP, PAP, ZIP and the default address and zone. The data types are in `<netat/appletalk.h>`. The ASP (`SP...`) functions are not there yet. |
| DrawSprocket (10.0 and later) | `DrawSprocket.h` | Display contexts, display modes, page flipping, gamma fades and color tables. |
| ForceFeedback (10.3 and later) | `ForceFeedback.h`, `ForceFeedbackConstants.h` | Devices, effects, their parameters and the constants. The UUIDs of the effect types are not there yet. |
| TWAIN (10.2 and later) | `TWAIN.h` | `DSM_Entry` and the basic TWAIN types only. |
| FWAUserLib (10.2 and later) | `AppleFWAudioUserLib.h`, `AppleFWAudioUserClientCommon.h`, `FWAUserLib.h` | The FireWire audio user library: devices, register access and AV/C commands, MIDI and isochronous streams, and virtual devices with their engines, streams and MIDI plugs. In C the header includes `<stdbool.h>` for the `bool` parameters. `FWAUserLib.h` adds the functions of 10.5: audio plugs, MIDI device nubs, plug channels and properties, and the connections to a service or to a local interface. |
| ICADevices (10.3 and later) | `ICADevices.h`, `ICD_CameraCalls.h`, `ICD_ScannerCalls.h` | The interface of Image Capture camera and scanner modules: the callback tables, `ICD_main`, `ICD_ScannerMain` and the connect, disconnect and notification functions. From 10.5: `ICDSendNotification` and the image information of a notification. From 10.7: the band information, `ICDCreateColorSpace` and the logging levels. |
| CoreAudioKit (10.4 and later) | `CoreAudioKit.h`, `AUGenericView.h`, `AUPannerView.h` | `AUGenericView`, and `AUPannerView` (10.5). |
| Collaboration (10.5) | `Collaboration.h`, `CBIdentity.h`, `CBIdentityAuthority.h`, `CBIdentityPicker.h` | Identities, users, groups, the identity authorities and the identity picker. |
| InputMethodKit (10.5) | `InputMethodKit.h`, `IMKServer.h`, `IMKInputController.h`, `IMKCandidates.h` | The input method server, the input controller and its protocols, and the candidate window. |

The classes of IOBluetooth, DiscRecording, CoreAudioKit and
Collaboration hold an array `_retro_<class>_reserved` in place of their
instance variables. Its size gives each class the instance size of the
class on 10.4 and 10.5 systems. The Input Method Kit classes
declare one private instance variable, so an input method can subclass
`IMKInputController`.
Each SecurityInterface class holds an array `_retro_<class>_reserved`
in place of its instance variables. Its size gives the class the
instance size of the class on 10.4 and 10.5 systems.

`headers/patches/frameworks` adds the functions of 10.5 to the Darwin
headers of PCSC (`winscard.h`, with `SCardUnload` in
`PCSC-winscard.h.releases-10.5.patch`), DiskArbitration (`DADisk.h`),
DirectoryService (`DirServicesUtils.h`, and `DirServices.h` in
`DirectoryService-releases-10.5.patch`) and IOKit (`IODataQueueClient.h`
and `pwr_mgt/IOPMLib.h`).
`SystemConfiguration-releases-10.6.patch` adds the dispatch queue
functions and `kSCNetworkInterfaceTypeIPSec` of 10.6, and gives
`SCError` a prototype from 10.6.
`IOKit-versions-10.7-graphics.patch` adds `IOFBSetVirtualBounds` (10.7).
`DiskArbitration-releases-10.7.patch` adds `DASessionSetDispatchQueue`
(10.7).

## The C library and kernel headers of 10.6

The 10.6 sysroot gets the C library, kernel and Mach headers of Mac OS X
10.6. `install-headers.py` installs them into `include-10.6/`, and
`build-sysroot.sh` copies this folder over `include/` for 10.6. The
folder has:

- The headers of `headers/darwin-10.6.manifest`, from Libc-594.1.4,
  xnu-1456.1.26, Libm-315, Libinfo-330 and launchd-328 (the versions of
  Mac OS X 10.6.0), and `<dispatch/*.h>` from libdispatch-84.5. The
  transform `xnu106` removes the kernel-only blocks, as the xnu build
  does. The transform `libc106` removes the `//Begin-Libc` blocks and
  the `UNIFDEF_` blocks, as the Libc build does for Mac OS X.
- The MIG headers of `headers/mig-10.6.list`, from the `.defs` files
  of xnu-1456.1.26 (with `mach/x86_64/task.h` and
  `mach/x86_64/thread_act.h`).
- `libproc.h`, `spawn.h`, `sys/spawn.h`, `sys/proc_info.h` and
  `vproc.h` from the same projects, `libunwind.h` from libunwind-30,
  and `notify.h` and `notify_keys.h` from Libnotify-80 (with
  `notify_register_dispatch`).
- Our own `Block.h`, `Availability.h`, `AvailabilityInternal.h`,
  `cache.h` and `cache_callbacks.h` (`headers/own-10.6/`). They have no
  Apple text. The two libcache headers are written from the cache(3)
  and cache_callbacks(3) documentation.
- The patches of `headers/patches-10.6/` (the RPC prototypes and the
  `bool` type of `yp_prot.h`, as for 10.4 and 10.5).
- The OpenSSL 0.9.8 headers (`openssl/`): 0.9.8l from OpenSSL098-32 for
  10.6, and 0.9.8r from OpenSSL098-35.1 in `include-10.7/` for 10.7.
  They are the headers that the Copy Headers phases of
  `openssl.xcodeproj` install. `opensslconf.h` is the file of the
  project, made for Mac OS X.

The headers of 10.4 and 10.5 that 10.6 does not change stay, except
the headers of `headers/darwin-10.6.removed`: `build-sysroot.sh` removes
them from the 10.6 and 10.7 sysroots (the FIPS and IDEA headers of
OpenSSL 0.9.7). With the
10.6 headers, a deployment target of 10.6 uses the 64-bit inode
(`$INODE64`) and UNIX 2003 symbol names, as on Mac OS X 10.6. Some
headers of xnu-1456 do not compile alone (for example `sys/proc.h`),
as in the 10.6 SDK.

## The 64-bit headers of 10.6

Mac OS X 10.6 has x86_64 libraries for all frameworks. `build-sysroot.sh`
runs `tools/lp64-headers.py` on the 10.6 sysroot. The script changes the
headers for LP64 as follows:

- It uses the LP64 changes of `tools/macos11` (see
  [macos11.md](macos11.md)). `NSInteger` and `NSUInteger` are `long`
  types. `CGFloat` is `double`. `CFIndex` is `signed long`. `GLint` and
  the other OpenGL types are `int` types. The mac68k alignment is
  `#pragma pack(push, 2)`. Display PostScript and the QuickDraw views of
  AppKit are not declared.
- It hides the 32-bit-only APIs. An API is 32-bit only when the i386
  export file of 10.6 has its symbol, but the x86_64 export file does
  not have it. The script puts its one-line declaration (with or
  without `extern`) in `#if !__LP64__`. Examples are the QuickDraw
  ports, Navigation Services, `SysBeep`, the QuickTime C API, AppleTalk
  and the old vDSP names (`fft_zip`, `vadd`), as in Apple's SDK.
- The UPP functions (`NewXxxUPP`, `DisposeXxxUPP` and `InvokeXxxUPP`)
  are not in the x86_64 libraries, because a UPP is the procedure
  pointer itself. On x86_64 they are inline functions.
- `NSMailDelivery.h` declares nothing on x86_64.

All changes keep the i386 headers the same. The Carbon structs have the
x86_64 layout of the 10.6 SDK (refer to [carbon.md](carbon.md)).

## The C library and kernel headers of 10.7

The 10.7 sysroot gets the C library, kernel, Mach and Grand Central
Dispatch headers of Mac OS X 10.7. `install-headers.py` installs them
into `include-10.7/`. `build-sysroot.sh` copies `include-10.6/` and then
`include-10.7/` over `include/` for 10.7. The folder has:

- The headers of `headers/darwin-10.7.manifest`, from Libc-763.11,
  xnu-1699.22.73, Libm-2026, Libinfo-406.17, launchd-392.18 and
  libdispatch-187.5 (the versions of Mac OS X 10.7.0). These are the
  headers of the 10.6 manifest from the 10.7 projects, and the new
  headers `stdint.h`, `dispatch/data.h` and `dispatch/io.h`. The
  transform `xnu107` removes the kernel-only, private and iOS blocks,
  as the xnu build does. The transform `libc107` removes the
  `//Begin-Libc` blocks and the `UNIFDEF_` blocks, as the Libc build
  does for Mac OS X.
- `sys/_symbol_aliasing.h` and `sys/_posix_availability.h`. The xnu
  build makes them with scripts of `bsd/sys`. `install-headers.py` runs
  these scripts with the releases of Mac OS X 10.0 to 10.7 and iOS 2.0
  to 5.0.
- The MIG headers of `headers/mig-10.7.list`, from the `.defs` files of
  xnu-1699.22.73.
- The 10.7 versions of `libproc.h`, `spawn.h`, `sys/spawn.h`,
  `sys/proc_info.h`, `vproc.h`, `libunwind.h`, `notify.h` and
  `notify_keys.h`, and these headers of other projects:
  `CommonCrypto/*.h` from CommonCrypto-55010 (with
  `CommonKeyDerivation.h` and `CommonSymmetricKeywrap.h`), `dns_sd.h`
  from mDNSResponder-320.10 and `mach-o/getsect.h` from cctools-806.
- Our own `Availability.h` and `AvailabilityInternal.h`
  (`headers/own-10.7/`), with `__MAC_10_7` and the iOS versions to 5.0,
  and the XPC headers `xpc/xpc.h`, `xpc/base.h` and
  `xpc/connection.h`. They have no Apple text. The XPC headers are
  written from the published XPC Services documentation; libxpc has no
  Darwin source project for 10.7.
- The patches of `headers/patches-10.7/`: the RPC prototypes, as for
  10.6, and the 10.7 macros of `AvailabilityMacros.h`.

`build-sysroot.sh` removes the headers of `headers/darwin-10.7.removed`
from the 10.7 sysroot: the PowerPC folders of xnu (xnu-1699 has no
PowerPC files), `float.h`, `stdarg.h` and `varargs.h` (the compiler
gives them), `protocols/dumprestore.h`, and the FastCGI headers (10.7
does not have libfcgi).

A declaration of 10.7 (for example `strndup`, `getline` and
`dispatch_io_create`) is a weak import when the deployment target is
earlier than 10.7, as in the 10.7 SDK.

## The APIs that 10.7 removed

The framework headers of the 10.7 sysroot are those of the 10.6
sysroot. `build-sysroot.sh` runs `tools/removed-apis.py` on the 10.7
sysroot before `lp64-headers.py`. An API was removed in 10.7 when a
library of 10.6 exports its symbol (for i386 or x86_64), but no library
of 10.7 exports it. The script removes the one-line declaration of each
removed API, as the 10.7 SDK does not declare it. Examples are the NSL
Manager (`NSLCore.h` and the NSL functions of CommonPanels) and
`IOSpinLock`.

## The C library and kernel headers of 10.8

The 10.8 sysroot gets the C library, kernel, Mach and Grand Central
Dispatch headers of Mac OS X 10.8. `install-headers.py` installs them
into `include-10.8/`. `build-sysroot.sh` copies `include-10.8/` over
the 10.7 headers (after `include-libs-10.7/`) for 10.8. The folder has:

- The headers of `headers/darwin-10.8.manifest`, from Libc-825.40.1,
  xnu-2050.48.11, launchd-442.26.2, libdispatch-228.23,
  libunwind-35.1, CommonCrypto-60027 and objc4-532.2 (the versions of
  Mac OS X 10.8.5, the release of the export lists). These are the
  headers of the 10.7 manifest from the 10.8 projects, and the new
  headers `os/object.h`, `xlocale/_regex.h`,
  `CommonCrypto/CommonCrypto.h`, `net/if_utun_crypto.h`,
  `net/if_utun_crypto_ipsec.h`, the `default_pager` headers and the
  `device` `.defs` files. The transforms `xnu108` and `libc108` do what
  the xnu-2050 and Libc-825 builds do.
- `grp.h` and `pwd.h` of Libc-763 with `getgruuid`, `getgruuid_r`,
  `getpwuuid` and `getpwuuid_r` (`headers/patches-10.8/`). In 10.8 the
  Libinfo project installs these headers, but the Libinfo of 10.8 is not
  open source.
- `sys/_symbol_aliasing.h` and `sys/_posix_availability.h`, made by the
  scripts of xnu-2050 with the releases of Mac OS X 10.0 to 10.8 and
  iOS 2.0 to 6.0.
- The MIG headers of `headers/mig-10.8.list`, from the `.defs` files of
  xnu-2050.48.11. xnu-2050 has no ledger interface.
- Our own `Availability.h` and `AvailabilityInternal.h`
  (`headers/own-10.8/`), with `__MAC_10_8` and the iOS versions to 6.0.
- The 10.7 and 10.8 macros of `AvailabilityMacros.h`
  (`headers/patches-10.8/`). The default of
  `MAC_OS_X_VERSION_MAX_ALLOWED` is 10.8.

`build-sysroot.sh` removes the headers of `headers/darwin-10.8.removed`
from the 10.8 sysroot: the ledger and firewall headers of xnu,
`objc/malloc.h` and `objc/zone.h`, `cups/image.h`, `cups/driver.h`,
`curl/types.h`, Subversion and `tcpd.h`. The Libm of 10.8 is not open
source, so the 10.8 sysroot keeps the Libm-2026 `math.h` and `fenv.h`
of 10.7.

`ConditionalMacros.h` and `MacTypes.h` of CarbonHeaders-18.1 are new
in `/usr/include` of 10.8, because the 10.8 Security headers include
them from there.

The XPC headers of 10.8 are those of 10.7: 10.8 exports no new public
XPC functions. The framework headers of 10.8 are described in the next
section.

## The headers of 10.9

Refer to [Mac OS X 10.9](release-10.9.md) and
[Mac OS X 10.10](release-10.10.md), [OS X 10.11](release-10.11.md),
[macOS 10.12](release-10.12.md), [macOS 10.13](release-10.13.md),
[macOS 10.14](release-10.14.md) and [macOS 10.15](release-10.15.md).

## The framework headers of 10.8

The 10.8 sysroot has the framework headers of 10.7, without the APIs
that 10.8 removed, and these changes:

- Open source headers. CoreFoundation comes from CF-744.19 and
  Security from Security-55179.13 (`tools/install-libheaders.py
  corefoundation security`). In 10.8 the libsecurity projects are
  folders of the Security project. The 10.7 headers are in
  `Versions/A/Headers.10.7`. `headers/own-cf/CFUtilities.h`
  (`CFCopyHomeDirectoryURL`) is our own.
- New frameworks, written from the published documentation: Accounts,
  Social, EventKit, GameKit, GLKit, SceneKit and Video Toolbox. Accounts,
  Social, EventKit and GLKit have only an x86_64 library.
- New declarations in the frameworks of 10.7, in
  `MAC_OS_X_VERSION_MAX_ALLOWED >= 1080` blocks: the Foundation classes
  `NSUUID`, `NSByteCountFormatter`, `NSUserNotification`,
  `NSUserScriptTask` and `NSXPCConnection` (and the `NSSecureCoding`
  protocol); the AppKit classes `NSPageController`, `NSSharingService`
  and `NSTextAlternatives`; the AVFoundation classes
  `AVPlayerItemVideoOutput`, `AVSampleBufferDisplayLayer` and
  `AVMediaSelectionGroup`; Core Media clocks and timebases (`CMSync.h`,
  `CMAudioClock.h`, `CMMemoryPool.h`); Image I/O metadata
  (`CGImageMetadata.h`); `CGDisplayStream.h`; and the constants and
  functions of 10.8 of these frameworks and of Core Text.

`tests/link/frameworks108.m` and `frameworks108x.m` (x86_64) link
against the new frameworks.

## Core Media (10.7)

Core Media is new in Mac OS X 10.7. Its headers in
`frameworks/CoreMedia.framework` are written from the published Core
Media documentation: `CMBase.h`, `CMTime.h`, `CMTimeRange.h`,
`CMAttachment.h`, `CMBlockBuffer.h`, `CMFormatDescription.h`,
`CMSampleBuffer.h`, `CMBufferQueue.h`, `CMSimpleQueue.h` and the
umbrella header `CoreMedia.h`. They declare only the public API of
10.7. The library also exports private symbols (for example
`CMByteStream`, `CMNotificationCenter` and the `Fig` functions); the
headers do not declare them. Only the 10.7 sysroot gets these headers,
because only 10.7 has the CoreMedia stub.

### Measuring the API

`tools/api-probe.py` measures the API of a framework:

    api-probe.py facts SYSROOT FRAMEWORK HEADER OUT.json
    api-probe.py compare OURS.json THEIRS.json

`facts` compiles HEADER with clang for i386 and x86_64. It records the
names of the functions, variables, types, enum constants and macros of
FRAMEWORK, a short hash of each spelled type and each macro body, the
value of each enum constant and integer macro, and the size, the
alignment and the field offsets of each struct. The output has only
names, hashes and numbers, thus a measurement of a vendor SDK can leave
the machine that has the SDK. `compare` prints the differences.

These environment variables change the measurement:

| Variable | Default | Use |
| --- | --- | --- |
| `PROBE_ARCHES` | `i386 x86_64` | The architectures to compile for. Use `i386` for 10.5. |
| `PROBE_TARGET` | `10.7` | The release in the `--target` option of clang. |
| `PROBE_CFLAGS` | (empty) | More options for clang, for example `-DMAC_OS_X_VERSION_MAX_ALLOWED=1050`. |

The Core Media headers agree with the 10.7 SDK for all functions,
variables, typedefs, enum values and struct layouts. The only
differences are macros of our own (`CM_AVAILABLE_10_7`) and the
spelling of the body of `CMSimpleQueueGetFullness` (the result is the
same).

## ApplicationServices of 10.6 and 10.7

The ApplicationServices headers are our own. They declare the
interfaces of 10.6 and 10.7 in `MAC_OS_X_VERSION_MAX_ALLOWED` blocks, so
that the earlier releases do not declare them:

- CoreGraphics: the display mode objects (`CGDisplayModeRef`), the
  display images, the path functions of 10.5 to 10.7,
  `CGBitmapContextCreateWithData` and `CGColorSpaceCopyName`.
- Core Text: the font manager (`CTFontManager.h` and
  `CTFontManagerErrors.h`), the font descriptor attributes of 10.6, the
  mutable font collections of 10.7, `CTFontDrawGlyphs`, the run advances
  and the typesetter functions with an offset.
- ImageIO: the PNG, IPTC and GIF property keys of 10.7.
- ColorSync: the profile, transform, CMM and device interfaces
  (`ColorSyncProfile.h`, `ColorSyncTransform.h`, `ColorSyncCMM.h` and
  `ColorSyncDevice.h`). Mac OS X 10.6 adds them. The display transfer
  functions of the vcgt tag and the display UUID functions are for 10.7
  and later. `ColorSyncDeprecated.h` has the color world property
  functions of 10.6. `CMSetPreferredCMM` is only for 32-bit code.
- PrintCore and SpeechSynthesis: the functions and keys of 10.6 and
  10.7 (definition files in `headers/carbon`).

## CoreServices of 10.6 and 10.7

The CoreServices interfaces of 10.6 and 10.7 are in
`MAC_OS_X_VERSION_MAX_ALLOWED` blocks:

- CFNetwork: `CFNetworkCopySystemProxySettings` and the
  `kCFNetworkProxies` keys (10.6), the JavaScript proxy
  auto-configuration (10.7) in `CFProxySupport.h`, the failing URL
  keys (10.6) in `CFNetworkErrors.h`, and the network service types and
  the authentication schemes of 10.7. `CFSocketStream.h` and
  `CFHTTPMessage.h` come from CFNetwork-129: the patch
  `CFNetwork-names-10.7.patch` changes them, and a dated comment marks
  each change.
- Metadata: `MDItemCreateWithURL` and the attributes of 10.6,
  `MDItemsCreateWithURLs` and the attributes of 10.7, the indexed query
  scopes and the dispatch queue and block functions of `MDQuery`, and
  the labels of 10.7 (`MDLabel.h`). `MDLineage.h` has the file lineage
  functions, which only 10.5 has.
- CarbonCore: `PBFSCopyFileSync`, `PBFlushVolumeSync` (and their
  asynchronous forms) and `GetFolderNameUnicode` of 10.5.
- SearchKit: the type identifier functions that 10.6 exports.
- CarbonCore: `FSEventStreamSetDispatchQueue` (10.6) and the disk space
  recovery (`DiskSpaceRecovery.h`, 10.7). `DiskSpaceRecovery.h` is
  written by hand (`headers/own-frameworks`); the umbrella header
  includes it (`HANDWRITTEN` of `tools/gen-carbon.py`).

The Open Transport AppleTalk functions and some old parameter block
calls of the File Manager are not declared.

## Other frameworks of 10.6 and 10.7

These interfaces are in `MAC_OS_X_VERSION_MAX_ALLOWED` blocks of 1060
and 1070:

- QuartzCore: the layers of 10.6 (`CAShapeLayer`, `CAGradientLayer`,
  `CAReplicatorLayer`, `CATransformLayer`, `CAEmitterLayer` and
  `CAEmitterCell`), `CAValueFunction`, the transaction properties of
  10.6, the cubic animation modes of 10.7, and the face detector of
  10.7 (`CIDetector.h` and `CIFeature.h`).
- Quick Look: the thumbnail objects (`QLThumbnail.h`) and the generator
  functions and keys of 10.6.
- Core Audio: the block listeners and the block IO procedures of 10.7.
- AudioUnit: the audio components (`AudioComponent.h`, 10.6) and the
  offline processing and codec functions of 10.7.
- Core Data: `NSExpressionDescription` and the store options of 10.6;
  the incremental stores, the store requests, the merge policies and
  the iCloud keys of 10.7.
- OSA Kit: `OSALanguageInstance` and the error keys of 10.6. Input
  Method Kit and PreferencePanes: their new keys.

The new classes hold an array `_retro_<class>_reserved` in place of
their instance variables. Their instance sizes were not measured: on
i386, do not make subclasses of them. The new Core Animation layers have
no instance variables of their own, as on Mac OS X. The plug-in
interface of the Core Audio hardware (`AudioHardwarePlugIn.h`) is not
declared.

## IOKit and AddressBook of 10.6 and 10.7

These interfaces are in `MAC_OS_X_VERSION_MAX_ALLOWED` blocks of 1060
and 1070:

- IOKit: the registry entry IDs, the retain counts and the dispatch
  queue of a notification port (`IOKitLib.h`); the named assertions and
  the system load advisory of 10.6 and the assertion properties of 10.7
  (`IOPMLib.h`); the battery warning level, the power adapter details
  and the time remaining estimate (`IOPowerSources.h`); the load,
  unload and information functions of `KextManager.h`; the modifier
  lock state (`IOHIDLib.h`); `IOHIDDeviceGetService`,
  `IOHIDManagerSaveToPropertyDomain` and `IODisplayForFramebuffer`.
- AddressBook: the iPhone label of 10.6; the date components, instant
  message and social profile properties of 10.7 with their keys and
  services; the MobileMe label, the error domain and `ABPersonView`.

The IOKit headers are Darwin open source. The patch
`headers/patches/frameworks/IOKit-versions-10.6-10.7.patch` adds these
functions. Not declared: `IOAccelCreateSurface`, `IOFBSetVirtualBounds`,
`IOMakeMatching`, `IOPSCreatePowerSource` and the System Configuration
functions that IOKit exports.

## IOBluetooth of 10.6 and 10.7

These interfaces are in `MAC_OS_X_VERSION_MAX_ALLOWED` blocks of 1060
and 1070:

- The audio classes of 10.6: `IOBluetoothRFCOMMAudioController` and its
  delegate protocol, `IOBluetoothHeadsetDevice` and
  `IOBluetoothHandsFreeGateway` with the `kBluetoothHandsFreeFeature`
  masks. In 10.6, the delegate messages are an `NSObject` category. In
  10.7, they are the `IOBluetoothRFCOMMAudioDelegate` protocol.
- The `Handsfree` spelling of the SDP UUID names before 10.7, and the
  `HandsFree` spelling in 10.7.
- The notifications of the host controller power (10.6) and of the
  L2CAP channels (10.7).
- `IOBluetoothIgnoreHIDDevice` and `IOBluetoothRemoveIgnoredHIDDevice`
  (10.6).
- The OBEX 1.3 header identifiers, session operations and session
  parameter tags (10.6).
- The C interface of the OBEX file transfer services
  (`OBEXFileTransferServicesCreateWithSession` and others) is only in
  10.4 to 10.6. 10.7 removes it, and also removes the C functions that
  open, write and listen on L2CAP and RFCOMM channels.
- The Hands-Free Profile of 10.7: `IOBluetoothHandsFree`,
  `IOBluetoothHandsFreeDevice` and `IOBluetoothHandsFreeAudioGateway`,
  their properties and delegate protocols, the feature masks, the SMS
  and PDU status values, the indicator, call and SMS keys, and
  `IOBluetoothLaunchHandsFreeAgent` (in `IOBluetoothUtilities.h`).

`Bluetooth.h` and `BluetoothAssignedNumbers.h` declare the full set of
names and values of 10.5, 10.6 and 10.7:

- The baseband, HCI, L2CAP, RFCOMM, SDP, AMP and LE security manager
  types and constants, and the HCI event mask bits.
- The HCI event and parameter structures. Each structure has the size,
  the alignment and the member offsets of the measured SDK. A structure
  name is declared as `typedef struct X X;` before the structure.
- The class of device fields, the L2CAP PSMs, the SDP UUIDs and
  attribute identifiers, the LMP and HCI versions and the company
  identifiers.

The integer types use the Carbon names (`UInt8`) before 10.7 and the
C99 names (`uint8_t`) in 10.7. In 10.5, the HCI request and operation
identifiers are opaque pointers. In 10.6 and later, they are 32-bit
integers.

The Objective-C interface follows the releases:

- The delegate messages of devices, L2CAP channels and RFCOMM channels
  are protocols (`IOBluetoothDeviceAsyncCallbacks` and the others) in
  all releases. The delegate messages of device inquiries and pairing
  are protocols from 10.7. Before 10.7, the inquiry messages are an
  `NSObject` category.
- `IOBluetoothHostController` and its delegate category are in 10.6
  and later. `IOBluetoothDevicePair` and the OBEX header category of
  `NSMutableDictionary` are in 10.7 and later.
- 10.6 adds the `name` and `nameOrAddress` properties of a device and
  the `device` and `attributes` properties of a service record. 10.7
  adds the other properties, and the `delegate` properties replace the
  `delegate` and `setDelegate:` methods.
- Before 10.7, the coding methods are declared one by one. In 10.7,
  the classes conform to `NSCoding`.
- The 10.7 headers declare the Core Bluetooth classes
  (`CBCentralManager`, `CBPeripheral`, `CBService`, `CBCharacteristic`,
  `CBDescriptor` and `CBUUID`), their delegate protocols, the error
  codes and the keys. The 10.7 libraries do not export them, so a
  program cannot link with them.

The audio and hands-free classes hold an array `_retro_<class>_reserved`
in place of their instance variables. On i386, do not make subclasses of
them.

The functions `IOBluetoothCFStringFromDeviceAddress`,
`IOBluetoothGetPairedDevices`, the L2CAP functions with a configuration
dictionary and the OBEX image headers are only in the 10.4 headers.
The libraries of later releases export them, but the SDKs do not
declare them. `IOBluetoothDeviceIsPaired` is declared from 10.5, but
no library exports it.

## Core Location and Service Management

These frameworks came with Mac OS X 10.6. Only the sysroots of 10.6 and
later get them.

- Core Location: `CLLocation`, `CLLocationManager` and its delegate
  protocol, the accuracies and the error codes. Mac OS X 10.7 adds
  `CLHeading`, `CLRegion`, the region monitoring, the authorization
  status and the coordinate functions. For 10.8 and later,
  `CLPlacemark.h` and `CLGeocoder.h` declare the placemark and the
  geocoder. Thus only the macOS 11 sysroot uses them.
- Service Management: the launchd job functions, `SMJobBless` and its
  keys and rights, and the error domains. Mac OS X 10.7 adds
  `SMLoginItemSetEnabled`.

Like the headers of Apple, `CLLocation`, `CLHeading` and `CLRegion`
show no instance variables. In 10.7, `CLLocationManager` holds an array
`_retro_CLLocationManager_reserved`. The properties are atomic in 10.6
and nonatomic in 10.7.

## Image Capture Core

Image Capture Core came with Mac OS X 10.6. Only the sysroots of 10.6
and later get it. It has the device browser, the cameras and their
items, the scanners, their functional units and features, the error
codes and the keys. Mac OS X 10.7 adds `ICScannerBandData`, the
location descriptions and the sidecar files.

The headers have the names of Apple's headers: `ICCommonConstants.h`
has the error codes and the EXIF orientations, and
`ICScannerFunctionalUnits.h` has the functional units and their
features. The classes use declared properties. The items that came with
10.7 are in `MAC_OS_X_VERSION_MAX_ALLOWED` blocks of 1070.

The classes hold an array `_retro_<class>_reserved` in place of their
instance variables. On i386, do not make subclasses of them.

## Core WLAN

Core WLAN came with Mac OS X 10.6. Only the sysroots of 10.6 and later
get it.

- Core WLAN 1.0 (10.6): `CWGlobals.h` has the types, the error codes
  and the keys. `CWInterface`, `CWConfiguration`, `CWNetwork`,
  `CWWirelessProfile` and `CW8021XProfile` have declared properties.
- Core WLAN 2.0 (10.7): `CoreWLANTypes.h`, `CoreWLANConstants.h`,
  `CoreWLANUtil.h`, `CWChannel`, `CWNetworkProfile`,
  `CWMutableConfiguration` and `CWMutableNetworkProfile`. The
  interfaces of 1.0 are in `Deprecated` categories. In 10.7, the
  operating mode and security mode values of 1.0 change, as in the
  SDK of 10.7.

`CWMergeNetworks` is declared, but the 10.7 library does not export it.
The 10.7 classes hold an array `_retro_<class>_reserved` in place of
their instance variables. The 10.6 classes show no instance variables.

## The other frameworks of 10.7

These frameworks are new in Mac OS X 10.7. Their headers are written
from the published documentation of each framework. Only the 10.7
sysroot gets them, because only 10.7 has their stubs.

| Framework | Headers | Contents |
| --- | --- | --- |
| AVFoundation | `AVFoundation.h`, `AVBase.h` and 38 other headers | The asset, player, capture, composition, reader, writer and audio classes, their protocols, constants and errors. |
| CoreMediaIO | `CMIOHardware.h`, the other `CMIOHardware*.h` headers and `CMIOSampleBuffer.h` | The device, stream and control objects, their properties and the interface of a hardware plug-in. |
| GSS | `GSS.h`, `gssapi.h`, `gssapi_krb5.h`, `gssapi_ntlm.h`, `gssapi_spnego.h`, `gssapi_netlogon.h` | The GSS-API functions, the OIDs of the mechanisms and name types, and the Kerberos lucid context structures. |
| IMServicePlugIn | `IMServicePlugIn.h` and the protocol headers | The protocols of an instant message service plug-in and the keys of its properties. |
| StoreKit | `StoreKit.h`, `StoreKitDefines.h` and one header for each class | The payment queue, the products request and the transaction classes. |
| VideoDecodeAcceleration | `VDADecoder.h` | The hardware H.264 decoder. |

`NSObjCRuntime.h` has the `NS_AVAILABLE` and `NS_CLASS_AVAILABLE`
macros when `Availability.h` defines `__MAC_10_7`, thus only in the
10.7 sysroot. StoreKit uses them.

### Measuring Objective-C headers

`api-probe.py` also measures Objective-C headers (give `objective-c`
as the language). For each class, it records the superclass, the
protocols, and a hash of the instance variables (name, type and
access). It also records a hash of the type of each method and
property, and the protocols with their methods. For each macro, it
records the names and the numbers in the body. Thus `compare` can show
which part of a macro is different when the hash is different. When
the header does not compile, `facts` records the place of each error.

### Known differences

All measured values agree with the 10.7 SDK, with these exceptions:

- `SKRequest`: the instance variables are not known. The hash does
  not agree.
- `kCMIOInvalidSequenceNumber` and `CMIOGetNextSequenceNumber`: the
  body of the macro has a different spelling. The names and the values
  are the same.
- The `gssapi.h` of the SDK includes `GSS/gssapi_spi.h`. The SDK does
  not have this file. Our `gssapi.h` does not include it.

## Foundation of 10.5

Our Foundation headers started as the headers of 10.4. The 10.5
additions are in blocks that only `MAC_OS_X_VERSION_MAX_ALLOWED >= 1050`
sees, thus the sysroots of 10.0 to 10.4 do not change. The 10.5
additions are:

- Fast enumeration: `NSFastEnumerationState` and the
  `NSFastEnumeration` protocol in `NSEnumerator.h`. `NSArray`,
  `NSDictionary`, `NSSet`, `NSEnumerator`, `NSHashTable`, `NSMapTable`
  and `NSPointerArray` conform to it.
- `FoundationErrors.h`: the error codes of `NSCocoaErrorDomain` (10.4)
  and the executable loading errors (10.5).
- The types `NSStringCompareOptions`,
  `NSStringEncodingConversionOptions` and `NSNetServiceOptions`, the
  UTF-16 and UTF-32 encodings, and the new options of `NSData`,
  `NSString` and `NSURLRequest`.
- About 120 methods (most of them in `NSString`, `NSData`, `NSArray`,
  `NSDictionary`, `NSSet` and `NSNumber`), the properties of
  `NSPointerFunctions`, and the conversions between the Foundation and
  the CoreGraphics geometry types (`NSRectFromCGRect` and the others).
- The categories of the 10.5 SDK, for example
  `NSString (NSStringDeprecated)` and `NSObject (NSCoderMethods)`.
  Some methods moved from the main interface to these categories. A
  category does not change the API.

`_NSAutoreleaseNoPool` and the other `_NSAutorelease` functions are
only in the Foundation of 10.5, thus only `MAC_OS_X_VERSION_MAX_ALLOWED`
1050 to 1059 sees them.

With these additions, the names, types and values of the 10.5 SDK are
all in our headers. The remaining differences are of spelling, not of
API: our headers use `unsigned` where 10.5 uses `NSUInteger`, some
enums do not have a typedef name, and the instance variables of the
classes are not the same (`compare` shows these as different hashes).
The next releases change these.

## Foundation of 10.6

The 10.6 additions are in blocks that only
`MAC_OS_X_VERSION_MAX_ALLOWED >= 1060` sees. The methods that take a
block are also in `#if NS_BLOCKS_AVAILABLE`, thus a compiler without
blocks (`-fblocks`) can still use the headers. The 10.6 additions are:

- New headers: `NSCache.h`, `NSOrthography.h` and
  `NSTextCheckingResult.h`. New classes: `NSBlockOperation` and
  `NSPurgeableData`, and the `NSDiscardableContent` protocol.
- The methods that take a block or an `NSComparator` (for example
  `enumerateObjectsUsingBlock:`), and the `NSEnumerationOptions`,
  `NSSortOptions` and other option types.
- The URL methods of `NSFileManager`, `NSBundle` and `NSFileHandle`,
  the bookmark and resource value methods of `NSURL` and their keys,
  and `NSURL (NSURLPathUtilities)`.
- The certificate methods of `NSURLCredential` and
  `NSURLProtectionSpace` (they use the Security types).
- The delegate protocols. In 10.6 the informal delegate categories (for
  example `NSObject (NSNetServiceDelegateMethods)`) became formal
  protocols with optional methods (`NSNetServiceDelegate`). For 10.5 and
  earlier the headers keep the categories.
- `NS_BLOCKS_AVAILABLE`, `NS_RETURNS_RETAINED`, `NS_FORMAT_ARGUMENT`,
  `FOUNDATION_EXTERN` and the `NSFoundationVersionNumber10_5` macros.

On x86_64, `NSNotFound` is `NSIntegerMax` and the edges of
`NSRectEdge` are the edges of CoreGraphics, as in the 10.6 SDK.

A measurement of the 10.6 sysroot (i386 and x86_64) finds all names,
types and values of the 10.6 SDK.

## Metal

`frameworks-11/Metal.framework/Headers/` has clean-room Metal headers.
Only the macOS 11 sysroot has them (refer to [macOS 11](macos11.md)). They
were written from the published Metal documentation. They declare:

- The value types (`MTLOrigin`, `MTLSize`, `MTLRegion`, `MTLClearColor`,
  `MTLViewport`) and the uncompressed pixel formats.
- `MTLDevice`, `MTLCreateSystemDefaultDevice` and `MTLCopyAllDevices`.
- Buffers, textures, samplers and depth and stencil states.
- Libraries and functions, also compilation from source at run time.
- The render and compute pipelines and their descriptors, and the
  vertex descriptors.
- Command queues, command buffers, drawables and the compute, render
  and blit encoders.

These parts are not declared: heaps, fences, events, argument buffers,
indirect command buffers, the compressed pixel formats and the
counters. The other files of Apple's Metal headers
(for example `MTLRenderPipeline.h`) include the file that has their
declarations.

`QuartzCore/CAMetalLayer.h` (10.11 and later) declares `CAMetalLayer`
and `CAMetalDrawable`. `CoreAnimation.h` includes it.

For the other frameworks of `frameworks-11/`, see
[The frameworks of 10.9 to 10.14](frameworks-11.md).

## AppKit of 10.9 and later

Only the macOS 11 sysroot sees these blocks. Each block has the version
test of its release (`MAC_OS_X_VERSION_MAX_ALLOWED >= 1090`, `101000`,
`101200` or `101400`).

- New headers: `NSAppearance.h` (10.9, with the dark appearance of
  10.14), `NSStackView.h` (10.9 and 10.11), `NSUserInterfaceLayout.h`
  (10.8 and 10.9), `NSGestureRecognizer.h` (10.10, with the click, pan,
  press, magnification and rotation recognizers) and
  `NSVisualEffectView.h` (10.10).
- NSApplication (10.14), NSWindow and NSView conform to
  `NSAppearanceCustomization`.
- NSWindow: the title bar (`titleVisibility`,
  `titlebarAppearsTransparent`, `NSFullSizeContentViewWindowMask`), the
  `NSWindowStyleMask` names and the window tabs of 10.12.
- NSView: the gesture recognizers (10.10). The layer methods of 10.5
  (`wantsLayer` and `layer`) are also in a 10.5 block.
- NSColor: the sRGB colors (10.7), `CGColor` (10.8), the generic colors
  (10.9), the label and system colors (10.10), `colorNamed:` (10.13) and
  the accent and selection colors (10.14).
- `NSApp` has the type `NSApplication *` from 10.10, thus
  `NSApp.appearance` compiles.

## Foundation of 10.9 and later

`NSURLSession.h` declares the session, task and configuration classes
and the delegate protocols of 10.9. Only
`MAC_OS_X_VERSION_MAX_ALLOWED >= 1090` sees it. Thus only the macOS 11
sysroot uses it. Parts of 10.10, 10.11 and 10.13 (task priority, the
stream task, `waitsForConnectivity`) have their own version blocks.

For 10.10 and later, `NSObjCRuntime.h` declares `NSQualityOfService`,
and `NSOperation` has the `qualityOfService` and `name` properties. For
10.11 and later, `NSPersonNameComponents.h` declares
`NSPersonNameComponents` and its formatter. CloudKit and Contacts use
these types.

For 10.9 and later, `NSProgress.h` declares `NSProgress` and its keys.
For 10.10 and later, `NSExtensionContext.h` declares
`NSExtensionContext`, `NSExtensionItem` and the
`NSExtensionRequestHandling` protocol. The app extension frameworks
(for example Finder Sync and Safari Services) use them.

For 10.10 and later, `NSUserActivity.h` declares `NSUserActivity` and
its delegate protocol. For 10.12 and later, `NSDateInterval.h` declares
`NSDateInterval`. Intents uses them.

## Foundation of 10.7

The 10.7 additions are in blocks that only
`MAC_OS_X_VERSION_MAX_ALLOWED >= 1070` sees. The 10.7 additions are:

- New headers: `NSOrderedSet.h`, `NSRegularExpression.h`,
  `NSJSONSerialization.h`, `NSLinguisticTagger.h`,
  `NSFileCoordinator.h`, `NSFilePresenter.h`, `NSFileVersion.h`,
  `NSFileWrapper.h` and `NSUbiquitousKeyValueStore.h`. New classes:
  `NSDataDetector` and `NSFileSecurity`.
- `NSFileWrapper` is in Foundation from 10.7. For 10.7 the AppKit
  header `NSFileWrapper.h` includes the Foundation header and the new
  AppKit header `NSFileWrapperExtensions.h` (the icon of a file
  wrapper). For 10.6 and earlier the class stays in AppKit.
- The delegate protocols `NSURLConnectionDelegate`,
  `NSURLDownloadDelegate` and `NSFileManagerDelegate`. They replace the
  informal categories, as the 10.6 protocols do.
- The iCloud methods of `NSFileManager` and their keys, the new
  resource keys of `NSURL`, the week units of `NSCalendar`,
  `NSIntegralRectWithOptions` and the `NSAlignmentOptions` values.
- `CFBridgingRetain` and `CFBridgingRelease` (inline functions; they
  use the ARC casts when ARC is on).
- `NS_RETURNS_INNER_POINTER`, `NS_RETURNS_NOT_RETAINED`, the ARC
  macros, the `NS_AVAILABLE_MAC`, `NS_DEPRECATED` and iOS availability
  macros, and the `NSFoundationVersionNumber10_6` macros.

Foundation of 10.7 does not have some old debugging interfaces: most
class methods of `NSAutoreleasePool (NSAutoreleasePoolDebugging)`,
`NSHangOnUncaughtException`, `+[NSPort allocWithZone:]` and
`-[NSHTTPCookieStorage initWithStorageLocation:]`. The 10.7 headers do
not declare them.

A measurement of the 10.7 sysroot (i386 and x86_64) finds all names,
types and values of the 10.7 SDK.

## Foundation type names and macros of 10.5 to 10.7

The Foundation headers of this SDK use the type names of Mac OS X 10.4
(`int`, `unsigned`, `float` and `typedef enum`). For 10.5 and later,
`build-sysroot.sh` runs `tools/foundation-types.py` on the sysroot. The
script gives the Foundation headers the type names of Apple's 10.5
headers:

- `int`, `unsigned` and `float` become `NSInteger`, `NSUInteger` and
  `CGFloat` (with the exceptions of `tools/macos11/frameworks.py`).
- Each `typedef enum { ... } Name;` becomes `enum { ... };` and
  `typedef NSUInteger Name;` (`NSInteger` when a value is negative).
  `NSRectEdge` stays an enumeration type.

On ppc and i386 the new names are the old types, thus the change does
not change the 32-bit ABI. The script runs before `lp64-headers.py`.

The headers also match these details of Apple's headers:

- The assertion macros. From 10.6, `NSAssert` and `NSCAssert` take a
  variable number of arguments, and `NSAssert1` to `NSAssert5` use them.
- `FOUNDATION_EXPORT` is `FOUNDATION_EXTERN` from 10.6.
  `NS_FORMAT_FUNCTION` and `NS_REQUIRES_NIL_TERMINATION` have the 10.6
  attributes. `NS_AVAILABLE` and `NS_CLASS_AVAILABLE` have the 10.7
  definitions.
- The delegate methods of 10.6 and later take `id <XxxDelegate>`
  (for example `-[NSStream setDelegate:]`). The option arguments have
  their option types (`NSStringCompareOptions`, `NSDataReadingOptions`,
  `NSComparisonPredicateOptions`).

A measurement of the 10.5, 10.6 and 10.7 sysroots finds the same types
and macro bodies as the SDKs, with two known differences:

- The instance variables of the classes. Our instance variables have
  other names (`_retro_...`), and the measurement does not record the
  names of Apple's instance variables.
- On i386, the reference measurement of the SDKs has the LP64 bodies of
  `NSIntegerMax`, `NSIntegerMin`, `NSUIntegerMax` and the `NS_DURING`
  macros. The i386 headers keep the 32-bit bodies, which the 32-bit
  runtime needs.

## AvailabilityMacros

`MAC_OS_X_VERSION_MAX_ALLOWED` is 10.4 (1040) by default, or
`MAC_OS_X_VERSION_MIN_REQUIRED` when that is larger. The patch
`headers/patches/AvailabilityMacros.h.patch` makes this change. Thus a
program for 10.4 does not see the declarations of 10.5. Set
`-DMAC_OS_X_VERSION_MAX_ALLOWED=1050` to see them. In the 10.7 sysroot,
the default is 10.7 (1070), as in the 10.7 SDK, and the file has the
10.7 macros (`headers/patches-10.7/AvailabilityMacros.h.patch`).
