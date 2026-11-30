/*
 * release105.c: include the umbrella headers of Carbon and QuickTime and
 * link the Icon Services functions (in LaunchServices from 10.5, in
 * HIServices or HIToolbox before), TickCount, the QuickTime 7 metadata
 * functions (10.4) and the 10.5 interfaces of Core Services, Carbon
 * and ApplicationServices: the Identity Services, the shared file lists,
 * the quarantine keys, the File Manager calls of 10.5, the backup
 * exclusions, the CFNetwork errors, the HIObject delegates and the
 * print dialog options. The program links against the stubs of each
 * release; it does not run.
 */
#include <Carbon/Carbon.h>
#include <QuickTime/QuickTime.h>
#include <AvailabilityMacros.h>

/* The exports of 10.4 for Intel have no GetIconRef, ReleaseIconRef and
   IsValidIconRef in HIServices. */
#if defined(__i386__) && MAC_OS_X_VERSION_MIN_REQUIRED < 1050
#define HAVE_ICONREF 0
#else
#define HAVE_ICONREF 1
#endif

/* Functions and variables that the program does not call, but must link. */
static void *volatile linked[] = {
#if HAVE_ICONREF
	(void *)GetIconRef, (void *)ReleaseIconRef, (void *)IsValidIconRef,
#endif
	(void *)TickCount,
	/* The functions in "#if !__LP64__" are not in the x86_64 libraries
	 * of Mac OS X 10.6. */
#if !__LP64__
	(void *)PlotIconRef,
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1040 && !__LP64__
	(void *)QTMetaDataRetain, (void *)QTMetaDataGetNextItem, (void *)QTAudioContextRelease,
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
	(void *)CSIdentityQueryCreateForCurrentUser, (void *)CSIdentityQueryExecute,
	(void *)CSIdentityGetFullName, (void *)CSGetLocalIdentityAuthority,
	(void *)LSSharedFileListCreate, (void *)LSSharedFileListInsertItemURL,
	(void *)&kLSSharedFileListSessionLoginItems, (void *)&kLSQuarantineTypeKey,
	(void *)LSSetItemAttribute, (void *)GetIconRefFromComponent,
	(void *)FSMoveObjectToTrashSync, (void *)FSReplaceObject, (void *)FSUnlinkObject,
	(void *)FSCopyDADiskForVolume, (void *)FSOpenOrphanResFile, (void *)FSMatchAliasBulk,
	(void *)CSBackupIsItemExcluded, (void *)KCMakeKCRefFromFSRef,
	(void *)&kCFErrorDomainCFNetwork, (void *)&kCFHTTPAuthenticationSchemeNTLM,
	(void *)HIObjectAddDelegate, (void *)&kHIDelegateAfterKey, (void *)AEProcessEvent,
	(void *)CopyEventCGEvent, (void *)HIMenuCopyFont, (void *)HIThemeGetUIFontType,
	(void *)HIWindowSetBottomBarHeight,
	(void *)OSACopySourceString,
	(void *)ASCopySourceAttributes, (void *)&kSpeechWordCallBack,
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050 && !__LP64__
	(void *)&kHIViewWindowCloseBoxID, (void *)PMShowPrintDialogWithOptions,
	(void *)GenerateMovieApertureModeDimensions,
#endif
};

/* Return 0. */
int main(void)
{
	UInt32 ticks = TickCount();

	(void)linked;
	(void)ticks;
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
	{
		CSIdentityQueryRef query = CSIdentityQueryCreateForCurrentUser(NULL);
		LSSharedFileListRef list = LSSharedFileListCreate(NULL, kLSSharedFileListRecentDocumentItems, NULL);
		Boolean byPath = false;
		CFURLRef url = CFURLCreateWithString(NULL, CFSTR("file:///tmp"), NULL);

		if (query != NULL && CSIdentityQueryExecute(query, kCSIdentityQueryGenerateUpdateEvents, NULL))
			CFRelease(query);
		if (list != NULL)
			CFRelease(list);
		if (url != NULL) {
			(void)CSBackupIsItemExcluded(url, &byPath);
			CFRelease(url);
		}
	}
#endif
	return 0;
}
