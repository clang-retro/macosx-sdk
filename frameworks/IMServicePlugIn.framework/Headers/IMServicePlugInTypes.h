/*
 * IMServicePlugInTypes.h: the types, keys and constants of instant message service plug-ins.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IMServicePlugIn documentation.
 */
#import <Foundation/Foundation.h>

#if defined(__cplusplus)
#define IMSERVICEPLUGIN_EXTERN extern "C" __attribute__((visibility("default")))
#else
#define IMSERVICEPLUGIN_EXTERN extern __attribute__((visibility("default")))
#endif
#if defined(__cplusplus)
#define IMSERVICEPLUGIN_EXTERN_CLASS extern "C" __attribute__((visibility("default")))
#else
#define IMSERVICEPLUGIN_EXTERN_CLASS extern __attribute__((visibility("default")))
#endif

/* The keys of the account settings. */
IMSERVICEPLUGIN_EXTERN NSString * const IMAccountSettingServerHost;
IMSERVICEPLUGIN_EXTERN NSString * const IMAccountSettingServerPort;
IMSERVICEPLUGIN_EXTERN NSString * const IMAccountSettingLoginHandle;
IMSERVICEPLUGIN_EXTERN NSString * const IMAccountSettingPassword;
IMSERVICEPLUGIN_EXTERN NSString * const IMAccountSettingUsesSSL;

/* The keys of the properties of the session. */
IMSERVICEPLUGIN_EXTERN NSString * const IMSessionPropertyAvailability;
IMSERVICEPLUGIN_EXTERN NSString * const IMSessionPropertyStatusMessage;
IMSERVICEPLUGIN_EXTERN NSString * const IMSessionPropertyPictureData;
IMSERVICEPLUGIN_EXTERN NSString * const IMSessionPropertyIdleDate;
IMSERVICEPLUGIN_EXTERN NSString * const IMSessionPropertyIsInvisible;

/* The availability of the session. */
enum {
	IMSessionAvailabilityAway = 0,
	IMSessionAvailabilityAvailable = 1
};
typedef NSInteger IMSessionAvailability;

/* The keys of the properties of a handle. */
IMSERVICEPLUGIN_EXTERN NSString * const IMHandlePropertyAvailability;
IMSERVICEPLUGIN_EXTERN NSString * const IMHandlePropertyStatusMessage;
IMSERVICEPLUGIN_EXTERN NSString * const IMHandlePropertyAuthorizationStatus;
IMSERVICEPLUGIN_EXTERN NSString * const IMHandlePropertyIdleDate;
IMSERVICEPLUGIN_EXTERN NSString * const IMHandlePropertyAlias;
IMSERVICEPLUGIN_EXTERN NSString * const IMHandlePropertyFirstName;
IMSERVICEPLUGIN_EXTERN NSString * const IMHandlePropertyLastName;
IMSERVICEPLUGIN_EXTERN NSString * const IMHandlePropertyEmailAddress;
IMSERVICEPLUGIN_EXTERN NSString * const IMHandlePropertyPictureIdentifier;
IMSERVICEPLUGIN_EXTERN NSString * const IMHandlePropertyPictureData;
IMSERVICEPLUGIN_EXTERN NSString * const IMHandlePropertyCapabilities;

/* The capabilities of a handle. */
IMSERVICEPLUGIN_EXTERN NSString * const IMHandleCapabilityMessaging;
IMSERVICEPLUGIN_EXTERN NSString * const IMHandleCapabilityOfflineMessaging;
IMSERVICEPLUGIN_EXTERN NSString * const IMHandleCapabilityChatRoom;
IMSERVICEPLUGIN_EXTERN NSString * const IMHandleCapabilityHandlePicture;
IMSERVICEPLUGIN_EXTERN NSString * const IMHandleCapabilityFileTransfer;

/* The availability of a handle. */
enum {
	IMHandleAvailabilityUnknown = -2,
	IMHandleAvailabilityOffline = -1,
	IMHandleAvailabilityAway = 0,
	IMHandleAvailabilityAvailable = 1
};
typedef NSInteger IMHandleAvailability;

/* The authorization status of a handle. */
enum {
	IMHandleAuthorizationStatusAccepted = 0,
	IMHandleAuthorizationStatusPending = 1,
	IMHandleAuthorizationStatusDeclined = 2
};
typedef NSInteger IMHandleAuthorizationStatus;

/* The keys of a group of the group list. */
IMSERVICEPLUGIN_EXTERN NSString * const IMGroupListDefaultGroup;
IMSERVICEPLUGIN_EXTERN NSString * const IMGroupListNameKey;
IMSERVICEPLUGIN_EXTERN NSString * const IMGroupListHandlesKey;
IMSERVICEPLUGIN_EXTERN NSString * const IMGroupListPermissionsKey;

/* The changes that the user can make to a group. */
enum {
	IMGroupListCanReorderGroup = 1 << 0,
	IMGroupListCanRenameGroup = 1 << 1,
	IMGroupListCanAddNewMembers = 1 << 2,
	IMGroupListCanRemoveMembers = 1 << 3,
	IMGroupListCanReorderMembers = 1 << 4
};
typedef NSUInteger IMGroupListPermissions;

/* The attributes of the text of a message. */
IMSERVICEPLUGIN_EXTERN NSString * const IMAttributeFontFamily;
IMSERVICEPLUGIN_EXTERN NSString * const IMAttributeFontSize;
IMSERVICEPLUGIN_EXTERN NSString * const IMAttributeItalic;
IMSERVICEPLUGIN_EXTERN NSString * const IMAttributeBold;
IMSERVICEPLUGIN_EXTERN NSString * const IMAttributeUnderline;
IMSERVICEPLUGIN_EXTERN NSString * const IMAttributeStrikethrough;
IMSERVICEPLUGIN_EXTERN NSString * const IMAttributeLink;
IMSERVICEPLUGIN_EXTERN NSString * const IMAttributePreformatted;
IMSERVICEPLUGIN_EXTERN NSString * const IMAttributeBaseWritingDirection;
IMSERVICEPLUGIN_EXTERN NSString * const IMAttributeForegroundColor;
IMSERVICEPLUGIN_EXTERN NSString * const IMAttributeBackgroundColor;
IMSERVICEPLUGIN_EXTERN NSString * const IMAttributeMessageBackgroundColor;

/* The private data of the plug-in classes. */
typedef struct _IMServicePlugInMessageInternal IMServicePlugInMessageInternal;
typedef struct _IMServicePlugInFileTransferInternal IMServicePlugInFileTransferInternal;
typedef struct _IMServicePlugInFileTransferSessionInternal IMServicePlugInFileTransferSessionInternal;
