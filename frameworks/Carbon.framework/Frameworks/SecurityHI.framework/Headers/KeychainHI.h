/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/SecurityHI/KeychainHI*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __KEYCHAINHI__
#define __KEYCHAINHI__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


extern OSStatus KCAddAppleSharePassword(AFPServerSignature *serverSignature, StringPtr serverAddress, StringPtr serverName, StringPtr volumeName, StringPtr accountName, UInt32 passwordLength, const void *passwordData, KCItemRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCAddInternetPasswordWithPath(StringPtr serverName, StringPtr securityDomain, StringPtr accountName, StringPtr path, UInt16 port, OSType protocol, OSType authType, UInt32 passwordLength, const void *passwordData, KCItemRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus kcunlock(KCRef keychain, const char *password) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus kccreatekeychain(const char *password, KCRef *keychain) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus kcaddapplesharepassword(AFPServerSignature *serverSignature, const char *serverAddress, const char *serverName, const char *volumeName, const char *accountName, UInt32 passwordLength, const void *passwordData, KCItemRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus kcaddinternetpassword(const char *serverName, const char *securityDomain, const char *accountName, UInt16 port, OSType protocol, OSType authType, UInt32 passwordLength, const void *passwordData, KCItemRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus kcaddinternetpasswordwithpath(const char *serverName, const char *securityDomain, const char *accountName, const char *path, UInt16 port, OSType protocol, OSType authType, UInt32 passwordLength, const void *passwordData, KCItemRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus kcaddgenericpassword(const char *serviceName, const char *accountName, UInt32 passwordLength, const void *passwordData, KCItemRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCUnlock(KCRef keychain, StringPtr password) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCCreateKeychain(StringPtr password, KCRef *keychain) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCChangeSettings(KCRef keychain) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCAddGenericPassword(StringPtr serviceName, StringPtr accountName, UInt32 passwordLength, const void *passwordData, KCItemRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCAddInternetPassword(StringPtr serverName, StringPtr securityDomain, StringPtr accountName, UInt16 port, OSType protocol, OSType authType, UInt32 passwordLength, const void *passwordData, KCItemRef *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus KCAddItem(KCItemRef item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __KEYCHAINHI__ */
