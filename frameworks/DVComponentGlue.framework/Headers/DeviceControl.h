/*
 * DeviceControl.h: the Device Control component of DV devices. A
 * program sends AV/C commands (for example, play and stop) to a DV
 * camera or deck through it.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QuickTime DV and FireWire documentation.
 */
#ifndef __DEVICECONTROL__
#define __DEVICECONTROL__

#include <Carbon/Carbon.h>
#include <QuickTime/QuickTime.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

/* The function that gets the response to an AV/C command. */
typedef UInt32 (*DCResponseHandler)(UInt32 fwCommandObjectID, Ptr responseBuffer, UInt32 responseLength);

/* An AV/C command and the buffer for its response. */
struct DVCTransactionParams {
	Ptr commandBufferPtr;
	UInt32 commandLength;
	Ptr responseBufferPtr;
	UInt32 responseBufferSize;
	DCResponseHandler *responseHandler;
};
typedef struct DVCTransactionParams DVCTransactionParams;

/* Sends the AV/C command of params to the device and gets the response. */
extern ComponentResult DeviceControlDoAVCTransaction(ComponentInstance instance, DVCTransactionParams *params);

/* The selector of the component call. */
enum {
	kDeviceControlDoAVCTransactionSelect = 1
};

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __DEVICECONTROL__ */
