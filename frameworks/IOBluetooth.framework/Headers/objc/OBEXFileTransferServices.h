/*
 * OBEXFileTransferServices.h: file transfers with the OBEX File
 * Transfer and Object Push services of a remote device (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#import <Foundation/Foundation.h>
#import <IOBluetooth/OBEX.h>

@class IOBluetoothOBEXSession, OBEXFileTransferServices;

/* The keys of the progress dictionaries. */
extern CFStringRef kFTSProgressBytesTransferredKey;
extern CFStringRef kFTSProgressBytesTotalKey;
extern CFStringRef kFTSProgressPrecentageKey;
extern CFStringRef kFTSProgressEstimatedTimeKey;
extern CFStringRef kFTSProgressTimeElapsedKey;
extern CFStringRef kFTSProgressTransferRateKey;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern CFStringRef kFTSProgressPercentageKey;
#endif

/* The keys of the dictionaries of a folder listing. */
extern CFStringRef kFTSListingNameKey;
extern CFStringRef kFTSListingTypeKey;
extern CFStringRef kFTSListingSizeKey;

/* The types of the items of a folder listing. */
enum {
	kFTSFileTypeFolder = 1,
	kFTSFileTypeFile = 2
};

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
/*
 * The C interface of the file transfer services (10.4 to 10.6). The
 * functions with a callback return at once. The callback gets the
 * refCon of OBEXFileTransferServicesSetUserRefCon.
 */
typedef struct OpaqueFileTransferServicesRef *OBEXFileTransferServicesRef;

/* A callback that gets the result of an operation. */
typedef void (*OBEXFileTransferServicesConnectionComplete)(void *userRefCon, OBEXFileTransferServicesRef inRef,
                                                           OBEXError status);
typedef void (*OBEXFileTransferServicesDisconnectionComplete)(void *userRefCon, OBEXFileTransferServicesRef inRef,
                                                              OBEXError status);
typedef void (*OBEXFileTransferServicesAbortComplete)(void *userRefCon, OBEXFileTransferServicesRef inRef,
                                                      OBEXError status);
typedef void (*OBEXFileTransferServicesSendFileComplete)(void *userRefCon, OBEXFileTransferServicesRef inRef,
                                                         OBEXError status);
typedef void (*OBEXFileTransferServicesCopyRemoteFileComplete)(void *userRefCon, OBEXFileTransferServicesRef inRef,
                                                               OBEXError status);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
typedef void (*OBEXFileTransferServicesFilePreparationComplete)(void *userRefCon, OBEXFileTransferServicesRef inRef,
                                                                OBEXError status);
#endif

/* A callback that gets the result of an operation and a folder or item name. */
typedef void (*OBEXFileTransferServicesPathChangeComplete)(void *userRefCon, OBEXFileTransferServicesRef inRef,
                                                           OBEXError status, CFStringRef path);
typedef void (*OBEXFileTransferServicesCreateFolderComplete)(void *userRefCon, OBEXFileTransferServicesRef inRef,
                                                             OBEXError status, CFStringRef folderName);
typedef void (*OBEXFileTransferServicesRemoveItemComplete)(void *userRefCon, OBEXFileTransferServicesRef inRef,
                                                           OBEXError status, CFStringRef itemName);

/* A callback that gets the result and the items of a folder listing. */
typedef void (*OBEXFileTransferServicesRetrieveFolderListingComplete)(void *userRefCon,
                                                                      OBEXFileTransferServicesRef inRef,
                                                                      OBEXError status, CFArrayRef listing);

/* A callback that gets a progress dictionary (see the kFTSProgress keys). */
typedef void (*OBEXFileTransferServicesSendFileProgress)(void *userRefCon, OBEXFileTransferServicesRef inRef,
                                                         CFDictionaryRef progressInfo);
typedef void (*OBEXFileTransferServicesCopyRemoteFileProgress)(void *userRefCon, OBEXFileTransferServicesRef inRef,
                                                               CFDictionaryRef progressInfo);

/* Create a file transfer services object for an OBEX session. */
extern OBEXFileTransferServicesRef OBEXFileTransferServicesCreateWithSession(OBEXSessionRef inSession);
/* Release a file transfer services object. */
extern void OBEXFileTransferServicesDelete(OBEXFileTransferServicesRef inRef);
/* Set the value that the callbacks get as their first argument. */
extern void OBEXFileTransferServicesSetUserRefCon(OBEXFileTransferServicesRef inRef, void *inUserRefCon);
/* Get the value that the callbacks get as their first argument. */
extern void *OBEXFileTransferServicesGetUserRefCon(OBEXFileTransferServicesRef inRef, void *inReserved);
/* Set the callback of the end of a connection. */
extern void OBEXFileTransferServicesSetConnectCallback(OBEXFileTransferServicesRef inRef, OBEXFileTransferServicesConnectionComplete inCallback);
/* Set the callback of the end of a disconnection. */
extern void OBEXFileTransferServicesSetDisconnectCallback(OBEXFileTransferServicesRef inRef, OBEXFileTransferServicesDisconnectionComplete inCallback);
/* Set the callback of the end of an abort. */
extern void OBEXFileTransferServicesSetAbortCallback(OBEXFileTransferServicesRef inRef, OBEXFileTransferServicesAbortComplete inCallback);
/* Set the callback of the end of a change of the current folder. */
extern void OBEXFileTransferServicesSetPathChangeCallback(OBEXFileTransferServicesRef inRef, OBEXFileTransferServicesPathChangeComplete inCallback);
/* Set the callback of the end of a folder creation. */
extern void OBEXFileTransferServicesSetCreateFolderCallback(OBEXFileTransferServicesRef inRef, OBEXFileTransferServicesCreateFolderComplete inCallback);
/* Set the callback of the end of an item removal. */
extern void OBEXFileTransferServicesSetRemoveItemCallback(OBEXFileTransferServicesRef inRef, OBEXFileTransferServicesRemoveItemComplete inCallback);
/* Set the callback that gets a folder listing. */
extern void OBEXFileTransferServicesSetRetrieveFolderListingCallback(OBEXFileTransferServicesRef inRef, OBEXFileTransferServicesRetrieveFolderListingComplete inCallback);
/* Set the callback of the progress of a send. */
extern void OBEXFileTransferServicesSetSendFileProgressCallback(OBEXFileTransferServicesRef inRef, OBEXFileTransferServicesSendFileProgress inCallback);
/* Set the callback of the end of a send. */
extern void OBEXFileTransferServicesSetSendFileCompleteCallback(OBEXFileTransferServicesRef inRef, OBEXFileTransferServicesSendFileComplete inCallback);
/* Set the callback of the progress of a copy from the remote device. */
extern void OBEXFileTransferServicesSetCopyRemoteFileProgressCallback(OBEXFileTransferServicesRef inRef, OBEXFileTransferServicesCopyRemoteFileProgress inCallback);
/* Set the callback of the end of a copy from the remote device. */
extern void OBEXFileTransferServicesSetCopyRemoteFileCompleteCallback(OBEXFileTransferServicesRef inRef, OBEXFileTransferServicesCopyRemoteFileComplete inCallback);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Set the callback of the end of the preparation of a file. */
extern void OBEXFileTransferServicesSetFilePreparationCompleteCallback(OBEXFileTransferServicesRef inRef, OBEXFileTransferServicesFilePreparationComplete inCallback);
#endif
/* Return the current folder on the remote device. */
extern CFStringRef OBEXFileTransferServicesCurrentPath(OBEXFileTransferServicesRef inRef);
/* Return YES while an operation is in progress. */
extern BOOL OBEXFileTransferServicesIsBusy(OBEXFileTransferServicesRef inRef);
/* Return YES while the object has a connection to the remote device. */
extern BOOL OBEXFileTransferServicesIsConnected(OBEXFileTransferServicesRef inRef);
/* Connect to the File Transfer service of the remote device. */
extern OBEXError OBEXFileTransferServicesConnectToFTPService(OBEXFileTransferServicesRef inRef);
/* Connect to the Object Push service of the remote device. */
extern OBEXError OBEXFileTransferServicesConnectToObjectPushService(OBEXFileTransferServicesRef inRef);
/* Disconnect from the remote device. */
extern OBEXError OBEXFileTransferServicesDisconnect(OBEXFileTransferServicesRef inRef);
/* Make the root folder the current folder. */
extern OBEXError OBEXFileTransferServicesChangeCurrentFolderToRoot(OBEXFileTransferServicesRef inRef);
/* Make the parent folder the current folder. */
extern OBEXError OBEXFileTransferServicesChangeCurrentFolderBackward(OBEXFileTransferServicesRef inRef);
/* Make a subfolder the current folder. */
extern OBEXError OBEXFileTransferServicesChangeCurrentFolderForward(OBEXFileTransferServicesRef inRef, CFStringRef inFolderName);
/* Create a folder in the current folder. */
extern OBEXError OBEXFileTransferServicesCreateFolder(OBEXFileTransferServicesRef inRef, CFStringRef inFolderName);
/* Remove a file or an empty folder from the current folder. */
extern OBEXError OBEXFileTransferServicesRemoveItem(OBEXFileTransferServicesRef inRef, CFStringRef inItemName);
/* Get the listing of the current folder. */
extern OBEXError OBEXFileTransferServicesRetrieveFolderListing(OBEXFileTransferServicesRef inRef);
/* Send a local file to the current folder. */
extern OBEXError OBEXFileTransferServicesSendFile(OBEXFileTransferServicesRef inRef, CFStringRef inLocalPathAndName);
/* Copy a file of the current folder to a local path. */
extern OBEXError OBEXFileTransferServicesCopyRemoteFile(OBEXFileTransferServicesRef inRef, CFStringRef inRemoteFileName, CFStringRef inLocalPathAndName);
/* Send data as a file to the current folder. */
extern OBEXError OBEXFileTransferServicesSendData(OBEXFileTransferServicesRef inRef, CFDataRef inData, CFStringRef inType, CFStringRef inName);
/* Get the default vCard of the remote device. */
extern OBEXError OBEXFileTransferServicesGetDefaultVCard(OBEXFileTransferServicesRef inRef, CFStringRef inLocalPathAndName);
/* Stop the current operation. */
extern OBEXError OBEXFileTransferServicesAbort(OBEXFileTransferServicesRef inRef);
#endif

/* The file transfer services of a remote device. The delegate gets the
   messages of OBEXFileTransferServicesDelegate. */
@interface OBEXFileTransferServices : NSObject {
	void *_retro_OBEXFileTransferServices_reserved[20];
}
+ (OBEXFileTransferServices *)withOBEXSession:(IOBluetoothOBEXSession *)inOBEXSession;
- (id)initWithOBEXSession:(IOBluetoothOBEXSession *)inOBEXSession;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The object that gets the messages of OBEXFileTransferServicesDelegate. */
@property (assign) id delegate;
#else
- (id)delegate;
- (void)setDelegate:(id)inDelegate;
#endif
- (NSString *)currentPath;
- (BOOL)isBusy;
- (BOOL)isConnected;
- (OBEXError)connectToFTPService;
- (OBEXError)connectToObjectPushService;
- (OBEXError)disconnect;
- (OBEXError)changeCurrentFolderToRoot;
- (OBEXError)changeCurrentFolderBackward;
- (OBEXError)changeCurrentFolderForwardToPath:(NSString *)inDirName;
- (OBEXError)createFolder:(NSString *)inDirName;
- (OBEXError)removeItem:(NSString *)inItemName;
- (OBEXError)retrieveFolderListing;
- (OBEXError)sendFile:(NSString *)inLocalPathAndName;
- (OBEXError)copyRemoteFile:(NSString *)inRemoteFileName toLocalPath:(NSString *)inLocalPathAndName;
- (OBEXError)sendData:(NSData *)inData type:(NSString *)inType name:(NSString *)inName;
- (OBEXError)getDefaultVCard:(NSString *)inLocalPathAndName;
- (OBEXError)abort;
@end

/* The messages that the delegate gets. */
@interface NSObject (OBEXFileTransferServicesDelegate)
- (void)fileTransferServicesConnectionComplete:(OBEXFileTransferServices *)inServices error:(OBEXError)inError;
- (void)fileTransferServicesDisconnectionComplete:(OBEXFileTransferServices *)inServices error:(OBEXError)inError;
- (void)fileTransferServicesAbortComplete:(OBEXFileTransferServices *)inServices error:(OBEXError)inError;
- (void)fileTransferServicesRemoveItemComplete:(OBEXFileTransferServices *)inServices error:(OBEXError)inError
                                   removedItem:(NSString *)inItemName;
- (void)fileTransferServicesCreateFolderComplete:(OBEXFileTransferServices *)inServices error:(OBEXError)inError
                                          folder:(NSString *)inFolderName;
- (void)fileTransferServicesPathChangeComplete:(OBEXFileTransferServices *)inServices error:(OBEXError)inError
                                     finalPath:(NSString *)inPath;
- (void)fileTransferServicesRetrieveFolderListingComplete:(OBEXFileTransferServices *)inServices
                                                    error:(OBEXError)inError listing:(NSArray *)inListing;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (void)fileTransferServicesFilePreparationComplete:(OBEXFileTransferServices *)inServices error:(OBEXError)inError;
#endif
- (void)fileTransferServicesSendFileProgress:(OBEXFileTransferServices *)inServices
                                transferProgress:(NSDictionary *)inProgressDescription;
- (void)fileTransferServicesSendFileComplete:(OBEXFileTransferServices *)inServices error:(OBEXError)inError;
- (void)fileTransferServicesCopyRemoteFileProgress:(OBEXFileTransferServices *)inServices
                                  transferProgress:(NSDictionary *)inProgressDescription;
- (void)fileTransferServicesCopyRemoteFileComplete:(OBEXFileTransferServices *)inServices error:(OBEXError)inError;
@end
