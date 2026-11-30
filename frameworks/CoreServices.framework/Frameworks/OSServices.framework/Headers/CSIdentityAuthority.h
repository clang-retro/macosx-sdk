/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/OSServices/CSIdentityAuthority*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __CSIDENTITYAUTHORITY__
#define __CSIDENTITYAUTHORITY__

#include <CarbonCore/CarbonCore.h>
#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef struct __CSIdentityAuthority *CSIdentityAuthorityRef;

extern CFTypeID CSIdentityAuthorityGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CSIdentityAuthorityRef CSGetDefaultIdentityAuthority(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CSIdentityAuthorityRef CSGetLocalIdentityAuthority(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CSIdentityAuthorityRef CSGetManagedIdentityAuthority(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CFStringRef CSIdentityAuthorityCopyLocalizedName(CSIdentityAuthorityRef authority) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __CSIDENTITYAUTHORITY__ */
