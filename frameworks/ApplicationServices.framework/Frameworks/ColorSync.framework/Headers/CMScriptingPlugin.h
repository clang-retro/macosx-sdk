/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/ColorSync/CMScriptingPlugin*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __CMSCRIPTINGPLUGIN__
#define __CMSCRIPTINGPLUGIN__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <ColorSync/CMTypes.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


extern CMError CMValidImage(const FSSpec *spec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetImageSpace(const FSSpec *spec, OSType *space) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMEmbedImage(const FSSpec *specFrom, const FSSpec *specInto, Boolean repl, CMProfileRef embProf) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMUnembedImage(const FSSpec *specFrom, const FSSpec *specInto, Boolean repl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMMatchImage(const FSSpec *specFrom, const FSSpec *specInto, Boolean repl, UInt32 qual, CMProfileRef srcProf, UInt32 srcIntent, CMProfileRef dstProf) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMProofImage(const FSSpec *specFrom, const FSSpec *specInto, Boolean repl, UInt32 qual, CMProfileRef srcProf, UInt32 srcIntent, CMProfileRef dstProf, CMProfileRef prfProf) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMLinkImage(const FSSpec *specFrom, const FSSpec *specInto, Boolean repl, UInt32 qual, CMProfileRef lnkProf, UInt32 lnkIntent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMCountImageProfiles(const FSSpec *spec, UInt32 *count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetIndImageProfile(const FSSpec *spec, UInt32 index, CMProfileRef *prof) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMSetIndImageProfile(const FSSpec *specFrom, const FSSpec *specInto, Boolean repl, UInt32 index, CMProfileRef prof) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __CMSCRIPTINGPLUGIN__ */
