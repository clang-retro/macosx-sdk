/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/OSServices/OpenTransportProviders*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __OPENTRANSPORTPROVIDERS__
#define __OPENTRANSPORTPROVIDERS__

#include <CarbonCore/CarbonCore.h>
#include <AvailabilityMacros.h>
#include <OSServices/OpenTransport.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct DDPAddress DDPAddress;
typedef struct NBPEntity NBPEntity;
typedef struct NBPAddress NBPAddress;
typedef struct DDPNBPAddress DDPNBPAddress;
typedef struct InetAddress InetAddress;
typedef struct DNSAddress DNSAddress;
typedef struct InetHostInfo InetHostInfo;
typedef struct InetSysInfo InetSysInfo;
typedef struct InetMailExchange InetMailExchange;
typedef struct DNSQueryInfo DNSQueryInfo;
typedef struct InetInterfaceInfo InetInterfaceInfo;

typedef ProviderRef InetSvcRef;

extern InetSvcRef OTOpenInternetServicesInContext(OTConfigurationRef cfig, OTOpenFlags oflag, OSStatus *err, OTClientContextPtr clientContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTAsyncOpenInternetServicesInContext(OTConfigurationRef cfig, OTOpenFlags oflag, OTNotifyUPP upp, void *contextPtr, OTClientContextPtr clientContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#define OTOpenInternetServices(cfig, oflags, err) OTOpenInternetServicesInContext(cfig, oflags, err, NULL)

#define OTAsyncOpenInternetServices(cfig, oflags, proc, contextPtr) OTAsyncOpenInternetServicesInContext(cfig, oflags, proc, contextPtr, NULL)

typedef struct OpaqueATSvcRef *ATSvcRef;

extern OSStatus OTAsyncOpenAppleTalkServicesInContext(OTConfigurationRef cfig, OTOpenFlags flags, OTNotifyUPP proc, void *contextPtr, OTClientContextPtr clientContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ATSvcRef OTOpenAppleTalkServicesInContext(OTConfigurationRef cfig, OTOpenFlags flags, OSStatus *err, OTClientContextPtr clientContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#define OTOpenAppleTalkServices(cfig, oflags, err) OTOpenAppleTalkServicesInContext(cfig, oflags, err, NULL)

#define OTAsyncOpenAppleTalkServices(cfig, oflags, proc, contextPtr) OTAsyncOpenAppleTalkServicesInContext(cfig, oflags, proc, contextPtr, NULL)

extern OSStatus OTATalkGetMyZone(ATSvcRef ref, TNetbuf *zone) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTATalkGetLocalZones(ATSvcRef ref, TNetbuf *zones) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTATalkGetZoneList(ATSvcRef ref, TNetbuf *zones) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTATalkGetInfo(ATSvcRef ref, TNetbuf *info) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#if !__LP64__
struct DDPAddress {
    OTAddressType fAddressType;
    UInt16 fNetwork;
    UInt8 fNodeID;
    UInt8 fSocket;
    UInt8 fDDPType;
    UInt8 fPad;
};
#endif

#if !__LP64__
struct NBPEntity {
    UInt8 fEntity[100];
};
#endif

#if !__LP64__
struct NBPAddress {
    OTAddressType fAddressType;
    UInt8 fNBPNameBuffer[105];
};
#endif

#if !__LP64__
struct DDPNBPAddress {
    OTAddressType fAddressType;
    UInt16 fNetwork;
    UInt8 fNodeID;
    UInt8 fSocket;
    UInt8 fDDPType;
    UInt8 fPad;
    UInt8 fNBPNameBuffer[105];
};
#endif

extern void OTInitDDPAddress(DDPAddress *addr, UInt16 net, UInt8 node, UInt8 socket, UInt8 ddpType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTByteCount OTInitNBPAddress(NBPAddress *addr, const char *name) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTByteCount OTInitDDPNBPAddress(DDPNBPAddress *addr, const char *name, UInt16 net, UInt8 node, UInt8 socket, UInt8 ddpType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTCompareDDPAddresses(const DDPAddress *addr1, const DDPAddress *addr2) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OTInitNBPEntity(NBPEntity *entity) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTByteCount OTGetNBPEntityLengthAsAddress(const NBPEntity *entity) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTByteCount OTSetAddressFromNBPEntity(UInt8 *nameBuf, const NBPEntity *entity) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTByteCount OTSetAddressFromNBPString(UInt8 *addrBuf, const char *name, SInt32 len) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTSetNBPEntityFromAddress(NBPEntity *entity, const UInt8 *addrBuf, OTByteCount len) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTSetNBPName(NBPEntity *entity, const char *name) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTSetNBPType(NBPEntity *entity, const char *typeVal) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean OTSetNBPZone(NBPEntity *entity, const char *zone) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OTExtractNBPName(const NBPEntity *entity, char *name) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OTExtractNBPType(const NBPEntity *entity, char *typeVal) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OTExtractNBPZone(const NBPEntity *entity, char *zone) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef UInt16 InetPort;

typedef UInt32 InetHost;

typedef char InetDomainName[256];

enum {
    kOTAnyInetAddress = 0,
    kMaxHostAddrs = 10,
    kMaxSysStringLen = 32,
    kMaxHostNameLen = 255,
    kDefaultInetInterface = -1,
    kInetInterfaceInfoVersion = 3,
};

#define kTCPName "tcp"

#define kUDPName "udp"

#define kRawIPName "rawip"

#define kDNRName "dnr"

#define kDefaultInternetServicesPath ((OTConfigurationRef)(long)-3)

enum {
    T_DNRSTRINGTOADDRCOMPLETE = 268435457,
    T_DNRADDRTONAMECOMPLETE = 268435458,
    T_DNRSYSINFOCOMPLETE = 268435459,
    T_DNRMAILEXCHANGECOMPLETE = 268435460,
    T_DNRQUERYCOMPLETE = 268435461,
};

enum {
    INET_IP = 0,
    INET_TCP = 6,
    INET_UDP = 17,
};

#if !__LP64__
#pragma options align=power
struct InetAddress {
    OTAddressType fAddressType;
    InetPort fPort;
    InetHost fHost;
    UInt8 fUnused[8];
};
#pragma options align=reset
#endif

#if !__LP64__
#pragma options align=power
struct DNSAddress {
    OTAddressType fAddressType;
    InetDomainName fName;
};
#pragma options align=reset
#endif

#if !__LP64__
#pragma options align=power
struct InetHostInfo {
    InetDomainName name;
    InetHost addrs[10];
};
#pragma options align=reset
#endif

#if !__LP64__
#pragma options align=power
struct InetSysInfo {
    char cpuType[32];
    char osType[32];
};
#pragma options align=reset
#endif

#if !__LP64__
#pragma options align=power
struct InetMailExchange {
    UInt16 preference;
    InetDomainName exchange;
};
#pragma options align=reset
#endif

#if !__LP64__
#pragma options align=power
struct DNSQueryInfo {
    UInt16 qType;
    UInt16 qClass;
    UInt32 ttl;
    InetDomainName name;
    UInt16 responseType;
    UInt16 resourceLen;
    char resourceData[4];
};
#pragma options align=reset
#endif

#if !__LP64__
#pragma options align=power
struct InetInterfaceInfo {
    InetHost fAddress;
    InetHost fNetmask;
    InetHost fBroadcastAddr;
    InetHost fDefaultGatewayAddr;
    InetHost fDNSAddr;
    UInt16 fVersion;
    UInt16 fHWAddrLen;
    UInt8 *fHWAddr;
    UInt32 fIfMTU;
    UInt8 *fReservedPtrs[2];
    InetDomainName fDomainName;
    UInt32 fIPSecondaryCount;
    UInt8 fReserved[252];
};
#pragma options align=reset
#endif

extern OSStatus OTInetStringToHost(const char *str, InetHost *host) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OTInetHostToString(InetHost host, char *str) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTInetGetInterfaceInfo(InetInterfaceInfo *info, SInt32 val) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTInetGetSecondaryAddresses(InetHost *addr, UInt32 *count, SInt32 val) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTInetStringToAddress(InetSvcRef ref, char *name, InetHostInfo *hinfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTInetAddressToName(InetSvcRef ref, InetHost addr, char *name) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTInetSysInfo(InetSvcRef ref, char *name, InetSysInfo *sysinfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTInetMailExchange(InetSvcRef ref, char *name, UInt16 *num, InetMailExchange *mx) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OTInetQuery(InetSvcRef ref, char *name, UInt16 qClass, UInt16 qType, char *buf, OTByteCount buflen, void **argv, OTByteCount argvlen, OTFlags requestFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void OTInitInetAddress(InetAddress *addr, InetPort port, InetHost host) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OTByteCount OTInitDNSAddress(DNSAddress *addr, char *str) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __OPENTRANSPORTPROVIDERS__ */
