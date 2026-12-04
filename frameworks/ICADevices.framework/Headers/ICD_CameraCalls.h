/*
 * ICD_CameraCalls.h: the interface of an Image Capture camera module.
 * The module fills in gICDCallbackFunctions with its functions and
 * calls ICD_main. Image Capture then calls the functions to open the
 * device, read its objects and properties and send messages to it.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Capture device module documentation.
 */
#ifndef __ICD_CameraCalls__
#define __ICD_CameraCalls__

#include <Carbon/Carbon.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

/* The kinds of data that ICD_ReadFileData reads. */
enum {
	kICD_FileData = 'file',
	kICD_ThumbnailData = 'thum',
	kICD_MetaData = 'meta'
};

/* The formats of thumbnail data. */
enum {
	kICD_ThumbnailDataFormatJPEG = 'tjpg',
	kICD_ThumbnailDataFormatTIFF = 'ttif'
};

/* The bits of the flags field of ObjectInfo. */
enum {
	hasChildrenMask = 0x00000001,
	hasThumbnailMask = 0x00000002,
	fileLockedMask = 0x00000004,
	rawImageFormatMask = 0x00000008
};

/*
 * The information about one object (the device, a folder or a file)
 * that the module gives to Image Capture.
 */
struct ObjectInfo {
	ICAObject icaObject;
	UInt32 reserved;
	ICAObjectInfo icaObjectInfo;
	UInt32 uniqueID;
	UInt32 thumbnailSize;
	UInt32 dataSize;
	UInt32 dataWidth;
	UInt32 dataHeight;
	UInt8 name[32];
	UInt8 creationDate[20];
	UInt32 flags;
	Ptr privateData;
	UInt64 uniqueIDFireWire;
};
typedef struct ObjectInfo ObjectInfo;

/* The parameter block of ICD_GetPropertyData. */
struct ICD_GetPropertyDataPB {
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
typedef struct ICD_GetPropertyDataPB ICD_GetPropertyDataPB;

/* The parameter block of ICD_SetPropertyData. */
struct ICD_SetPropertyDataPB {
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
typedef struct ICD_SetPropertyDataPB ICD_SetPropertyDataPB;

/* The parameter block of ICD_SendMessage. */
struct ICD_ObjectSendMessagePB {
	ICDHeader header;
	ICAObject object;
	ICAObjectInfo objectInfo;
	ICAConnectionID connectionID;
	ICAMessage message;
	UInt32 totalDataSize;
	UInt32 result;
};
typedef struct ICD_ObjectSendMessagePB ICD_ObjectSendMessagePB;

/* Opens the USB device at locationID and fills in the device object. */
typedef OSErr (*__ICD_OpenUSBDevice)(UInt32 locationID, ObjectInfo *objectInfo);
/* Opens the USB device at locationID and ioregPath. */
typedef OSErr (*__ICD_OpenUSBDeviceWithIORegPath)(UInt32 locationID, char *ioregPath, ObjectInfo *objectInfo);
/* Opens the FireWire device with the GUID guid. */
typedef OSErr (*__ICD_OpenFireWireDevice)(UInt64 guid, ObjectInfo *objectInfo);
/* Opens the FireWire device with the GUID guid and ioregPath. */
typedef OSErr (*__ICD_OpenFireWireDeviceWithIORegPath)(UInt64 guid, char *ioregPath, ObjectInfo *objectInfo);
/* Opens the Bluetooth device that params identifies. */
typedef OSErr (*__ICD_OpenBluetoothDevice)(CFDictionaryRef params, ObjectInfo *objectInfo);
/* Opens the network (TCP/IP) device that params identifies. */
typedef OSErr (*__ICD_OpenTCPIPDevice)(CFDictionaryRef params, ObjectInfo *objectInfo);
/* Closes the device. */
typedef OSErr (*__ICD_CloseDevice)(ObjectInfo *objectInfo);
/* Does the periodic work of the module (for example, polls the device). */
typedef OSErr (*__ICD_PeriodicTask)(ObjectInfo *objectInfo);
/* Gets the information about the child at index of parentInfo. */
typedef OSErr (*__ICD_GetObjectInfo)(const ObjectInfo *parentInfo, UInt32 index, ObjectInfo *newInfo);
/* Releases the private data of an object. */
typedef OSErr (*__ICD_Cleanup)(ObjectInfo *objectInfo);
/* Gets the data of a property. */
typedef OSErr (*__ICD_GetPropertyData)(const ObjectInfo *objectInfo, ICD_GetPropertyDataPB *pb);
/* Sets the data of a property. */
typedef OSErr (*__ICD_SetPropertyData)(const ObjectInfo *objectInfo, const ICD_SetPropertyDataPB *pb);
/* Reads data of the kind dataType from the file of objectInfo. */
typedef OSErr (*__ICD_ReadFileData)(const ObjectInfo *objectInfo, UInt32 dataType, Ptr buffer, UInt32 offset, UInt32 *length);
/* Writes data to a file of the device. */
typedef OSErr (*__ICD_WriteFileData)(const ObjectInfo *objectInfo, const char *filename, UInt32 dataType, Ptr buffer, UInt32 offset, UInt32 *length);
/* Sends a message to the device or to one of its objects. */
typedef OSErr (*__ICD_SendMessage)(const ObjectInfo *objectInfo, ICD_ObjectSendMessagePB *pb, ICDCompletion completion);
/* Adds the properties of an object to dict. */
typedef OSErr (*__ICD_AddPropertiesToCFDictionary)(ObjectInfo *objectInfo, CFMutableDictionaryRef dict);

/* The functions of a camera module. */
struct ICD_callback_functions {
	__ICD_OpenUSBDevice f_ICD_OpenUSBDevice;
	__ICD_CloseDevice f_ICD_CloseDevice;
	__ICD_PeriodicTask f_ICD_PeriodicTask;
	__ICD_GetObjectInfo f_ICD_GetObjectInfo;
	__ICD_Cleanup f_ICD_Cleanup;
	__ICD_GetPropertyData f_ICD_GetPropertyData;
	__ICD_SetPropertyData f_ICD_SetPropertyData;
	__ICD_ReadFileData f_ICD_ReadFileData;
	__ICD_WriteFileData f_ICD_WriteFileData;
	__ICD_SendMessage f_ICD_SendMessage;
	__ICD_AddPropertiesToCFDictionary f_ICD_AddPropertiesToCFDictionary;
	__ICD_OpenFireWireDevice f_ICD_OpenFireWireDevice;
	__ICD_OpenUSBDeviceWithIORegPath f_ICD_OpenUSBDeviceWithIORegPath;
	__ICD_OpenFireWireDeviceWithIORegPath f_ICD_OpenFireWireDeviceWithIORegPath;
	__ICD_OpenBluetoothDevice f_ICD_OpenBluetoothDevice;
	__ICD_OpenTCPIPDevice f_ICD_OpenTCPIPDevice;
};
typedef struct ICD_callback_functions ICD_callback_functions;

/* The functions of this module. The module fills them in before ICD_main. */
extern ICD_callback_functions gICDCallbackFunctions;

/* Runs the module: connects to Image Capture and handles its requests. */
extern int ICD_main(int argc, const char *argv[]);

/* Gets the data of a standard property (for example, the thumbnail). */
extern OSErr ICDGetStandardPropertyData(const ObjectInfo *objectInfo, ICD_GetPropertyDataPB *pb);

/* Tells Image Capture that the module made the child at index of parentInfo. */
extern OSErr ICDNewObjectInfoCreated(const ObjectInfo *parentInfo, UInt32 index, ICAObject *newICAObject);

/* The function that ICDNewObjectCreated calls when the object is made. */
typedef void (*ICDNewObjectCreatedCompletion)(const ObjectInfo *objectInfo);

/* Makes a new object below parentInfo and calls completion. */
extern OSErr ICDNewObjectCreated(const ObjectInfo *parentInfo, const ObjectInfo *objectInfo, ICDNewObjectCreatedCompletion completion);

/* Copies the information about the device deviceName from the device database. */
extern OSErr ICDCopyDeviceInfoDictionary(const char *deviceName, CFDictionaryRef *theDict);

/* Makes a thumbnail from the icon file (.icns) fileName. */
extern OSErr ICDCreateICAThumbnailFromICNS(const char *fileName, ICAThumbnail *thumbnail);

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Makes a thumbnail from the icon iconRef. THUMBNAIL gets a pointer to an ICAThumbnail. */
extern ICAError ICDCreateICAThumbnailFromIconRef(const IconRef iconRef, void *thumbnail);
#elif MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* Makes a thumbnail from the icon iconRef. */
extern ICAError ICDCreateICAThumbnailFromIconRef(const IconRef iconRef, ICAThumbnail *thumbnail);
#endif

/* Sends an event notification to the programs that registered for it. */
extern OSErr ICDInitiateNotificationCallback(const ICAExtendedRegisterEventNotificationPB *pb);

/* Makes a cookie for the event data of object. */
extern OSErr ICDCreateEventDataCookie(const ICAObject object, ICAEventDataCookie *cookie);

/* Tells Image Capture that a USB device was connected. */
extern OSErr ICDConnectUSBDevice(UInt32 locationID);
/* Tells Image Capture that a USB device with ioregPath was connected. */
extern OSErr ICDConnectUSBDeviceWithIORegPath(UInt32 locationID, char *ioregPath);
/* Tells Image Capture that a USB device was disconnected. */
extern OSErr ICDDisconnectUSBDevice(UInt32 locationID);
/* Tells Image Capture that a USB device with ioregPath was disconnected. */
extern OSErr ICDDisconnectUSBDeviceWithIORegPath(UInt32 locationID, char *ioregPath);
/* Tells Image Capture that a FireWire device was connected. */
extern OSErr ICDConnectFWDevice(UInt64 guid);
/* Tells Image Capture that a FireWire device with ioregPath was connected. */
extern OSErr ICDConnectFWDeviceWithIORegPath(UInt64 guid, char *ioregPath);
/* Tells Image Capture that a FireWire device was disconnected. */
extern OSErr ICDDisconnectFWDevice(UInt64 guid);
/* Tells Image Capture that a FireWire device with ioregPath was disconnected. */
extern OSErr ICDDisconnectFWDeviceWithIORegPath(UInt64 guid, char *ioregPath);
/* Tells Image Capture that a Bluetooth device was connected. */
extern OSErr ICDConnectBluetoothDevice(CFDictionaryRef params);
/* Tells Image Capture that a Bluetooth device was disconnected. */
extern OSErr ICDDisconnectBluetoothDevice(CFDictionaryRef params);
/* Tells Image Capture that a network device was connected. */
extern OSErr ICDConnectTCPIPDevice(CFDictionaryRef params);
/* Tells Image Capture that a network device was disconnected. */
extern OSErr ICDDisconnectTCPIPDevice(CFDictionaryRef params);

/* Tells Image Capture that the status of object changed (message). */
extern OSErr ICDStatusChanged(ICAObject object, OSType message);

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __ICD_CameraCalls__ */
