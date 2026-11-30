/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/OSServices/KeychainCore*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __KEYCHAINCORE__
#define __KEYCHAINCORE__

#include <CarbonCore/CarbonCore.h>
#include <AvailabilityMacros.h>
#include <CarbonCore/Aliases.h>
#include <CarbonCore/Files.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct KCCallbackInfo KCCallbackInfo;
typedef struct KCAttribute KCAttribute;
typedef struct KCAttributeList KCAttributeList;

typedef UInt8 AFPServerSignature[16];

typedef UInt16 KCEvent;

enum {
    kIdleKCEvent = 0,
    kLockKCEvent = 1,
    kUnlockKCEvent = 2,
    kAddKCEvent = 3,
    kDeleteKCEvent = 4,
    kUpdateKCEvent = 5,
    kPasswordChangedKCEvent = 6,
    kSystemKCEvent = 8,
    kDefaultChangedKCEvent = 9,
    kDataAccessKCEvent = 10,
    kKeychainListChangedKCEvent = 11,
};

typedef UInt16 KCEventMask;

enum {
    kIdleKCEventMask = 1 << kIdleKCEvent,
    kLockKCEventMask = 1 << kLockKCEvent,
    kUnlockKCEventMask = 1 << kUnlockKCEvent,
    kAddKCEventMask = 1 << kAddKCEvent,
    kDeleteKCEventMask = 1 << kDeleteKCEvent,
    kUpdateKCEventMask = 1 << kUpdateKCEvent,
    kPasswordChangedKCEventMask = 1 << kPasswordChangedKCEvent,
    kSystemEventKCEventMask = 1 << kSystemKCEvent,
    kDefaultChangedKCEventMask = 1 << kDefaultChangedKCEvent,
    kDataAccessKCEventMask = 1 << kDataAccessKCEvent,
    kEveryKCEventMask = 65535,
};

typedef struct OpaqueKCItemRef *KCItemRef;

typedef struct OpaqueKCRef *KCRef;

struct KCCallbackInfo {
    UInt32 version;
    KCItemRef item;
    SInt32 processID[2];
    SInt32 event[4];
    KCRef keychain;
};

typedef OSStatus (*KCCallbackProcPtr)(KCEvent keychainEvent, KCCallbackInfo *info, void *userContext);
typedef KCCallbackProcPtr KCCallbackUPP;
extern KCCallbackUPP NewKCCallbackUPP(KCCallbackProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeKCCallbackUPP(KCCallbackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeKCCallbackUPP(KCEvent keychainEvent, KCCallbackInfo *info, void *userContext, KCCallbackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCAddCallback(KCCallbackUPP callbackProc, KCEventMask eventMask, void *userContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCRemoveCallback(KCCallbackUPP callbackProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCFindAppleSharePassword(AFPServerSignature *serverSignature, StringPtr serverAddress, StringPtr serverName, StringPtr volumeName, StringPtr accountName, UInt32 maxLength, void *passwordData, UInt32 *actualLength, KCItemRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCFindInternetPasswordWithPath(StringPtr serverName, StringPtr securityDomain, StringPtr accountName, StringPtr path, UInt16 port, OSType protocol, OSType authType, UInt32 maxLength, void *passwordData, UInt32 *actualLength, KCItemRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus kcgetkeychainname(KCRef keychain, char *keychainName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus kcfindapplesharepassword(AFPServerSignature *serverSignature, const char *serverAddress, const char *serverName, const char *volumeName, const char *accountName, UInt32 maxLength, void *passwordData, UInt32 *actualLength, KCItemRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus kcfindinternetpassword(const char *serverName, const char *securityDomain, const char *accountName, UInt16 port, OSType protocol, OSType authType, UInt32 maxLength, void *passwordData, UInt32 *actualLength, KCItemRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus kcfindinternetpasswordwithpath(const char *serverName, const char *securityDomain, const char *accountName, const char *path, UInt16 port, OSType protocol, OSType authType, UInt32 maxLength, void *passwordData, UInt32 *actualLength, KCItemRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus kcfindgenericpassword(const char *serviceName, const char *accountName, UInt32 maxLength, void *passwordData, UInt32 *actualLength, KCItemRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCMakeKCRefFromFSRef(FSRef *inKeychainFSRef, KCRef *outKeychain) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

typedef struct OpaqueKCSearchRef *KCSearchRef;

typedef UInt32 KCStatus;

typedef FourCharCode KCItemClass;

typedef FourCharCode KCAttrType;

typedef FourCharCode KCProtocolType;

typedef FourCharCode KCAuthType;

struct KCAttribute {
    KCAttrType tag;
    UInt32 length;
    void *data;
};

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct KCAttributeList {
    UInt32 count;
    KCAttribute *attr;
};
#if __LP64__
#pragma pack(pop)
#endif

enum {
    kUnlockStateKCStatus = 1,
    kRdPermKCStatus = 2,
    kWrPermKCStatus = 4,
};

enum {
    kCertificateKCItemClass = 'cert',
    kAppleSharePasswordKCItemClass = 'ashp',
    kInternetPasswordKCItemClass = 'inet',
    kGenericPasswordKCItemClass = 'genp',
};

enum {
    kClassKCItemAttr = 'clas',
    kCreationDateKCItemAttr = 'cdat',
    kModDateKCItemAttr = 'mdat',
    kDescriptionKCItemAttr = 'desc',
    kCommentKCItemAttr = 'icmt',
    kCreatorKCItemAttr = 'crtr',
    kTypeKCItemAttr = 'type',
    kScriptCodeKCItemAttr = 'scrp',
    kLabelKCItemAttr = 'labl',
    kInvisibleKCItemAttr = 'invi',
    kNegativeKCItemAttr = 'nega',
    kCustomIconKCItemAttr = 'cusi',
    kAccountKCItemAttr = 'acct',
    kServiceKCItemAttr = 'svce',
    kGenericKCItemAttr = 'gena',
    kSecurityDomainKCItemAttr = 'sdmn',
    kServerKCItemAttr = 'srvr',
    kAuthTypeKCItemAttr = 'atyp',
    kPortKCItemAttr = 'port',
    kPathKCItemAttr = 'path',
    kVolumeKCItemAttr = 'vlme',
    kAddressKCItemAttr = 'addr',
    kSignatureKCItemAttr = 'ssig',
    kProtocolKCItemAttr = 'ptcl',
};

enum {
    kKCProtocolTypeFTP = 'ftp ',
    kKCProtocolTypeFTPAccount = 'ftpa',
    kKCProtocolTypeHTTP = 'http',
    kKCProtocolTypeIRC = 'irc ',
    kKCProtocolTypeNNTP = 'nntp',
    kKCProtocolTypePOP3 = 'pop3',
    kKCProtocolTypeSMTP = 'smtp',
    kKCProtocolTypeSOCKS = 'sox ',
    kKCProtocolTypeIMAP = 'imap',
    kKCProtocolTypeLDAP = 'ldap',
    kKCProtocolTypeAppleTalk = 'atlk',
    kKCProtocolTypeAFP = 'afp ',
    kKCProtocolTypeTelnet = 'teln',
};

enum {
    kKCAuthTypeNTLM = 'ntlm',
    kKCAuthTypeMSN = 'msna',
    kKCAuthTypeDPA = 'dpaa',
    kKCAuthTypeRPA = 'rpaa',
    kKCAuthTypeHTTPDigest = 'httd',
    kKCAuthTypeDefault = 'dflt',
};

extern OSStatus KCGetKeychainManagerVersion(UInt32 *returnVers) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCSetInteractionAllowed(Boolean state) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean KCIsInteractionAllowed(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCMakeKCRefFromFSSpec(FSSpec *keychainFSSpec, KCRef *keychain) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCMakeKCRefFromAlias(AliasHandle keychainAlias, KCRef *keychain) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCMakeAliasFromKCRef(KCRef keychain, AliasHandle *keychainAlias) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCReleaseKeychain(KCRef *keychain) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCGetDefaultKeychain(KCRef *keychain) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCSetDefaultKeychain(KCRef keychain) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCGetStatus(KCRef keychain, UInt32 *keychainStatus) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCGetKeychain(KCItemRef item, KCRef *keychain) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCGetKeychainName(KCRef keychain, StringPtr keychainName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt16 KCCountKeychains(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCGetIndKeychain(UInt16 index, KCRef *keychain) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCLock(KCRef keychain) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCFindGenericPassword(StringPtr serviceName, StringPtr accountName, UInt32 maxLength, void *passwordData, UInt32 *actualLength, KCItemRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCFindInternetPassword(StringPtr serverName, StringPtr securityDomain, StringPtr accountName, UInt16 port, OSType protocol, OSType authType, UInt32 maxLength, void *passwordData, UInt32 *actualLength, KCItemRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCNewItem(KCItemClass itemClass, OSType itemCreator, UInt32 length, const void *data, KCItemRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCSetAttribute(KCItemRef item, KCAttribute *attr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCGetAttribute(KCItemRef item, KCAttribute *attr, UInt32 *actualLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCSetData(KCItemRef item, UInt32 length, const void *data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCGetData(KCItemRef item, UInt32 maxLength, void *data, UInt32 *actualLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCDeleteItem(KCItemRef item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCUpdateItem(KCItemRef item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCReleaseItem(KCItemRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCCopyItem(KCItemRef item, KCRef destKeychain, KCItemRef *copy) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCFindFirstItem(KCRef keychain, const KCAttributeList *attrList, KCSearchRef *search, KCItemRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCFindNextItem(KCSearchRef search, KCItemRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCReleaseSearch(KCSearchRef *search) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __KEYCHAINCORE__ */
