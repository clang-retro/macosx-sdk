/*
 * ICAApplication.h: the Image Capture interface for programs: find
 * cameras and scanners, read their objects and properties, download
 * files and scan.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Capture documentation.
 *
 * Each function takes a parameter block and a completion function.
 * With a NULL completion function the call is synchronous.
 */
#ifndef __ICAAPPLICATION__
#define __ICAAPPLICATION__

#include <AvailabilityMacros.h>
#include <CoreServices/CoreServices.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

/* The result codes. */
enum {
	kICACommunicationErr = -9900,
	kICADeviceNotFoundErr = -9901,
	kICADeviceNotOpenErr = -9902,
	kICAFileCorruptedErr = -9903,
	kICAIOPendingErr = -9904,
	kICAInvalidObjectErr = -9905,
	kICAInvalidPropertyErr = -9906,
	kICAIndexOutOfRangeErr = -9907,
	kICAPropertyTypeNotFoundErr = -9908
};

/* The objects, properties and connections of Image Capture. */
typedef UInt32 ICAObject;
typedef UInt32 ICAProperty;
typedef UInt32 ICAConnectionID;
typedef UInt32 ICAScannerSessionID;

/* The types and subtypes of objects. */
enum {
	kICADevice = 'icdv',
	kICADeviceCamera = 'cmra',
	kICADeviceScanner = 'scan',
	kICADeviceMFP = 'mfp ',
	kICAList = 'objl',
	kICADirectory = 'dire',
	kICAFile = 'file',
	kICAFileImage = 'imag',
	kICAFileMovie = 'moov',
	kICAFileAudio = 'audo',
	kICAFileFirmware = 'firm',
	kICAFileOther = 'othe'
};

/* The type and the subtype of an object. */
struct ICAObjectInfo {
	OSType objectType;
	OSType objectSubtype;
};
typedef struct ICAObjectInfo ICAObjectInfo;

/* The type, data type, size and flags of a property. */
struct ICAPropertyInfo {
	OSType propertyType;
	OSType dataType;
	UInt32 dataSize;
	UInt32 dataFlags;
};
typedef struct ICAPropertyInfo ICAPropertyInfo;

/* The head of each parameter block: the result and a value of the caller. */
struct ICAHeader {
	OSErr err;
	UInt32 refcon;
};
typedef struct ICAHeader ICAHeader;

/* The function that Image Capture calls when an asynchronous call ends. */
typedef void (*ICACompletion)(ICAHeader *pb);

/* A message to an object. */
struct ICAMessage {
	OSType messageType;
	UInt32 startByte;
	void *dataPtr;
	UInt32 dataSize;
	OSType dataType;
};
typedef struct ICAMessage ICAMessage;

/* The parameter blocks of objects. */
struct ICAGetDeviceListPB {
	ICAHeader header;
	ICAObject object;
};
typedef struct ICAGetDeviceListPB ICAGetDeviceListPB;

struct ICAGetObjectInfoPB {
	ICAHeader header;
	ICAObject object;
	ICAObjectInfo objectInfo;
};
typedef struct ICAGetObjectInfoPB ICAGetObjectInfoPB;

struct ICAGetParentOfObjectPB {
	ICAHeader header;
	ICAObject object;
	ICAObject parentObject;
	ICAObjectInfo parentInfo;
};
typedef struct ICAGetParentOfObjectPB ICAGetParentOfObjectPB;

struct ICAGetRootOfObjectPB {
	ICAHeader header;
	ICAObject object;
	ICAObject rootObject;
	ICAObjectInfo rootInfo;
};
typedef struct ICAGetRootOfObjectPB ICAGetRootOfObjectPB;

struct ICAGetObjectRefConPB {
	ICAHeader header;
	ICAObject object;
	UInt32 objectRefCon;
};
typedef struct ICAGetObjectRefConPB ICAGetObjectRefConPB;

struct ICASetObjectRefConPB {
	ICAHeader header;
	ICAObject object;
	UInt32 objectRefCon;
};
typedef struct ICASetObjectRefConPB ICASetObjectRefConPB;

struct ICAGetChildCountPB {
	ICAHeader header;
	ICAObject object;
	UInt32 count;
};
typedef struct ICAGetChildCountPB ICAGetChildCountPB;

struct ICAGetNthChildPB {
	ICAHeader header;
	ICAObject parentObject;
	UInt32 index;
	ICAObject childObject;
	ICAObjectInfo childInfo;
};
typedef struct ICAGetNthChildPB ICAGetNthChildPB;

struct ICAGetPropertyCountPB {
	ICAHeader header;
	ICAObject object;
	UInt32 count;
};
typedef struct ICAGetPropertyCountPB ICAGetPropertyCountPB;

struct ICAGetNthPropertyPB {
	ICAHeader header;
	ICAObject object;
	UInt32 index;
	ICAProperty property;
	ICAPropertyInfo propertyInfo;
};
typedef struct ICAGetNthPropertyPB ICAGetNthPropertyPB;

struct ICAGetPropertyByTypePB {
	ICAHeader header;
	ICAObject object;
	OSType propertyType;
	ICAProperty property;
	ICAPropertyInfo propertyInfo;
};
typedef struct ICAGetPropertyByTypePB ICAGetPropertyByTypePB;

/* The parameter blocks of properties. */
struct ICAGetPropertyInfoPB {
	ICAHeader header;
	ICAProperty property;
	ICAPropertyInfo propertyInfo;
};
typedef struct ICAGetPropertyInfoPB ICAGetPropertyInfoPB;

struct ICAGetPropertyDataPB {
	ICAHeader header;
	ICAProperty property;
	UInt32 startByte;
	UInt32 requestedSize;
	void *dataPtr;
	UInt32 actualSize;
	OSType dataType;
};
typedef struct ICAGetPropertyDataPB ICAGetPropertyDataPB;

struct ICASetPropertyDataPB {
	ICAHeader header;
	ICAProperty property;
	UInt32 startByte;
	void *dataPtr;
	UInt32 dataSize;
	OSType dataType;
};
typedef struct ICASetPropertyDataPB ICASetPropertyDataPB;

struct ICAGetParentOfPropertyPB {
	ICAHeader header;
	ICAProperty property;
	ICAObject parentObject;
	ICAObjectInfo parentInfo;
};
typedef struct ICAGetParentOfPropertyPB ICAGetParentOfPropertyPB;

struct ICAGetRootOfPropertyPB {
	ICAHeader header;
	ICAProperty property;
	ICAObject rootObject;
	ICAObjectInfo rootInfo;
};
typedef struct ICAGetRootOfPropertyPB ICAGetRootOfPropertyPB;

struct ICAGetPropertyRefConPB {
	ICAHeader header;
	ICAProperty property;
	UInt32 propertyRefCon;
};
typedef struct ICAGetPropertyRefConPB ICAGetPropertyRefConPB;

struct ICASetPropertyRefConPB {
	ICAHeader header;
	ICAProperty property;
	UInt32 propertyRefCon;
};
typedef struct ICASetPropertyRefConPB ICASetPropertyRefConPB;

/* Messages and event notifications. */
struct ICAObjectSendMessagePB {
	ICAHeader header;
	ICAObject object;
	ICAMessage message;
	UInt32 result;
};
typedef struct ICAObjectSendMessagePB ICAObjectSendMessagePB;

struct ICARegisterEventNotificationPB {
	ICAHeader header;
	ICAObject object;
	OSType eventType;
	ICACompletion notifyProc;
};
typedef struct ICARegisterEventNotificationPB ICARegisterEventNotificationPB;

/* Download a file to a folder (Mac OS X 10.1 and later). */
struct ICADownloadFilePB {
	ICAHeader header;
	ICAObject object;
	FSRef *dirFSRef;
	UInt32 flags;
	OSType fileType;
	OSType fileCreator;
	Fixed rotationAngle;
	FSRef *fileFSRef;
};
typedef struct ICADownloadFilePB ICADownloadFilePB;

/* The properties of an object as a dictionary (Mac OS X 10.1 and later). */
struct ICACopyObjectPropertyDictionaryPB {
	ICAHeader header;
	ICAObject object;
	CFDictionaryRef *theDict;
};
typedef struct ICACopyObjectPropertyDictionaryPB ICACopyObjectPropertyDictionaryPB;

/* Scanner sessions (Mac OS X 10.2 and later). */
struct ICAScannerOpenSessionPB {
	ICAHeader header;
	ICAObject object;
	ICAScannerSessionID sessionID;
};
typedef struct ICAScannerOpenSessionPB ICAScannerOpenSessionPB;

struct ICAScannerCloseSessionPB {
	ICAHeader header;
	ICAScannerSessionID sessionID;
};
typedef struct ICAScannerCloseSessionPB ICAScannerCloseSessionPB;

struct ICAScannerInitializePB {
	ICAHeader header;
	ICAScannerSessionID sessionID;
};
typedef struct ICAScannerInitializePB ICAScannerInitializePB;

struct ICAScannerGetParametersPB {
	ICAHeader header;
	ICAScannerSessionID sessionID;
	CFMutableDictionaryRef theDict;
};
typedef struct ICAScannerGetParametersPB ICAScannerGetParametersPB;

struct ICAScannerSetParametersPB {
	ICAHeader header;
	ICAScannerSessionID sessionID;
	CFMutableDictionaryRef theDict;
};
typedef struct ICAScannerSetParametersPB ICAScannerSetParametersPB;

struct ICAScannerStatusPB {
	ICAHeader header;
	ICAScannerSessionID sessionID;
	UInt32 status;
};
typedef struct ICAScannerStatusPB ICAScannerStatusPB;

struct ICAScannerStartPB {
	ICAHeader header;
	ICAScannerSessionID sessionID;
};
typedef struct ICAScannerStartPB ICAScannerStartPB;

#pragma options align=reset

/* Objects. */
extern OSErr ICAGetDeviceList(ICAGetDeviceListPB *pb, ICACompletion completion);
extern OSErr ICAGetObjectInfo(ICAGetObjectInfoPB *pb, ICACompletion completion);
extern OSErr ICAGetParentOfObject(ICAGetParentOfObjectPB *pb, ICACompletion completion);
extern OSErr ICAGetRootOfObject(ICAGetRootOfObjectPB *pb, ICACompletion completion);
extern OSErr ICAGetObjectRefCon(ICAGetObjectRefConPB *pb, ICACompletion completion);
extern OSErr ICASetObjectRefCon(ICASetObjectRefConPB *pb, ICACompletion completion);
extern OSErr ICAGetChildCount(ICAGetChildCountPB *pb, ICACompletion completion);
extern OSErr ICAGetNthChild(ICAGetNthChildPB *pb, ICACompletion completion);
extern OSErr ICAGetPropertyCount(ICAGetPropertyCountPB *pb, ICACompletion completion);
extern OSErr ICAGetNthProperty(ICAGetNthPropertyPB *pb, ICACompletion completion);
extern OSErr ICAGetPropertyByType(ICAGetPropertyByTypePB *pb, ICACompletion completion);

/* Properties. */
extern OSErr ICAGetPropertyInfo(ICAGetPropertyInfoPB *pb, ICACompletion completion);
extern OSErr ICAGetPropertyData(ICAGetPropertyDataPB *pb, ICACompletion completion);
extern OSErr ICASetPropertyData(ICASetPropertyDataPB *pb, ICACompletion completion);
extern OSErr ICAGetParentOfProperty(ICAGetParentOfPropertyPB *pb, ICACompletion completion);
extern OSErr ICAGetRootOfProperty(ICAGetRootOfPropertyPB *pb, ICACompletion completion);
extern OSErr ICAGetPropertyRefCon(ICAGetPropertyRefConPB *pb, ICACompletion completion);
extern OSErr ICASetPropertyRefCon(ICASetPropertyRefConPB *pb, ICACompletion completion);

/* Messages and events. */
extern OSErr ICAObjectSendMessage(ICAObjectSendMessagePB *pb, ICACompletion completion);
extern OSErr ICARegisterEventNotification(ICARegisterEventNotificationPB *pb, ICACompletion completion);

/* Files and dictionaries. */
extern OSErr ICADownloadFile(ICADownloadFilePB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern OSErr ICACopyObjectPropertyDictionary(ICACopyObjectPropertyDictionaryPB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

/* Scanners. */
extern OSErr ICAScannerOpenSession(ICAScannerOpenSessionPB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSErr ICAScannerCloseSession(ICAScannerCloseSessionPB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSErr ICAScannerInitialize(ICAScannerInitializePB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSErr ICAScannerGetParameters(ICAScannerGetParametersPB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSErr ICAScannerSetParameters(ICAScannerSetParametersPB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSErr ICAScannerStatus(ICAScannerStatusPB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSErr ICAScannerStart(ICAScannerStartPB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif /* __ICAAPPLICATION__ */
