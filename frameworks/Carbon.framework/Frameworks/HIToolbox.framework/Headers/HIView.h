/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/HIView*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __HIVIEW__
#define __HIVIEW__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#if !defined(__has_include) || __has_include(<HIServices/HIServices.h>)
#include <HIServices/HIServices.h>
#elif __has_include(<HIToolbox/HIServices.h>)
#include <HIToolbox/HIServices.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif
#include <HIToolbox/Appearance.h>
#include <HIToolbox/CarbonEvents.h>
#include <HIToolbox/CarbonEventsCore.h>
#include <HIToolbox/Controls.h>
#include <HIToolbox/HITheme.h>
#include <HIToolbox/Menus.h>
#if !defined(__has_include) || __has_include(<LaunchServices/LaunchServices.h>)
#include <LaunchServices/LaunchServices.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif
#if !defined(__has_include) || __has_include(<QD/QD.h>)
#include <QD/QD.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct HISideBinding HISideBinding;
typedef struct HIBinding HIBinding;
typedef struct HIAxisScale HIAxisScale;
typedef struct HIScaling HIScaling;
typedef struct HIAxisPosition HIAxisPosition;
typedef struct HIPositioning HIPositioning;
typedef struct HILayoutInfo HILayoutInfo;
typedef struct HIViewContentInfo HIViewContentInfo;

typedef ControlRef HIViewRef;

typedef ControlID HIViewID;

typedef ControlPartCode HIViewPartCode;

typedef ControlKind HIViewKind;

typedef ControlImageContentInfo HIViewImageContentInfo;

typedef ControlContentType HIViewImageContentType;

typedef UInt64 HIViewFeatures;

typedef UInt32 HIViewZOrderOp;

typedef struct OpaqueHIViewTrackingAreaRef *HIViewTrackingAreaRef;

typedef UInt64 HIViewTrackingAreaID;

#define kHIViewClassID CFSTR("com.apple.hiview")

enum {
    kHIViewKindSignatureApple = 'appl',
};

enum {
    kHIViewZOrderAbove = 1,
    kHIViewZOrderBelow = 2,
};

enum {
    kHIViewAttributeSendCommandToUserFocus = 1 << 0,
    kHIViewAttributeIsFieldEditor = 1 << 1,
    kHIViewSendCommandToUserFocus = 1 << 0,
};

extern const HIViewID kHIViewWindowContentID AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern const HIViewID kHIViewWindowGrowBoxID AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern const HIViewID kHIViewMenuContentID AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

typedef UInt16 HIBindingKind;

enum {
    kHILayoutBindNone = 0,
    kHILayoutBindMin = 1,
    kHILayoutBindMax = 2,
    kHILayoutBindTop = 1,
    kHILayoutBindLeft = 1,
    kHILayoutBindBottom = 2,
    kHILayoutBindRight = 2,
};

struct HISideBinding {
    HIViewRef toView;
    HIBindingKind kind;
    float offset;
};

struct HIBinding {
    HISideBinding top;
    HISideBinding left;
    HISideBinding bottom;
    HISideBinding right;
};

typedef UInt16 HIScaleKind;

enum {
    kHILayoutScaleAbsolute = 0,
};

struct HIAxisScale {
    HIViewRef toView;
    HIScaleKind kind;
    float ratio;
};

struct HIScaling {
    HIAxisScale x;
    HIAxisScale y;
};

typedef UInt16 HIPositionKind;

enum {
    kHILayoutPositionNone = 0,
    kHILayoutPositionCenter = 1,
    kHILayoutPositionMin = 2,
    kHILayoutPositionMax = 3,
    kHILayoutPositionLeft = 2,
    kHILayoutPositionRight = 3,
    kHILayoutPositionTop = 2,
    kHILayoutPositionBottom = 3,
};

struct HIAxisPosition {
    HIViewRef toView;
    HIPositionKind kind;
    float offset;
};

struct HIPositioning {
    HIAxisPosition x;
    HIAxisPosition y;
};

struct HILayoutInfo {
    UInt32 version;
    HIBinding binding;
    HIScaling scale;
    HIPositioning position;
};

enum {
    kHILayoutInfoVersionZero = 0,
};

extern HIViewRef HIViewGetRoot(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewAddSubview(HIViewRef inParent, HIViewRef inNewChild) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewRemoveFromSuperview(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern HIViewRef HIViewGetSuperview(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern HIViewRef HIViewGetFirstSubview(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern HIViewRef HIViewGetLastSubview(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern HIViewRef HIViewGetNextView(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern HIViewRef HIViewGetPreviousView(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern CFIndex HIViewCountSubviews(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIViewGetIndexedSubview(HIViewRef inView, CFIndex inSubviewIndex, HIViewRef *outSubview) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIViewSetZOrder(HIViewRef inView, HIViewZOrderOp inOp, HIViewRef inOther) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewSetVisible(HIViewRef inView, Boolean inVisible) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern Boolean HIViewIsVisible(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern Boolean HIViewIsLatentlyVisible(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIViewSetHilite(HIViewRef inView, HIViewPartCode inHilitePart) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern Boolean HIViewIsActive(HIViewRef inView, Boolean *outIsLatentActive) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIViewSetActivated(HIViewRef inView, Boolean inSetActivated) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern Boolean HIViewIsEnabled(HIViewRef inView, Boolean *outIsLatentEnabled) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIViewSetEnabled(HIViewRef inView, Boolean inSetEnabled) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern Boolean HIViewIsCompositingEnabled(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIViewSetText(HIViewRef inView, CFStringRef inText) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern CFStringRef HIViewCopyText(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern SInt32 HIViewGetValue(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIViewSetValue(HIViewRef inView, SInt32 inValue) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern SInt32 HIViewGetMinimum(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIViewSetMinimum(HIViewRef inView, SInt32 inMinimum) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern SInt32 HIViewGetMaximum(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIViewSetMaximum(HIViewRef inView, SInt32 inMaximum) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern SInt32 HIViewGetViewSize(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIViewSetViewSize(HIViewRef inView, SInt32 inViewSize) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern Boolean HIViewIsValid(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIViewSetID(HIViewRef inView, HIViewID inID) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIViewGetID(HIViewRef inView, HIViewID *outID) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIViewSetCommandID(HIViewRef inView, UInt32 inCommandID) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIViewGetCommandID(HIViewRef inView, UInt32 *outCommandID) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIViewGetKind(HIViewRef inView, HIViewKind *outViewKind) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIViewGetBounds(HIViewRef inView, HIRect *outRect) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewGetFrame(HIViewRef inView, HIRect *outRect) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewSetFrame(HIViewRef inView, const HIRect *inRect) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewMoveBy(HIViewRef inView, float inDX, float inDY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewPlaceInSuperviewAt(HIViewRef inView, float inX, float inY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewSetBoundsOrigin(HIViewRef inView, float inX, float inY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewReshapeStructure(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewRegionChanged(HIViewRef inView, HIViewPartCode inRegionCode) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HIViewCopyShape(HIViewRef inView, HIViewPartCode inPart, HIShapeRef *outShape) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIViewGetOptimalBounds(HIViewRef inView, HIRect *outBounds, float *outBaseLineOffset) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIViewGetSizeConstraints(HIViewRef inView, HISize *outMinSize, HISize *outMaxSize) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewGetViewForMouseEvent(HIViewRef inView, EventRef inEvent, HIViewRef *outView) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewClick(HIViewRef inView, EventRef inEvent) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewSimulateClick(HIViewRef inView, HIViewPartCode inPartToClick, UInt32 inModifiers, ControlPartCode *outPartClicked) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewGetPartHit(HIViewRef inView, const HIPoint *inPoint, HIViewPartCode *outPart) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewGetSubviewHit(HIViewRef inView, const HIPoint *inPoint, Boolean inDeep, HIViewRef *outView) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewNewTrackingArea(HIViewRef inView, HIShapeRef inShape, HIViewTrackingAreaID inID, HIViewTrackingAreaRef *outRef) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIViewChangeTrackingArea(HIViewTrackingAreaRef inArea, HIShapeRef inShape) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIViewGetTrackingAreaID(HIViewTrackingAreaRef inArea, HIViewTrackingAreaID *outID) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIViewDisposeTrackingArea(HIViewTrackingAreaRef inArea) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern Boolean HIViewGetNeedsDisplay(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewSetNeedsDisplay(HIViewRef inView, Boolean inNeedsDisplay) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewSetNeedsDisplayInRect(HIViewRef inView, const HIRect *inRect, Boolean inNeedsDisplay) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIViewSetNeedsDisplayInShape(HIViewRef inView, HIShapeRef inArea, Boolean inNeedsDisplay) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIViewSetNeedsDisplayInRegion(HIViewRef inView, RgnHandle inRgn, Boolean inNeedsDisplay) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewFlashDirtyArea(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewRender(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HIViewSetDrawingEnabled(HIViewRef inView, Boolean inEnabled) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern Boolean HIViewIsDrawingEnabled(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewScrollRect(HIViewRef inView, const HIRect *inRect, float inDX, float inDY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewConvertPoint(HIPoint *ioPoint, HIViewRef inSourceView, HIViewRef inDestView) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewConvertRect(HIRect *ioRect, HIViewRef inSourceView, HIViewRef inDestView) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewConvertRegion(RgnHandle ioRgn, HIViewRef inSourceView, HIViewRef inDestView) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewCreateOffscreenImage(HIViewRef inView, OptionBits inOptions, HIRect *outFrame, CGImageRef *outImage) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewDrawCGImage(CGContextRef inContext, const HIRect *inBounds, CGImageRef inImage) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewAdvanceFocus(HIViewRef inRootForFocus, EventModifiers inModifiers) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewGetFocusPart(HIViewRef inView, HIViewPartCode *outFocusPart) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern Boolean HIViewSubtreeContainsFocus(HIViewRef inSubtreeStart) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewSetNextFocus(HIViewRef inView, HIViewRef inNextFocus) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewSetFirstSubViewFocus(HIViewRef inParent, HIViewRef inSubView) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewGetLayoutInfo(HIViewRef inView, HILayoutInfo *outLayoutInfo) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HIViewSetLayoutInfo(HIViewRef inView, const HILayoutInfo *inLayoutInfo) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HIViewSuspendLayout(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HIViewResumeLayout(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern Boolean HIViewIsLayoutActive(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern Boolean HIViewIsLayoutLatentlyActive(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIViewApplyLayout(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HIViewFindByID(HIViewRef inStartView, HIViewID inID, HIViewRef *outControl) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewGetAttributes(HIViewRef inView, OptionBits *outAttrs) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewChangeAttributes(HIViewRef inView, OptionBits inAttrsToSet, OptionBits inAttrsToClear) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIViewGetFeatures(HIViewRef inView, HIViewFeatures *outFeatures) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HIViewChangeFeatures(HIViewRef inView, HIViewFeatures inFeaturesToSet, HIViewFeatures inFeaturesToClear) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern EventTargetRef HIViewGetEventTarget(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern WindowRef HIViewGetWindow(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HIGrowBoxViewSetTransparent(HIViewRef inGrowBoxView, Boolean inTransparent) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern Boolean HIGrowBoxViewIsTransparent(HIViewRef inGrowBoxView) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

enum {
    kHIScrollViewOptionsVertScroll = 1 << 0,
    kHIScrollViewOptionsHorizScroll = 1 << 1,
    kHIScrollViewOptionsAllowGrow = 1 << 2,
    kHIScrollViewValidOptions = 7,
};

typedef UInt16 HIScrollViewAction;

enum {
    kHIScrollViewScrollToTop = 1 << 0,
    kHIScrollViewScrollToBottom = 1 << 1,
    kHIScrollViewScrollToLeft = 1 << 2,
    kHIScrollViewScrollToRight = 1 << 3,
    kHIScrollViewPageUp = 1 << 4,
    kHIScrollViewPageDown = 1 << 5,
    kHIScrollViewPageLeft = 1 << 6,
    kHIScrollViewPageRight = 1 << 7,
};

extern OSStatus HIScrollViewCreate(OptionBits inOptions, HIViewRef *outView) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIScrollViewSetScrollBarAutoHide(HIViewRef inView, Boolean inAutoHide) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern Boolean HIScrollViewGetScrollBarAutoHide(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIScrollViewNavigate(HIViewRef inView, HIScrollViewAction inAction) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern Boolean HIScrollViewCanNavigate(HIViewRef inView, HIScrollViewAction inAction) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HIScrollViewSetAllowGrow(HIViewRef inView, Boolean inAllowGrow) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern Boolean HIScrollViewGetAllowGrow(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIImageViewCreate(CGImageRef inImage, HIViewRef *outControl) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIImageViewSetOpaque(HIViewRef inView, Boolean inOpaque) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern Boolean HIImageViewIsOpaque(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIImageViewSetAlpha(HIViewRef inView, float inAlpha) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern float HIImageViewGetAlpha(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIImageViewSetScaleToFit(HIViewRef inView, Boolean inScaleToFit) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern Boolean HIImageViewGetScaleToFit(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIImageViewSetImage(HIViewRef inView, CGImageRef inImage) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern CGImageRef HIImageViewCopyImage(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

enum {
    kHIComboBoxNoAttributes = 0,
    kHIComboBoxAutoCompletionAttribute = 1 << 0,
    kHIComboBoxAutoDisclosureAttribute = 1 << 1,
    kHIComboBoxAutoSortAttribute = 1 << 2,
    kHIComboBoxAutoSizeListAttribute = 1 << 3,
};

extern OSStatus HIComboBoxCreate(const HIRect *boundsRect, CFStringRef text, const ControlFontStyleRec *style, CFArrayRef list, OptionBits inAttributes, HIViewRef *outComboBox) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern ItemCount HIComboBoxGetItemCount(HIViewRef inComboBox) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIComboBoxInsertTextItemAtIndex(HIViewRef inComboBox, CFIndex inIndex, CFStringRef inText) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIComboBoxAppendTextItem(HIViewRef inComboBox, CFStringRef inText, CFIndex *outIndex) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIComboBoxCopyTextItemAtIndex(HIViewRef inComboBox, CFIndex inIndex, CFStringRef *outString) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIComboBoxRemoveItemAtIndex(HIViewRef inComboBox, CFIndex inIndex) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIComboBoxChangeAttributes(HIViewRef inComboBox, OptionBits inAttributesToSet, OptionBits inAttributesToClear) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIComboBoxGetAttributes(HIViewRef inComboBox, OptionBits *outAttributes) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern Boolean HIComboBoxIsListVisible(HIViewRef inComboBox) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIComboBoxSetListVisible(HIViewRef inComboBox, Boolean inVisible) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

enum {
    kHISearchFieldNoAttributes = 0,
    kHISearchFieldAttributesCancel = 1 << 0,
    kHISearchFieldAttributesSearchIcon = 1 << 1,
};

extern OSStatus HISearchFieldCreate(const HIRect *inBounds, OptionBits inAttributes, MenuRef inSearchMenu, CFStringRef inDescriptiveText, HIViewRef *outRef) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HISearchFieldSetSearchMenu(HIViewRef inSearchField, MenuRef inSearchMenu) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HISearchFieldGetSearchMenu(HIViewRef inSearchField, MenuRef *outSearchMenu) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HISearchFieldChangeAttributes(HIViewRef inSearchField, OptionBits inAttributesToSet, OptionBits inAttributesToClear) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HISearchFieldGetAttributes(HIViewRef inSearchField, OptionBits *outAttributes) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HISearchFieldSetDescriptiveText(HIViewRef inSearchField, CFStringRef inDescription) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HISearchFieldCopyDescriptiveText(HIViewRef inSearchField, CFStringRef *outDescription) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

typedef UInt32 HISegmentBehavior;

enum {
    kHISegmentBehaviorMomentary = 1,
    kHISegmentBehaviorRadio = 2,
    kHISegmentBehaviorToggles = 3,
    kHISegmentBehaviorSticky = 4,
};

enum {
    kHISegmentNoAttributes = 0,
    kHISegmentSendCmdToUserFocus = 1 << 0,
};

extern OSStatus HISegmentedViewCreate(const HIRect *inBounds, HIViewRef *outRef) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HISegmentedViewSetSegmentCount(HIViewRef inSegmentedView, UInt32 inSegmentCount) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern UInt32 HISegmentedViewGetSegmentCount(HIViewRef inSegmentedView) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HISegmentedViewSetSegmentBehavior(HIViewRef inSegmentedView, UInt32 inSegmentIndexOneBased, HISegmentBehavior inBehavior) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern HISegmentBehavior HISegmentedViewGetSegmentBehavior(HIViewRef inSegmentedView, UInt32 inSegmentIndexOneBased) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HISegmentedViewChangeSegmentAttributes(HIViewRef inSegmentedView, UInt32 inSegmentIndexOneBased, OptionBits inAttributesToSet, OptionBits inAttributesToClear) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OptionBits HISegmentedViewGetSegmentAttributes(HIViewRef inSegmentedView, UInt32 inSegmentIndexOneBased) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HISegmentedViewSetSegmentValue(HIViewRef inSegmentedView, UInt32 inSegmentIndexOneBased, SInt32 inValue) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern SInt32 HISegmentedViewGetSegmentValue(HIViewRef inSegmentedView, UInt32 inSegmentIndexOneBased) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HISegmentedViewSetSegmentEnabled(HIViewRef inSegmentedView, UInt32 inSegmentIndexOneBased, Boolean inEnabled) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern Boolean HISegmentedViewIsSegmentEnabled(HIViewRef inSegmentedView, UInt32 inSegmentIndexOneBased) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HISegmentedViewSetSegmentCommand(HIViewRef inSegmentedView, UInt32 inSegmentIndexOneBased, UInt32 inCommand) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern UInt32 HISegmentedViewGetSegmentCommand(HIViewRef inSegmentedView, UInt32 inSegmentIndexOneBased) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HISegmentedViewSetSegmentLabel(HIViewRef inSegmentedView, UInt32 inSegmentIndexOneBased, CFStringRef inLabel) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HISegmentedViewCopySegmentLabel(HIViewRef inSegmentedView, UInt32 inSegmentIndexOneBased, CFStringRef *outLabel) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HISegmentedViewSetSegmentContentWidth(HIViewRef inSegmentedView, UInt32 inSegmentIndexOneBased, Boolean inAutoCalculateWidth, float inWidth) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern float HISegmentedViewGetSegmentContentWidth(HIViewRef inSegmentedView, UInt32 inSegmentIndexOneBased, Boolean *outAutoCalculated) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HISegmentedViewSetSegmentImage(HIViewRef inSegmentedView, UInt32 inSegmentIndexOneBased, const HIViewImageContentInfo *inImage) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern HIViewImageContentType HISegmentedViewGetSegmentImageContentType(HIViewRef inSegmentedView, UInt32 inSegmentIndexOneBased) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HISegmentedViewCopySegmentImage(HIViewRef inSegmentedView, UInt32 inSegmentIndexOneBased, HIViewImageContentInfo *ioImage) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HIMenuGetContentView(MenuRef inMenu, ThemeMenuType inMenuType, HIViewRef *outView) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern MenuRef HIMenuViewGetMenu(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern const HIViewID kHIViewWindowCloseBoxID AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const HIViewID kHIViewWindowCollapseBoxID AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const HIViewID kHIViewWindowZoomBoxID AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const HIViewID kHIViewWindowToolbarButtonID AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const HIViewID kHIViewWindowTitleID AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const HIViewID kHIViewWindowToolbarID AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

typedef SInt16 HIViewContentType;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
struct HIViewContentInfo {
    HIViewContentType contentType;
    union {
        IconSuiteRef iconSuite;
        IconRef iconRef;
        CGImageRef imageRef;
    } u;
};
#endif

typedef HIViewContentInfo *HIViewContentInfoPtr;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 && defined(CTFONT_H_)
extern OSStatus HIViewSetTextFont(HIViewRef inView, HIViewPartCode inPart, CTFontRef inFont) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HIViewSetTextHorizontalFlush(HIViewRef inView, HIViewPartCode inPart, HIThemeTextHorizontalFlush inHFlush) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HIViewSetTextVerticalFlush(HIViewRef inView, HIViewPartCode inPart, HIThemeTextVerticalFlush inVFlush) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HIViewSetTextTruncation(HIViewRef inView, HIViewPartCode inPart, HIThemeTextTruncation inTrunc) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HIViewGetThemeTextInfo(HIViewRef inView, HIViewPartCode inPart, UInt32 inVersion, HIThemeTextInfo *outTextInfo) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HIViewTrackMouseLocation(HIViewRef inView, OptionBits inOptions, EventTimeout inTimeout, ItemCount inClientEventCount, EventTypeSpec *inClientEventList, HIPoint *outWhere, UInt32 *outModifiers, EventRef *outEvent, MouseTrackingResult *outResult) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HIViewTrackMouseShape(HIViewRef inView, HIShapeRef inShape, Boolean *ioWasInShape, OptionBits inOptions, EventTimeout inTimeout, ItemCount inClientEventCount, EventTypeSpec *inClientEventList, UInt32 *outModifiers, EventRef *outEvent, MouseTrackingResult *outResult) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HIViewSetSubviewsNeedDisplayInShape(HIViewRef inView, HIShapeRef inArea, Boolean inNeedsDisplay) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HIViewAdvanceFocusWithOptions(HIViewRef inRootForFocus, UInt32 inModifiers, OptionBits inOptions) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HIViewSetFocus(HIViewRef inView, HIViewPartCode inPart, OptionBits inOptions) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HIViewGetFocus(WindowRef inWindow, HIViewRef *outView, HIViewPartCode *outPart) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern Boolean HIViewShowsFocus(HIViewRef inView, HIViewPartCode inPart) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HIViewSetImageContent(HIViewRef inView, HIViewPartCode inPart, const HIViewContentInfo *inContent) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HIViewCopyImageContentWithSize(HIViewRef inView, HIViewPartCode inPart, ByteCount inContentSize, HIViewContentInfo *outContent) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern void HIViewRetainImageContent(const HIViewContentInfo *inContent) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern void HIViewReleaseImageContent(HIViewContentInfo *ioContent) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HIViewSetUpTextColor(HIViewRef inView, CGContextRef inContext) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HIMenuGetItemView(MenuRef inMenu, MenuItemIndex inItem, ThemeMenuType inMenuType, HIViewRef *outView) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern Boolean HIMenuItemViewGetEnclosingMenuItem(HIViewRef inItemView, MenuRef *outMenu, MenuItemIndex *outItem) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HIMenuItemViewCancelMenuTracking(HIViewRef inItemView, Boolean inImmediate, UInt32 inDismissalReason) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HIWindowSetToolbarView(WindowRef inWindow, HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HIMenuSetSelection(MenuRef inMenu, ThemeMenuType inMenuType, MenuItemIndex inItem) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HIWindowGetThemeBackground(WindowRef inWindow, ThemeBrush *outThemeBrush) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __HIVIEW__ */
