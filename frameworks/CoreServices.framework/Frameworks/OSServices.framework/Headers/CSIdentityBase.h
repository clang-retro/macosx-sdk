/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/OSServices/CSIdentityBase*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __CSIDENTITYBASE__
#define __CSIDENTITYBASE__

#include <CarbonCore/CarbonCore.h>
#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


extern const CFStringRef kCSIdentityErrorDomain AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

enum {
    kCSIdentityUnknownAuthorityErr = -1,
    kCSIdentityAuthorityNotAccessibleErr = -2,
    kCSIdentityPermissionErr = -3,
    kCSIdentityDeletedErr = -4,
    kCSIdentityInvalidFullNameErr = -5,
    kCSIdentityDuplicateFullNameErr = -6,
    kCSIdentityInvalidPosixNameErr = -7,
    kCSIdentityDuplicatePosixNameErr = -8,
};

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __CSIDENTITYBASE__ */
