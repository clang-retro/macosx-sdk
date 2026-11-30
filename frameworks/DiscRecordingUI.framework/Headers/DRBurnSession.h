/*
 * DRBurnSession.h: the C interface of the burn setup and burn progress
 * dialogs (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording UI documentation.
 */
#ifndef _H_DRBurnSession
#define _H_DRBurnSession

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>
#include <DiscRecording/DiscRecording.h>

#ifdef __cplusplus
extern "C" {
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
typedef struct __DRBurnSession *DRBurnSessionRef;

/* The results of the setup dialog. */
enum {
	kDRBurnSessionOK = 1,
	kDRBurnSessionCancel = 0
};

/* The options of the setup dialog. */
typedef UInt32 DRBurnSessionSetupDialogOptionFlags;
enum {
	kDRBurnSessionSetupDialogDefaultOptions = 0x00000000,
	kDRBurnSessionSetupDialogForceClosedDiscs = 0x00000001,
	kDRBurnSessionSetupDialogDontHandleReservations = 0x00000002,
	kDRBurnSessionSetupDialogAllowTestBurns = 0x80000004
};

enum {
	kDRBurnSessionSetupDialogOptionsCurrentVersion = 1
};

typedef struct DRBurnSessionSetupDialogOptions {
	UInt32 version;
	DRBurnSessionSetupDialogOptionFlags dialogOptionFlags;
	CFStringRef defaultButtonTitle;
} DRBurnSessionSetupDialogOptions;

/* The callbacks of the setup dialog. */
typedef Boolean (*DRBurnSessionDeviceCheckProcPtr)(DRBurnSessionRef burnSession, DRDeviceRef device);
typedef Boolean (*DRBurnSessionMediaCheckProcPtr)(DRBurnSessionRef burnSession, DRDeviceRef device,
                                                  CFStringRef *prompt);
typedef void (*DRBurnSessionDeviceSelectionNotificationProcPtr)(DRBurnSessionRef burnSession, DRDeviceRef device);

enum {
	kDRBurnSessionSetupCallbacksCurrentVersion = 1
};

typedef struct DRBurnSessionSetupCallbacks {
	UInt32 version;
	DRBurnSessionDeviceCheckProcPtr deviceShouldBeTarget;
	DRBurnSessionMediaCheckProcPtr containsSuitableMedia;
	DRBurnSessionDeviceSelectionNotificationProcPtr deviceSelectionChanged;
} DRBurnSessionSetupCallbacks;

/* The options of the progress dialog. */
typedef UInt32 DRBurnProgressDialogOptionFlags;
enum {
	kDRBurnProgressSetupDialogDefaultOptions = 0x00000000
};

enum {
	kDRBurnProgressDialogOptionsCurrentVersion = 1
};

typedef struct DRBurnSessionProgressDialogOptions {
	UInt32 version;
	DRBurnProgressDialogOptionFlags dialogOptionFlags;
	CFStringRef description;
} DRBurnSessionProgressDialogOptions;

/* The callbacks of the progress dialog. */
typedef void (*DRBurnSessionProgressBeginNotificationProcPtr)(DRBurnSessionRef burnSession);
typedef void (*DRBurnSessionProgressFinishNotificationProcPtr)(DRBurnSessionRef burnSession);
typedef Boolean (*DRBurnSessionBurnCompleteProcPtr)(DRBurnSessionRef burnSession, DRBurnRef burn);

enum {
	kDRBurnSessionProgressCallbacksCurrentVersion = 1
};

typedef struct DRBurnSessionProgressCallbacks {
	UInt32 version;
	DRBurnSessionProgressBeginNotificationProcPtr progressWillBegin;
	DRBurnSessionProgressFinishNotificationProcPtr progressDidFinish;
	DRBurnSessionBurnCompleteProcPtr burnDidFinish;
} DRBurnSessionProgressCallbacks;

extern CFTypeID DRBurnSessionGetTypeID(void);
extern DRBurnSessionRef DRBurnSessionCreate(void);
extern void DRBurnSessionSetBurn(DRBurnSessionRef burnSession, DRBurnRef burn);
extern DRBurnRef DRBurnSessionGetBurn(DRBurnSessionRef burnSession);
/* Show the setup dialog modally. Return kDRBurnSessionOK or kDRBurnSessionCancel. */
extern SInt8 DRBurnSessionSetupDialog(DRBurnSessionRef burnSession, DRBurnSessionSetupDialogOptions *options,
                                      DRBurnSessionSetupCallbacks *setupCallbacks);
/* Start the burn of the layout and show its progress. */
extern void DRBurnSessionBeginProgressDialog(DRBurnSessionRef burnSession, CFTypeRef layout,
                                             DRBurnSessionProgressDialogOptions *options,
                                             DRBurnSessionProgressCallbacks *progressCallbacks);
#endif

#ifdef __cplusplus
}
#endif

#endif
