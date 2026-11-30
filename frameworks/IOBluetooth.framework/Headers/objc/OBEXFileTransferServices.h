/*
 * OBEXFileTransferServices.h: file transfers with the OBEX File
 * Transfer and Object Push services of a remote device (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#import <Foundation/NSObject.h>
#import <IOBluetooth/OBEX.h>

@class NSArray, NSData, NSDictionary, NSString, IOBluetoothOBEXSession;

/* The keys of the progress dictionaries. */
extern NSString *const kFTSProgressBytesTransferredKey;
extern NSString *const kFTSProgressBytesTotalKey;
extern NSString *const kFTSProgressPrecentageKey;
extern NSString *const kFTSProgressEstimatedTimeKey;
extern NSString *const kFTSProgressTimeElapsedKey;
extern NSString *const kFTSProgressTransferRateKey;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern NSString *const kFTSProgressPercentageKey;
#endif

/* The keys of the dictionaries of a folder listing. */
extern NSString *const kFTSListingNameKey;
extern NSString *const kFTSListingTypeKey;
extern NSString *const kFTSListingSizeKey;

/* The file transfer services of a remote device. The delegate gets the
   messages of OBEXFileTransferServicesDelegate. */
@interface OBEXFileTransferServices : NSObject {
	void *_retro_OBEXFileTransferServices_reserved[20];
}
+ (id)withOBEXSession:(IOBluetoothOBEXSession *)inOBEXSession;
- (id)initWithOBEXSession:(IOBluetoothOBEXSession *)inOBEXSession;
- (id)delegate;
- (void)setDelegate:(id)inDelegate;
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
- (void)fileTransferServicesFilePreparationComplete:(OBEXFileTransferServices *)inServices error:(OBEXError)inError;
- (void)fileTransferServicesSendFileProgress:(OBEXFileTransferServices *)inServices
                                transferProgress:(NSDictionary *)inProgressDescription;
- (void)fileTransferServicesSendFileComplete:(OBEXFileTransferServices *)inServices error:(OBEXError)inError;
- (void)fileTransferServicesCopyRemoteFileProgress:(OBEXFileTransferServices *)inServices
                                  transferProgress:(NSDictionary *)inProgressDescription;
- (void)fileTransferServicesCopyRemoteFileComplete:(OBEXFileTransferServices *)inServices error:(OBEXError)inError;
@end
