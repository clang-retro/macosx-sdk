/*
 * OBEXBluetooth.h: OBEX sessions over Bluetooth RFCOMM channels (C
 * interface).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#ifndef __IOBLUETOOTH_OBEXBLUETOOTH_H__
#define __IOBLUETOOTH_OBEXBLUETOOTH_H__

#include <IOBluetooth/OBEX.h>
#include <IOBluetooth/IOBluetoothUserLib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Called when the transport connection of a session is open, or failed. */
typedef void (*IOBluetoothOBEXSessionOpenConnectionCallback)(OBEXSessionRef session, OBEXError status,
                                                             void *refCon);

/* Make a client session for a service record of a remote OBEX service. */
extern OBEXError IOBluetoothOBEXSessionCreateWithIOBluetoothSDPServiceRecordRef(
	IOBluetoothSDPServiceRecordRef inSDPServiceRecordRef, OBEXSessionRef *outSessionRef);
/* Make a client session for an RFCOMM channel of a remote device. */
extern OBEXError IOBluetoothOBEXSessionCreateWithIOBluetoothDeviceRefAndChannelNumber(
	IOBluetoothDeviceRef inDeviceRef, BluetoothRFCOMMChannelID inChannelID, OBEXSessionRef *outSessionRef);
/* Make a server session for an incoming RFCOMM channel. */
extern OBEXError IOBluetoothOBEXSessionCreateWithIncomingIOBluetoothRFCOMMChannel(
	IOBluetoothRFCOMMChannelRef inRFCOMMChannelRef, OBEXSessionEventCallback inCallback, void *inUserRefCon,
	OBEXSessionRef *outServerSessionRef);
/* Open the transport connection (the RFCOMM channel) of a client session. */
extern OBEXError IOBluetoothOBEXSessionOpenTransportConnection(OBEXSessionRef inSessionRef,
	IOBluetoothOBEXSessionOpenConnectionCallback inCallback, void *inUserRefCon);

#ifdef __cplusplus
}
#endif

#endif
