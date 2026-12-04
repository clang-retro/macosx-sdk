/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIServices/AXAttributeConstants*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __AXATTRIBUTECONSTANTS__
#define __AXATTRIBUTECONSTANTS__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


#define kAXRoleAttribute CFSTR("AXRole")

#define kAXSubroleAttribute CFSTR("AXSubrole")

#define kAXRoleDescriptionAttribute CFSTR("AXRoleDescription")

#define kAXHelpAttribute CFSTR("AXHelp")

#define kAXTitleAttribute CFSTR("AXTitle")

#define kAXValueAttribute CFSTR("AXValue")

#define kAXMinValueAttribute CFSTR("AXMinValue")

#define kAXMaxValueAttribute CFSTR("AXMaxValue")

#define kAXValueIncrementAttribute CFSTR("AXValueIncrement")

#define kAXAllowedValuesAttribute CFSTR("AXAllowedValues")

#define kAXEnabledAttribute CFSTR("AXEnabled")

#define kAXFocusedAttribute CFSTR("AXFocused")

#define kAXParentAttribute CFSTR("AXParent")

#define kAXChildrenAttribute CFSTR("AXChildren")

#define kAXSelectedChildrenAttribute CFSTR("AXSelectedChildren")

#define kAXVisibleChildrenAttribute CFSTR("AXVisibleChildren")

#define kAXWindowAttribute CFSTR("AXWindow")

#define kAXTopLevelUIElementAttribute CFSTR("AXTopLevelUIElement")

#define kAXPositionAttribute CFSTR("AXPosition")

#define kAXSizeAttribute CFSTR("AXSize")

#define kAXOrientationAttribute CFSTR("AXOrientation")

#define kAXDescriptionAttribute CFSTR("AXDescription")

#define kAXSelectedTextAttribute CFSTR("AXSelectedText")

#define kAXSelectedTextRangeAttribute CFSTR("AXSelectedTextRange")

#define kAXSelectedTextRangesAttribute CFSTR("AXSelectedTextRanges")

#define kAXVisibleCharacterRangeAttribute CFSTR("AXVisibleCharacterRange")

#define kAXNumberOfCharactersAttribute CFSTR("AXNumberOfCharacters")

#define kAXSharedTextUIElementsAttribute CFSTR("AXSharedTextUIElements")

#define kAXSharedCharacterRangeAttribute CFSTR("AXSharedCharacterRange")

#define kAXInsertionPointLineNumberAttribute CFSTR("AXInsertionPointLineNumber")

#define kAXMainAttribute CFSTR("AXMain")

#define kAXMinimizedAttribute CFSTR("AXMinimized")

#define kAXCloseButtonAttribute CFSTR("AXCloseButton")

#define kAXZoomButtonAttribute CFSTR("AXZoomButton")

#define kAXMinimizeButtonAttribute CFSTR("AXMinimizeButton")

#define kAXToolbarButtonAttribute CFSTR("AXToolbarButton")

#define kAXProxyAttribute CFSTR("AXProxy")

#define kAXGrowAreaAttribute CFSTR("AXGrowArea")

#define kAXModalAttribute CFSTR("AXModal")

#define kAXDefaultButtonAttribute CFSTR("AXDefaultButton")

#define kAXCancelButtonAttribute CFSTR("AXCancelButton")

#define kAXMenuItemCmdCharAttribute CFSTR("AXMenuItemCmdChar")

#define kAXMenuItemCmdVirtualKeyAttribute CFSTR("AXMenuItemCmdVirtualKey")

#define kAXMenuItemCmdGlyphAttribute CFSTR("AXMenuItemCmdGlyph")

#define kAXMenuItemCmdModifiersAttribute CFSTR("AXMenuItemCmdModifiers")

#define kAXMenuItemMarkCharAttribute CFSTR("AXMenuItemMarkChar")

#define kAXMenuItemPrimaryUIElementAttribute CFSTR("AXMenuItemPrimaryUIElement")

#define kAXMenuBarAttribute CFSTR("AXMenuBar")

#define kAXWindowsAttribute CFSTR("AXWindows")

#define kAXFrontmostAttribute CFSTR("AXFrontmost")

#define kAXHiddenAttribute CFSTR("AXHidden")

#define kAXMainWindowAttribute CFSTR("AXMainWindow")

#define kAXFocusedWindowAttribute CFSTR("AXFocusedWindow")

#define kAXFocusedUIElementAttribute CFSTR("AXFocusedUIElement")

#define kAXFocusedApplicationAttribute CFSTR("AXFocusedApplication")

#define kAXHeaderAttribute CFSTR("AXHeader")

#define kAXEditedAttribute CFSTR("AXEdited")

#define kAXValueWrapsAttribute CFSTR("AXValueWraps")

#define kAXTabsAttribute CFSTR("AXTabs")

#define kAXTitleUIElementAttribute CFSTR("AXTitleUIElement")

#define kAXHorizontalScrollBarAttribute CFSTR("AXHorizontalScrollBar")

#define kAXVerticalScrollBarAttribute CFSTR("AXVerticalScrollBar")

#define kAXOverflowButtonAttribute CFSTR("AXOverflowButton")

#define kAXFilenameAttribute CFSTR("AXFilename")

#define kAXExpandedAttribute CFSTR("AXExpanded")

#define kAXSelectedAttribute CFSTR("AXSelected")

#define kAXSplittersAttribute CFSTR("AXSplitters")

#define kAXNextContentsAttribute CFSTR("AXNextContents")

#define kAXDocumentAttribute CFSTR("AXDocument")

#define kAXDecrementButtonAttribute CFSTR("AXDecrementButton")

#define kAXIncrementButtonAttribute CFSTR("AXIncrementButton")

#define kAXPreviousContentsAttribute CFSTR("AXPreviousContents")

#define kAXContentsAttribute CFSTR("AXContents")

#define kAXIncrementorAttribute CFSTR("AXIncrementor")

#define kAXHourFieldAttribute CFSTR("AXHourField")

#define kAXMinuteFieldAttribute CFSTR("AXMinuteField")

#define kAXSecondFieldAttribute CFSTR("AXSecondField")

#define kAXAMPMFieldAttribute CFSTR("AXAMPMField")

#define kAXDayFieldAttribute CFSTR("AXDayField")

#define kAXMonthFieldAttribute CFSTR("AXMonthField")

#define kAXYearFieldAttribute CFSTR("AXYearField")

#define kAXColumnTitleAttribute CFSTR("AXColumnTitles")

#define kAXURLAttribute CFSTR("AXURL")

#define kAXLabelUIElementsAttribute CFSTR("AXLabelUIElements")

#define kAXLabelValueAttribute CFSTR("AXLabelValue")

#define kAXShownMenuUIElementAttribute CFSTR("AXShownMenuUIElement")

#define kAXServesAsTitleForUIElementsAttribute CFSTR("AXServesAsTitleForUIElements")

#define kAXLinkedUIElementsAttribute CFSTR("AXLinkedUIElements")

#define kAXRowsAttribute CFSTR("AXRows")

#define kAXVisibleRowsAttribute CFSTR("AXVisibleRows")

#define kAXSelectedRowsAttribute CFSTR("AXSelectedRows")

#define kAXColumnsAttribute CFSTR("AXColumns")

#define kAXVisibleColumnsAttribute CFSTR("AXVisibleColumns")

#define kAXSelectedColumnsAttribute CFSTR("AXSelectedColumns")

#define kAXSortDirectionAttribute CFSTR("AXSortDirection")

#define kAXIndexAttribute CFSTR("AXIndex")

#define kAXDisclosingAttribute CFSTR("AXDisclosing")

#define kAXDisclosedRowsAttribute CFSTR("AXDisclosedRows")

#define kAXDisclosedByRowAttribute CFSTR("AXDisclosedByRow")

#define kAXDisclosureLevelAttribute CFSTR("AXDisclosureLevel")

#define kAXMatteHoleAttribute CFSTR("AXMatteHole")

#define kAXMatteContentUIElementAttribute CFSTR("AXMatteContentUIElement")

#define kAXMarkerUIElementsAttribute CFSTR("AXMarkerUIElements")

#define kAXUnitsAttribute CFSTR("AXUnits")

#define kAXUnitDescriptionAttribute CFSTR("AXUnitDescription")

#define kAXMarkerTypeAttribute CFSTR("AXMarkerType")

#define kAXMarkerTypeDescriptionAttribute CFSTR("AXMarkerTypeDescription")

#define kAXIsApplicationRunningAttribute CFSTR("AXIsApplicationRunning")

#define kAXSearchButtonAttribute CFSTR("AXSearchButton")

#define kAXClearButtonAttribute CFSTR("AXClearButton")

#define kAXLineForIndexParameterizedAttribute CFSTR("AXLineForIndex")

#define kAXRangeForLineParameterizedAttribute CFSTR("AXRangeForLine")

#define kAXStringForRangeParameterizedAttribute CFSTR("AXStringForRange")

#define kAXRangeForPositionParameterizedAttribute CFSTR("AXRangeForPosition")

#define kAXRangeForIndexParameterizedAttribute CFSTR("AXRangeForIndex")

#define kAXBoundsForRangeParameterizedAttribute CFSTR("AXBoundsForRange")

#define kAXRTFForRangeParameterizedAttribute CFSTR("AXRTFForRange")

#define kAXAttributedStringForRangeParameterizedAttribute CFSTR("AXAttributedStringForRange")

#define kAXStyleRangeForIndexParameterizedAttribute CFSTR("AXStyleRangeForIndex")

extern const CFStringRef kAXFontTextAttribute AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kAXForegroundColorTextAttribute AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kAXForegoundColorTextAttribute AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kAXBackgroundColorTextAttribute AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kAXUnderlineColorTextAttribute AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kAXStrikethroughColorTextAttribute AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kAXUnderlineTextAttribute AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kAXSuperscriptTextAttribute AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kAXStrikethroughTextAttribute AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kAXShadowTextAttribute AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kAXAttachmentTextAttribute AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kAXLinkTextAttribute AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kAXNaturalLanguageTextAttribute AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kAXReplacementStringTextAttribute AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kAXMisspelledTextAttribute AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
extern CFStringRef kAXAutocorrectedTextAttribute AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

extern const CFStringRef kAXFontNameKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kAXFontFamilyKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kAXVisibleNameKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kAXFontSizeKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

typedef UInt32 AXUnderlineStyle;

enum {
    kAXUnderlineStyleNone = 0,
    kAXUnderlineStyleSingle = 1,
    kAXUnderlineStyleThick = 2,
    kAXUnderlineStyleDouble = 9,
};

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __AXATTRIBUTECONSTANTS__ */
