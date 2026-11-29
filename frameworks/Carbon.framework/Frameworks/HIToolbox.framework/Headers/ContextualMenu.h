/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/ContextualMenu*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __CONTEXTUALMENU__
#define __CONTEXTUALMENU__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#if !defined(__has_include) || __has_include(<AE/AE.h>)
#include <AE/AE.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif
#include <HIToolbox/Events.h>
#include <HIToolbox/Menus.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


enum {
    gestaltContextualMenuAttr = 'cmnu',
    gestaltContextualMenuUnusedBit = 0,
    gestaltContextualMenuTrapAvailable = 1,
    kCMHelpItemNoHelp = 0,
    kCMHelpItemAppleGuide = 1,
    kCMHelpItemOtherHelp = 2,
    kCMNothingSelected = 0,
    kCMMenuItemSelected = 1,
    kCMShowHelpSelected = 3,
};

extern OSStatus InitContextualMenus(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsShowContextualMenuClick(const EventRecord *inEvent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ContextualMenuSelect(MenuHandle inMenu, Point inGlobalLocation, Boolean inReserved, UInt32 inHelpType, ConstStr255Param inHelpItemString, const AEDesc *inSelection, UInt32 *outUserSelectionType, SInt16 *outMenuID, UInt16 *outMenuItem) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ProcessIsContextualMenuClient(ProcessSerialNumber *inPSN, Boolean *outIsClient) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __CONTEXTUALMENU__ */
