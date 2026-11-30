/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/BackupCore*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __BACKUPCORE__
#define __BACKUPCORE__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


extern OSStatus CSBackupSetItemExcluded(CFURLRef item, Boolean exclude, Boolean excludeByPath) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern Boolean CSBackupIsItemExcluded(CFURLRef item, Boolean *excludeByPath) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __BACKUPCORE__ */
