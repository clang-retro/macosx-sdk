/*
 * carbon105.c: take the address of the Carbon functions that the headers
 * of Mac OS X 10.5 to 10.7 declare to close the gaps of the parity
 * measurement (and the QuickTime and Core Services functions of 10.5), so
 * that the program links against the stubs of Carbon, QuickTime and Core
 * Services.
 * The functions that only the 32-bit libraries export are for 32-bit code.
 */
#include <Carbon/Carbon.h>
#include <QuickTime/QuickTime.h>

/* Return 0 when the program has the address of each function. */
int main(void)
{
	void *functions[] = {
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
		(void *)HICocoaViewCreate,
		(void *)HICocoaViewGetView,
		(void *)HICocoaViewSetView,
		(void *)HIDictionaryWindowShow,
		(void *)HIMenuItemViewCancelMenuTracking,
		(void *)HIMenuItemViewGetEnclosingMenuItem,
		(void *)HIMenuSetSelection,
		(void *)HIObjectGetEventHandlerObject,
		(void *)HIThemeGetTextColorForThemeBrush,
		(void *)HIViewGetFocus,
		(void *)HIViewGetThemeTextInfo,
		(void *)HIViewSetFocus,
		(void *)HIViewSetSubviewsNeedDisplayInShape,
		(void *)HIViewSetTextFont,
		(void *)HIViewSetTextHorizontalFlush,
		(void *)HIViewSetTextTruncation,
		(void *)HIViewSetTextVerticalFlush,
#if !__LP64__
		(void *)HIApplicationCreateDockTileContext,
		(void *)HIApplicationGetFocus,
		(void *)HIImageViewGetAutoTransform,
		(void *)HIImageViewSetAutoTransform,
		(void *)HIMenuCopyItemViewClass,
		(void *)HIMenuGetItemView,
		(void *)HIMenuSetItemViewClass,
		(void *)HISliderGetThumbOrientation,
		(void *)HISliderGetTickMarkCount,
		(void *)HISliderSetThumbOrientation,
		(void *)HISliderSetTickMarkCount,
		(void *)HIToolbarItemCopyIconRef,
		(void *)HIViewAdvanceFocusWithOptions,
		(void *)HIViewCopyImageContentWithSize,
		(void *)HIViewDrawNSImage,
		(void *)HIViewReleaseImageContent,
		(void *)HIViewRetainImageContent,
		(void *)HIViewSetImageContent,
		(void *)HIViewSetUpTextColor,
		(void *)HIViewShowsFocus,
		(void *)HIViewTrackMouseLocation,
		(void *)HIViewTrackMouseShape,
		(void *)HIWindowConstrain,
		(void *)HIWindowCreateCollapsedDockTileContext,
		(void *)HIWindowGetThemeBackground,
		(void *)HIWindowReleaseCollapsedDockTileContext,
		(void *)HIWindowSetToolbarView,
		(void *)RemoveStandardEventHandler,
		(void *)TXNShowOffset,
#endif
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
		(void *)PBFSCopyFileSync,
		(void *)PBFSCopyFileAsync,
		(void *)PBFlushVolumeSync,
		(void *)PBFlushVolumeAsync,
		(void *)GetFolderNameUnicode,
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050 && MAC_OS_X_VERSION_MAX_ALLOWED < 1060
		(void *)MDLineageCreate,
		(void *)MDLineageSetOnFile,
		(void *)MDLineageCopyLeafDescendants,
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050 && !__LP64__
		(void *)QTAudioContextRegisterInsert,
		(void *)SCAudioFillBuffer,
		(void *)SCAudioReset,
		(void *)TCFrameNumberToTimeCodeCounter,
		(void *)TCFrameNumberToTimeCodeTime,
		(void *)TCGetCurrentFrameAndTimeCodeDef,
		(void *)TCGetFrameAndTimeCodeDefAtTime,
		(void *)TCTimeCodeCounterToFrameNumber,
		(void *)TCTimeCodeCounterToString,
		(void *)TCTimeCodeTimeToFrameNumber,
		(void *)TCTimeCodeTimeToString,
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1060
		(void *)AHRegisterHelpBookWithURL,
		(void *)OSACopyScript,
		(void *)OSAGetScriptDataFromURL,
		(void *)OSALoadScriptData,
#if !__LP64__
		(void *)HIWindowCopyColorSpace,
		(void *)HIWindowGetDepth,
		(void *)HIWindowIsOnActiveSpace,
		(void *)HIWindowSetColorSpace,
		(void *)HIWindowSetDepth,
#endif
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1070 && !__LP64__
		(void *)HIWindowIsFullScreen,
		(void *)HIWindowToggleFullScreen,
#endif
		(void *)0
	};

	return functions[0] == (void *)0 && sizeof functions == sizeof (void *) ? 1 : 0;
}
