/*
 * ICD_ScannerCalls.h: the interface of an Image Capture scanner module.
 * The module fills in gICDScannerCallbackFunctions with its functions
 * and calls ICD_ScannerMain. Image Capture then calls the functions to
 * open the device, manage scan sessions and scan.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Capture device module documentation.
 */
#ifndef __ICD_ScannerCalls__
#define __ICD_ScannerCalls__

#include <Carbon/Carbon.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

/* The kinds of data that ICD_ScannerReadFileData reads. */
enum {
	kICS_FileData = 'file',
	kICS_ThumbnailData = 'thum',
	kICS_MetaData = 'meta'
};

/* The information about one object of a scanner module. */
struct ScannerObjectInfo {
	ICAObject icaObject;
	UInt32 reserved;
	ICAObjectInfo icaObjectInfo;
	UInt32 uniqueID;
	UInt64 uniqueIDFireWire;
	UInt32 thumbnailSize;
	UInt32 dataSize;
	UInt32 dataWidth;
	UInt32 dataHeight;
	UInt8 name[32];
	UInt8 creationDate[20];
	UInt32 flags;
	Ptr privateData;
};
typedef struct ScannerObjectInfo ScannerObjectInfo;

/* The parameter block of ICD_ScannerGetPropertyData. */
struct ICD_ScannerGetPropertyDataPB {
	ICDHeader header;
	ICAObject parentObject;
	ICAObjectInfo parentObjectInfo;
	ICAConnectionID connectionID;
	ICAProperty property;
	ICAPropertyInfo propertyInfo;
	UInt32 startByte;
	UInt32 requestedSize;
	void *dataPtr;
	UInt32 actualSize;
	OSType dataType;
};
typedef struct ICD_ScannerGetPropertyDataPB ICD_ScannerGetPropertyDataPB;

/* The parameter block of ICD_ScannerSetPropertyData. */
struct ICD_ScannerSetPropertyDataPB {
	ICDHeader header;
	ICAObject parentObject;
	ICAObjectInfo parentObjectInfo;
	ICAConnectionID connectionID;
	ICAProperty property;
	ICAPropertyInfo propertyInfo;
	UInt32 startByte;
	void *dataPtr;
	UInt32 dataSize;
	UInt32 totalDataSize;
	OSType dataType;
};
typedef struct ICD_ScannerSetPropertyDataPB ICD_ScannerSetPropertyDataPB;

/* The parameter block of ICD_ScannerSendMessage. */
struct ICD_ScannerObjectSendMessagePB {
	ICDHeader header;
	ICAObject object;
	ICAObjectInfo objectInfo;
	ICAConnectionID connectionID;
	ICAMessage message;
	UInt32 totalDataSize;
	UInt32 result;
};
typedef struct ICD_ScannerObjectSendMessagePB ICD_ScannerObjectSendMessagePB;

/* The parameter block of ICD_ScannerOpenSession. */
struct ICD_ScannerOpenSessionPB {
	ICDHeader header;
	ICAObject object;
	ICAObjectInfo objectInfo;
	ICAConnectionID connectionID;
	ICAScannerSessionID sessionID;
};
typedef struct ICD_ScannerOpenSessionPB ICD_ScannerOpenSessionPB;

/* The parameter block of ICD_ScannerCloseSession. */
struct ICD_ScannerCloseSessionPB {
	ICDHeader header;
	ICAObject object;
	ICAObjectInfo objectInfo;
	ICAConnectionID connectionID;
	ICAScannerSessionID sessionID;
};
typedef struct ICD_ScannerCloseSessionPB ICD_ScannerCloseSessionPB;

/* The parameter block of ICD_ScannerInitialize. */
struct ICD_ScannerInitializePB {
	ICDHeader header;
	ICAObject object;
	ICAObjectInfo objectInfo;
	ICAConnectionID connectionID;
	ICAScannerSessionID sessionID;
};
typedef struct ICD_ScannerInitializePB ICD_ScannerInitializePB;

/* The parameter block of ICD_ScannerGetParameters. */
struct ICD_ScannerGetParametersPB {
	ICDHeader header;
	ICAObject object;
	ICAObjectInfo objectInfo;
	ICAConnectionID connectionID;
	ICAScannerSessionID sessionID;
	CFMutableDictionaryRef theDict;
};
typedef struct ICD_ScannerGetParametersPB ICD_ScannerGetParametersPB;

/* The parameter block of ICD_ScannerSetParameters. */
struct ICD_ScannerSetParametersPB {
	ICDHeader header;
	ICAObject object;
	ICAObjectInfo objectInfo;
	ICAConnectionID connectionID;
	ICAScannerSessionID sessionID;
	CFMutableDictionaryRef theDict;
};
typedef struct ICD_ScannerSetParametersPB ICD_ScannerSetParametersPB;

/* The parameter block of ICD_ScannerStatus. */
struct ICD_ScannerStatusPB {
	ICDHeader header;
	ICAObject object;
	ICAObjectInfo objectInfo;
	ICAConnectionID connectionID;
	ICAScannerSessionID sessionID;
	UInt32 status;
};
typedef struct ICD_ScannerStatusPB ICD_ScannerStatusPB;

/* The parameter block of ICD_ScannerStart. */
struct ICD_ScannerStartPB {
	ICDHeader header;
	ICAObject object;
	ICAObjectInfo objectInfo;
	ICAConnectionID connectionID;
	ICAScannerSessionID sessionID;
};
typedef struct ICD_ScannerStartPB ICD_ScannerStartPB;

/* Opens the USB scanner at locationID and fills in the device object. */
typedef OSErr (*__ICD_ScannerOpenUSBDevice)(UInt32 locationID, ScannerObjectInfo *objectInfo);
/* Opens the USB scanner at locationID and ioregPath. */
typedef OSErr (*__ICD_ScannerOpenUSBDeviceWithIORegPath)(UInt32 locationID, char *ioregPath, ScannerObjectInfo *objectInfo);
/* Opens the FireWire scanner with the GUID guid. */
typedef OSErr (*__ICD_ScannerOpenFireWireDevice)(UInt64 guid, ScannerObjectInfo *objectInfo);
/* Opens the FireWire scanner with the GUID guid and ioregPath. */
typedef OSErr (*__ICD_ScannerOpenFireWireDeviceWithIORegPath)(UInt64 guid, char *ioregPath, ScannerObjectInfo *objectInfo);
/* Opens the Bluetooth scanner that params identifies. */
typedef OSErr (*__ICD_ScannerOpenBluetoothDevice)(CFDictionaryRef params, ScannerObjectInfo *objectInfo);
/* Opens the network (TCP/IP) scanner that params identifies. */
typedef OSErr (*__ICD_ScannerOpenTCPIPDevice)(CFDictionaryRef params, ScannerObjectInfo *objectInfo);
/* Closes the scanner. */
typedef OSErr (*__ICD_ScannerCloseDevice)(ScannerObjectInfo *objectInfo);
/* Does the periodic work of the module (for example, polls the scanner). */
typedef OSErr (*__ICD_ScannerPeriodicTask)(ScannerObjectInfo *objectInfo);
/* Gets the information about the child at index of parentInfo. */
typedef OSErr (*__ICD_ScannerGetObjectInfo)(const ScannerObjectInfo *parentInfo, UInt32 index, ScannerObjectInfo *newInfo);
/* Releases the private data of an object. */
typedef OSErr (*__ICD_ScannerCleanup)(ScannerObjectInfo *objectInfo);
/* Gets the data of a property. */
typedef OSErr (*__ICD_ScannerGetPropertyData)(const ScannerObjectInfo *objectInfo, ICD_ScannerGetPropertyDataPB *pb);
/* Sets the data of a property. */
typedef OSErr (*__ICD_ScannerSetPropertyData)(const ScannerObjectInfo *objectInfo, const ICD_ScannerSetPropertyDataPB *pb);
/* Reads data of the kind dataType from the object. */
typedef OSErr (*__ICD_ScannerReadFileData)(const ScannerObjectInfo *objectInfo, UInt32 dataType, Ptr buffer, UInt32 offset, UInt32 *length);
/* Writes data to the scanner. */
typedef OSErr (*__ICD_ScannerWriteFileData)(const ScannerObjectInfo *objectInfo, const char *filename, UInt32 dataType, Ptr buffer, UInt32 offset, UInt32 *length);
/* Sends a message to the scanner or to one of its objects. */
typedef OSErr (*__ICD_ScannerSendMessage)(const ScannerObjectInfo *objectInfo, ICD_ScannerObjectSendMessagePB *pb, ICDCompletion completion);
/* Adds the properties of an object to dict. */
typedef OSErr (*__ICD_ScannerAddPropertiesToCFDictionary)(ScannerObjectInfo *objectInfo, CFMutableDictionaryRef dict);
/* Opens a scan session. */
typedef OSErr (*__ICD_ScannerOpenSession)(const ScannerObjectInfo *objectInfo, ICD_ScannerOpenSessionPB *pb);
/* Closes a scan session. */
typedef OSErr (*__ICD_ScannerCloseSession)(const ScannerObjectInfo *objectInfo, ICD_ScannerCloseSessionPB *pb);
/* Initializes the scanner for a session. */
typedef OSErr (*__ICD_ScannerInitialize)(const ScannerObjectInfo *objectInfo, ICD_ScannerInitializePB *pb);
/* Gets the scan parameters of a session. */
typedef OSErr (*__ICD_ScannerGetParameters)(const ScannerObjectInfo *objectInfo, ICD_ScannerGetParametersPB *pb);
/* Sets the scan parameters of a session. */
typedef OSErr (*__ICD_ScannerSetParameters)(const ScannerObjectInfo *objectInfo, ICD_ScannerSetParametersPB *pb);
/* Gets the status of the scanner. */
typedef OSErr (*__ICD_ScannerStatus)(const ScannerObjectInfo *objectInfo, ICD_ScannerStatusPB *pb);
/* Starts a scan. */
typedef OSErr (*__ICD_ScannerStart)(const ScannerObjectInfo *objectInfo, ICD_ScannerStartPB *pb);

/* The functions of a scanner module. */
struct ICD_Scannerscanner_callback_functions {
	__ICD_ScannerOpenUSBDevice f_ICD_ScannerOpenUSBDevice;
	__ICD_ScannerOpenUSBDeviceWithIORegPath f_ICD_ScannerOpenUSBDeviceWithIORegPath;
	__ICD_ScannerCloseDevice f_ICD_ScannerCloseDevice;
	__ICD_ScannerPeriodicTask f_ICD_ScannerPeriodicTask;
	__ICD_ScannerGetObjectInfo f_ICD_ScannerGetObjectInfo;
	__ICD_ScannerCleanup f_ICD_ScannerCleanup;
	__ICD_ScannerGetPropertyData f_ICD_ScannerGetPropertyData;
	__ICD_ScannerSetPropertyData f_ICD_ScannerSetPropertyData;
	__ICD_ScannerReadFileData f_ICD_ScannerReadFileData;
	__ICD_ScannerWriteFileData f_ICD_ScannerWriteFileData;
	__ICD_ScannerSendMessage f_ICD_ScannerSendMessage;
	__ICD_ScannerAddPropertiesToCFDictionary f_ICD_ScannerAddPropertiesToCFDictionary;
	__ICD_ScannerOpenFireWireDevice f_ICD_ScannerOpenFireWireDevice;
	__ICD_ScannerOpenFireWireDeviceWithIORegPath f_ICD_ScannerOpenFireWireDeviceWithIORegPath;
	__ICD_ScannerOpenSession f_ICD_ScannerOpenSession;
	__ICD_ScannerCloseSession f_ICD_ScannerCloseSession;
	__ICD_ScannerInitialize f_ICD_ScannerInitialize;
	__ICD_ScannerGetParameters f_ICD_ScannerGetParameters;
	__ICD_ScannerSetParameters f_ICD_ScannerSetParameters;
	__ICD_ScannerStatus f_ICD_ScannerStatus;
	__ICD_ScannerStart f_ICD_ScannerStart;
	__ICD_ScannerOpenBluetoothDevice f_ICD_ScannerOpenBluetoothDevice;
	__ICD_ScannerOpenTCPIPDevice f_ICD_ScannerOpenTCPIPDevice;
};
typedef struct ICD_Scannerscanner_callback_functions ICD_scanner_callback_functions;

/* The functions of this module. The module fills them in before ICD_ScannerMain. */
extern ICD_scanner_callback_functions gICDScannerCallbackFunctions;

/* Runs the module: connects to Image Capture and handles its requests. */
extern int ICD_ScannerMain(int argc, const char *argv[]);

/* Gets the data of a standard property (for example, the thumbnail). */
extern OSErr ICDScannerGetStandardPropertyData(const ScannerObjectInfo *objectInfo, ICD_ScannerGetPropertyDataPB *pb);

/* Tells Image Capture that the module made the child at index of parentInfo. */
extern OSErr ICDScannerNewObjectInfoCreated(const ScannerObjectInfo *parentInfo, UInt32 index, ICAObject *newICAObject);

/* Copies the information about the scanner deviceName from the device database. */
extern OSErr ICDScannerCopyDeviceInfoDictionary(const char *deviceName, CFDictionaryRef *theDict);

/* Makes a thumbnail from the icon file (.icns) fileName. */
extern OSErr ICDScannerCreateICAThumbnailFromICNS(const char *fileName, ICAThumbnail *thumbnail);

/* Sends an event notification to the programs that registered for it. */
extern OSErr ICDScannerInitiateNotificationCallback(const ICAExtendedRegisterEventNotificationPB *pb);

/* Makes a cookie for the event data of object. */
extern OSErr ICDScannerCreateEventDataCookie(const ICAObject object, ICAEventDataCookie *cookie);

/* Tells Image Capture that a USB scanner was connected. */
extern OSErr ICDScannerConnectUSBDevice(UInt32 locationID);
/* Tells Image Capture that a USB scanner with ioregPath was connected. */
extern OSErr ICDScannerConnectUSBDeviceWithIORegPath(UInt32 locationID, char *ioregPath);
/* Tells Image Capture that a USB scanner was disconnected. */
extern OSErr ICDScannerDisconnectUSBDevice(UInt32 locationID);
/* Tells Image Capture that a USB scanner with ioregPath was disconnected. */
extern OSErr ICDScannerDisconnectUSBDeviceWithIORegPath(UInt32 locationID, char *ioregPath);
/* Tells Image Capture that a FireWire scanner was connected. */
extern OSErr ICDScannerConnectFWDevice(UInt64 guid);
/* Tells Image Capture that a FireWire scanner with ioregPath was connected. */
extern OSErr ICDScannerConnectFWDeviceWithIORegPath(UInt64 guid, char *ioregPath);
/* Tells Image Capture that a FireWire scanner was disconnected. */
extern OSErr ICDScannerDisconnectFWDevice(UInt64 guid);
/* Tells Image Capture that a FireWire scanner with ioregPath was disconnected. */
extern OSErr ICDScannerDisconnectFWDeviceWithIORegPath(UInt64 guid, char *ioregPath);
/* Tells Image Capture that a Bluetooth scanner was connected. */
extern OSErr ICDScannerConnectBluetoothDevice(CFDictionaryRef params);
/* Tells Image Capture that a Bluetooth scanner was disconnected. */
extern OSErr ICDScannerDisconnectBluetoothDevice(CFDictionaryRef params);
/* Tells Image Capture that a network scanner was connected. */
extern OSErr ICDScannerConnectTCPIPDevice(CFDictionaryRef params);
/* Tells Image Capture that a network scanner was disconnected. */
extern OSErr ICDScannerDisconnectTCPIPDevice(CFDictionaryRef params);

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __ICD_ScannerCalls__ */
