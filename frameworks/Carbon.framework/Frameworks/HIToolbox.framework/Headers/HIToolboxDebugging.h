/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/HIToolboxDebugging*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __HITOOLBOXDEBUGGING__
#define __HITOOLBOXDEBUGGING__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <HIToolbox/CarbonEventsCore.h>
#include <HIToolbox/Controls.h>
#include <HIToolbox/Menus.h>
#if !defined(__has_include) || __has_include(<QD/QD.h>)
#include <QD/QD.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


extern void DebugPrintWindowList(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DebugPrintWindow(WindowRef windowRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DebugFlashWindowVisRgn(WindowRef windowRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DebugFlashWindowUpdateRgn(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DebugPrintMenuList(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DebugPrintMenu(MenuRef inMenu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DebugPrintMenuItem(MenuRef inMenu, MenuItemIndex inItem) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DebugPrintControlHierarchy(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void DebugPrintControl(ControlRef inControl) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void DebugPrintDialogInfo(DialogRef inDialog) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void DebugPrintEventQueue(EventQueueRef inQueue) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void DebugPrintMainEventQueue(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void DebugPrintEvent(EventRef inEvent) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void DebugSetEventTraceEnabled(Boolean inEnabled) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus DebugTraceEventByName(CFStringRef eventName, Boolean trace) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus DebugTraceEvent(OSType inEventClass, UInt32 inEventKind, Boolean inTrace) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void DebugPrintTracedEvents(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __HITOOLBOXDEBUGGING__ */
