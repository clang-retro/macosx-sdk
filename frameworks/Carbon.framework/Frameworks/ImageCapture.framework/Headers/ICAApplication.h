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


/* Thumbnails and imports (Mac OS X 10.3 and later). */
enum {
	kICAThumbnailFormatJPEG = 'jpeg',
	kICAThumbnailFormatTIFF = 'tiff',
	kICAThumbnailFormatPNG = 'png '
};

struct ICACopyObjectThumbnailPB {
	ICAHeader header;
	ICAObject object;
	OSType thumbnailFormat;
	CFDataRef *thumbnailData;
};
typedef struct ICACopyObjectThumbnailPB ICACopyObjectThumbnailPB;

/* The function that selects the images that ICAImportImage shows. */
typedef Boolean (*ICAImportFilterProc)(CFDictionaryRef imageInfo, UInt32 refcon);

enum {
	kICAAllowMultipleImages = 0x00000001,
	kICADownloadAndReturnPathArray = 0x00000002
};

struct ICAImportImagePB {
	ICAHeader header;
	OSType deviceType;
	UInt32 flags;
	CFArrayRef supportedFileTypes;
	ICAImportFilterProc filterProc;
	CFArrayRef *importedImages;
};
typedef struct ICAImportImagePB ICAImportImagePB;

/* Device sessions, uploads and device modules (Mac OS X 10.4 and later). */
typedef UInt32 ICASessionID;

struct ICAOpenSessionPB {
	ICAHeader header;
	ICAObject deviceObject;
	ICASessionID sessionID;
};
typedef struct ICAOpenSessionPB ICAOpenSessionPB;

struct ICACloseSessionPB {
	ICAHeader header;
	ICASessionID sessionID;
};
typedef struct ICACloseSessionPB ICACloseSessionPB;

struct ICAUploadFilePB {
	ICAHeader header;
	ICAObject parentObject;
	FSRef *fileFSRef;
	UInt32 flags;
};
typedef struct ICAUploadFilePB ICAUploadFilePB;

struct ICALoadDeviceModulePB {
	ICAHeader header;
	CFDictionaryRef paramDictionary;
};
typedef struct ICALoadDeviceModulePB ICALoadDeviceModulePB;

struct ICAUnloadDeviceModulePB {
	ICAHeader header;
	ICAObject deviceObject;
};
typedef struct ICAUnloadDeviceModulePB ICAUnloadDeviceModulePB;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= MAC_OS_X_VERSION_10_5
/* Event notifications with a dictionary (Mac OS X 10.5 and later). */
typedef void (*ICANotification)(CFStringRef notificationType, CFDictionaryRef notificationDictionary);

struct ICARegisterForEventNotificationPB {
	ICAHeader header;
	ICAObject objectOfInterest;
	CFArrayRef eventsOfInterest;
	ICANotification notificationProc;
	CFDictionaryRef options;
};
typedef struct ICARegisterForEventNotificationPB ICARegisterForEventNotificationPB;
#endif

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

/* Thumbnails and imports. */
extern OSErr ICACopyObjectThumbnail(ICACopyObjectThumbnailPB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern OSErr ICAImportImage(ICAImportImagePB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* Sessions, uploads and device modules. */
extern OSErr ICAOpenSession(ICAOpenSessionPB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSErr ICACloseSession(ICACloseSessionPB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSErr ICAUploadFile(ICAUploadFilePB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSErr ICALoadDeviceModule(ICALoadDeviceModulePB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSErr ICAUnloadDeviceModule(ICAUnloadDeviceModulePB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* The keys of the dictionaries of devices, objects and downloads. */
extern const CFStringRef kICAAddMetaDataToFinderCommentKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAAdjustCreationDateKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAAudioCodecsKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICABIPVersionKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICABluetoothAddressKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICABluetoothTransportType AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICACreateCustomIconKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICADeleteAfterDownloadKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICADeviceDatabaseKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICADeviceModulePathKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICADeviceNameKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICADirPathKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICADisplayNameKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICADontEmbedColorSyncProfileKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAFileCreatorKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAFileTypeKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAFileUTTypeKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAFireWireGUIDKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAFireWireTransportType AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAIOServicePathKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAIPAddressKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAIPGUIDKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAIPNameKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAIPPortKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAIconFilePathKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAInstancesKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAKeywordsKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAManualConnectDeviceRefKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAMediaFormatsKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAMediaHeightKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAMediaMaxDurationKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAMediaSizesKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAMediaWidthKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAModelNameKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAOBEXVersionKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAOrientationKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAOverwriteKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAPhysicalTransportsKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAPictureFolderKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAProtocolKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICASCSITransportType AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICASaveAsFilenameKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICASavedFilenameKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAScreenHeightKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAScreenWidthKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICASoundFolderKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAStarRatingKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICASupportedFeaturesKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICASupportingSoftwaresKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICATCPIPTransportType AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICATWAINDSPathKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICATWAINTransportType AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICATelephoneNetworksKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICATransportTypeKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAUSBLocationIDKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAUSBTransportType AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAVendorNameKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAVideoCodecsKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAVideoFolderKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kICAWMCVersionKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= MAC_OS_X_VERSION_10_5
extern OSErr ICARegisterForEventNotification(ICARegisterForEventNotificationPB *pb, ICACompletion completion) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The device types, device properties and notifications of Mac OS X 10.5. */
extern const CFStringRef kICADevicePropArtist AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropBatteryLevel AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropBurstInterval AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropBurstNumber AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropCaptureDelay AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropCompressionSetting AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropContrast AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropCopyrightInfo AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropDateTime AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropDigitalZoom AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropEffectMode AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropExposureBiasCompensation AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropExposureIndex AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropExposureMeteringMode AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropExposureProgramMode AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropExposureTime AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropFNumber AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropFlashMode AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropFocalLength AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropFocusDistance AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropFocusMeteringMode AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropFocusMode AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropFunctionalMode AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropImageSize AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropRGBGain AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropSharpness AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropStillCaptureMode AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropTimelapseInterval AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropTimelapseNumber AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropUndefined AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropUploadURL AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADevicePropWhiteBalance AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADeviceTypeCamera AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADeviceTypeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICADeviceTypeScanner AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationBatteryLevelKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationClassKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationClassPTPStandard AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationClassPTPVendor AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationClassProprietary AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationDataKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationDataSizeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationDeviceBrowserDictionaryKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationDeviceICAObjectKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationDeviceInfoDictionaryKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationDeviceListICAObjectKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationDictionaryKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationExtdEventTypeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationICAObjectKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationImageBytesPerRowKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationImageDataKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationImageDataSizeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationImageHeightKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationImageKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationImageNumberOfRowsKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationImageStartRowKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationImageWidthKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationNumerOfImagesRemainingKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationPercentDownloadedKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationRawEventKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationScannerButtonTypeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationScannerDocumentNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationSubTypeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationSubTypeWarmUpDone AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationSubTypeWarmUpStarted AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeCaptureComplete AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeDeviceAdded AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeDeviceBrowserContentChanged AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeDeviceConnectionFailed AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeDeviceConnectionProgress AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeDeviceInfoChanged AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeDevicePairingFailed AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeDevicePropertyChanged AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeDeviceRemoved AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeDeviceStatusError AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeDeviceStatusInfo AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeDeviceWasReset AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeDownloadProgressStatus AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeNetworkSettingChanged AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeObjectAdded AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeObjectInfoChanged AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeObjectRemoved AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeProprietary AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeRequestObjectTransfer AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeScanProgressStatus AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeScannerButtonPressed AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeScannerPageDone AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeScannerScanDone AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeScannerSessionClosed AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeStartTWAIN_UI AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeStoppedTWAIN_UI AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeStoreAdded AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeStoreFull AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeStoreInfoChanged AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeStoreRemoved AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeTWAINSessionClosed AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeTWAINSessionOpened AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeTransactionCanceled AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeUnreportedStatus AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationTypeWebServerURLChanged AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kICANotificationVendorErrorCodeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#ifdef __cplusplus
}
#endif

#endif /* __ICAAPPLICATION__ */
