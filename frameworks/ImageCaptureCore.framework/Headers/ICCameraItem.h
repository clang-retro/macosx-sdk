/*
 * ICCameraItem.h: the items of a camera (files and folders).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Capture Core documentation.
 */
#ifndef _IMAGECAPTURECORE_ICCAMERAITEM_H
#define _IMAGECAPTURECORE_ICCAMERAITEM_H

#import <Foundation/Foundation.h>
#import <ApplicationServices/ApplicationServices.h>
#import <ImageCaptureCore/ICCommonConstants.h>

@class ICCameraDevice, ICCameraFolder;

/* An item of a camera. */
@interface ICCameraItem : NSObject {
@private
	id _retro_ICCameraItem_reserved[1];
}
/* The camera and the folder of the item. */
@property(readonly) ICCameraDevice *device;
@property(readonly) ICCameraFolder *parentFolder;
/* The name and the uniform type identifier of the item. */
@property(readonly) NSString *name;
@property(readonly) NSString *UTI;
/* Tell if the item is locked, is a raw image, or is in temporary storage. */
@property(readonly, getter=isLocked) BOOL locked;
@property(readonly, getter=isRaw) BOOL raw;
@property(readonly, getter=isInTemporaryStore) BOOL inTemporaryStore;
/* The dates of the item. */
@property(readonly) NSDate *creationDate;
@property(readonly) NSDate *modificationDate;
/* The thumbnail and the metadata, or NULL when they are not available yet. */
@property(readonly) CGImageRef thumbnailIfAvailable;
@property(readonly) NSDictionary *metadataIfAvailable;
/* The custom data of the user. */
@property(readonly) NSMutableDictionary *userData;
/* The PTP object handle of the item. */
@property(readonly) unsigned int ptpObjectHandle;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The path of the item in the file system. */
@property(readonly) NSString *fileSystemPath;
/* Tell if the item was added after the list of items was complete. */
@property(readonly, getter=wasAddedAfterContentCatalogCompleted) BOOL addedAfterContentCatalogCompleted;
#endif
@end

/* A folder of a camera. */
@interface ICCameraFolder : ICCameraItem {
@private
	id _retro_ICCameraFolder_reserved[1];
}
/* The items in the folder. */
@property(readonly) NSArray *contents;
@end

/* A file of a camera. */
@interface ICCameraFile : ICCameraItem {
@private
	id _retro_ICCameraFile_reserved[1];
}
/* The size of the file in bytes. */
@property(readonly) off_t fileSize;
/* The orientation of the image. */
@property(assign) ICEXIFOrientationType orientation;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The duration of a movie or a sound in seconds. */
@property(readonly) double duration;
/* The sidecar files of the file. */
@property(readonly) NSArray *sidecarFiles;
#endif
@end

#endif /* _IMAGECAPTURECORE_ICCAMERAITEM_H */
