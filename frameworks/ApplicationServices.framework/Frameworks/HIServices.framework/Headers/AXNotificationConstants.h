/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIServices/AXNotificationConstants*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __AXNOTIFICATIONCONSTANTS__
#define __AXNOTIFICATIONCONSTANTS__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


#define kAXMainWindowChangedNotification CFSTR("AXMainWindowChanged")

#define kAXFocusedWindowChangedNotification CFSTR("AXFocusedWindowChanged")

#define kAXFocusedUIElementChangedNotification CFSTR("AXFocusedUIElementChanged")

#define kAXApplicationActivatedNotification CFSTR("AXApplicationActivated")

#define kAXApplicationDeactivatedNotification CFSTR("AXApplicationDeactivated")

#define kAXApplicationHiddenNotification CFSTR("AXApplicationHidden")

#define kAXApplicationShownNotification CFSTR("AXApplicationShown")

#define kAXWindowCreatedNotification CFSTR("AXWindowCreated")

#define kAXWindowMovedNotification CFSTR("AXWindowMoved")

#define kAXWindowResizedNotification CFSTR("AXWindowResized")

#define kAXWindowMiniaturizedNotification CFSTR("AXWindowMiniaturized")

#define kAXWindowDeminiaturizedNotification CFSTR("AXWindowDeminiaturized")

#define kAXDrawerCreatedNotification CFSTR("AXDrawerCreated")

#define kAXSheetCreatedNotification CFSTR("AXSheetCreated")

#define kAXUIElementDestroyedNotification CFSTR("AXUIElementDestroyed")

#define kAXValueChangedNotification CFSTR("AXValueChanged")

#define kAXTitleChangedNotification CFSTR("AXTitleChanged")

#define kAXResizedNotification CFSTR("AXResized")

#define kAXMovedNotification CFSTR("AXMoved")

#define kAXCreatedNotification CFSTR("AXCreated")

#define kAXHelpTagCreatedNotification CFSTR("AXHelpTagCreated")

#define kAXSelectedTextChangedNotification CFSTR("AXSelectedTextChanged")

#define kAXRowCountChangedNotification CFSTR("AXRowCountChanged")

#define kAXSelectedChildrenChangedNotification CFSTR("AXSelectedChildrenChanged")

#define kAXSelectedRowsChangedNotification CFSTR("AXSelectedRowsChanged")

#define kAXSelectedColumnsChangedNotification CFSTR("AXSelectedColumnsChanged")

#define kAXMenuOpenedNotification CFSTR("AXMenuOpened")

#define kAXMenuClosedNotification CFSTR("AXMenuClosed")

#define kAXMenuItemSelectedNotification CFSTR("AXMenuItemSelected")

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __AXNOTIFICATIONCONSTANTS__ */
