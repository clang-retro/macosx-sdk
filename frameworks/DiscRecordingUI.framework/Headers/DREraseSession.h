/*
 * DREraseSession.h: the C interface of the erase setup and erase
 * progress dialogs (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording UI documentation.
 */
#ifndef _H_DREraseSession
#define _H_DREraseSession

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>
#include <DiscRecording/DiscRecording.h>

#ifdef __cplusplus
extern "C" {
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
typedef struct __DREraseSession *DREraseSessionRef;

/* The results of the setup dialog. */
enum {
	kDREraseSessionOK = 1,
	kDREraseSessionCancel = 0
};

/* The options of the setup dialog. */
typedef UInt32 DREraseSessionSetupDialogOptionFlags;
enum {
	kDREraseSessionSetupDialogDefaultOptions = 0x00000000,
	kDREraseSessionSetupDialogDontHandleReservations = 0x00000001
};

enum {
	kDREraseSessionSetupDialogOptionsCurrentVersion = 1
};

typedef struct DREraseSessionSetupDialogOptions {
	UInt32 version;
	DREraseSessionSetupDialogOptionFlags dialogOptionFlags;
} DREraseSessionSetupDialogOptions;

/* The callbacks of the setup dialog. */
typedef Boolean (*DREraseSessionDeviceCheckProcPtr)(DREraseSessionRef eraseSession, DRDeviceRef device);
typedef Boolean (*DREraseSessionMediaCheckProcPtr)(DREraseSessionRef eraseSession, DRDeviceRef device,
                                                   CFStringRef *prompt);
typedef void (*DREraseSessionDeviceSelectionNotificationProcPtr)(DREraseSessionRef eraseSession, DRDeviceRef device);

enum {
	kDREraseSessionSetupCallbacksCurrentVersion = 1
};

typedef struct DREraseSessionSetupCallbacks {
	UInt32 version;
	DREraseSessionDeviceCheckProcPtr deviceShouldBeTarget;
	DREraseSessionMediaCheckProcPtr containsSuitableMedia;
	DREraseSessionDeviceSelectionNotificationProcPtr deviceSelectionChanged;
} DREraseSessionSetupCallbacks;

/* The options of the progress dialog. */
typedef UInt32 DREraseProgressDialogOptionFlags;
enum {
	kDREraseProgressSetupDialogDefaultOptions = 0x00000000
};

enum {
	kDREraseProgressDialogOptionsCurrentVersion = 1
};

typedef struct DREraseSessionProgressDialogOptions {
	UInt32 version;
	DREraseProgressDialogOptionFlags dialogOptionFlags;
	CFStringRef description;
} DREraseSessionProgressDialogOptions;

/* The callbacks of the progress dialog. */
typedef void (*DREraseSessionProgressBeginNotificationProcPtr)(DREraseSessionRef eraseSession);
typedef void (*DREraseSessionProgressFinishNotificationProcPtr)(DREraseSessionRef eraseSession);
typedef Boolean (*DREraseSessionEraseCompleteProcPtr)(DREraseSessionRef eraseSession, DREraseRef erase);

enum {
	kDREraseSessionProgressCallbacksCurrentVersion = 1
};

typedef struct DREraseSessionProgressCallbacks {
	UInt32 version;
	DREraseSessionProgressBeginNotificationProcPtr progressWillBegin;
	DREraseSessionProgressFinishNotificationProcPtr progressDidFinish;
	DREraseSessionEraseCompleteProcPtr eraseDidFinish;
} DREraseSessionProgressCallbacks;

extern CFTypeID DREraseSessionGetTypeID(void);
extern DREraseSessionRef DREraseSessionCreate(void);
extern void DREraseSessionSetErase(DREraseSessionRef eraseSession, DREraseRef erase);
extern DREraseRef DREraseSessionGetErase(DREraseSessionRef eraseSession);
/* Show the setup dialog modally. Return kDREraseSessionOK or kDREraseSessionCancel. */
extern SInt8 DREraseSessionSetupDialog(DREraseSessionRef eraseSession, DREraseSessionSetupDialogOptions *options,
                                       DREraseSessionSetupCallbacks *setupCallbacks);
/* Start the erase and show its progress. */
extern void DREraseSessionBeginProgressDialog(DREraseSessionRef eraseSession,
                                              DREraseSessionProgressDialogOptions *options,
                                              DREraseSessionProgressCallbacks *progressCallbacks);
#endif

#ifdef __cplusplus
}
#endif

#endif
