/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/AE/AEMach*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __AEMACH__
#define __AEMACH__

#if defined(__has_include) && __has_include(<CarbonCore/CarbonCore.h>)
#include <CarbonCore/CarbonCore.h>
#else
#include <CoreServices/CoreServices.h>
#endif
#include <AvailabilityMacros.h>
#include <AE/AppleEvents.h>
#include <mach/message.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


enum {
    keyReplyPortAttr = 'repp',
};

enum {
    typeReplyPortAttr = keyReplyPortAttr,
};

extern mach_port_t AEGetRegisteredMachPort(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AEDecodeMessage(mach_msg_header_t *header, AppleEvent *event, AppleEvent *reply) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AEProcessMessage(mach_msg_header_t *header) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AESendMessage(const AppleEvent *event, AppleEvent *reply, AESendMode sendMode, long timeOutInTicks) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __AEMACH__ */
