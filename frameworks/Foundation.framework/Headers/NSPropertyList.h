/*
 * NSPropertyList.h: read and write property lists (10.2 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>
#include <CoreFoundation/CFPropertyList.h>

@class NSData, NSString, NSError, NSInputStream, NSOutputStream;

/* How mutable the objects of a property list that is read are. */
typedef enum {
	NSPropertyListImmutable = kCFPropertyListImmutable,
	NSPropertyListMutableContainers = kCFPropertyListMutableContainers,
	NSPropertyListMutableContainersAndLeaves = kCFPropertyListMutableContainersAndLeaves
} NSPropertyListMutabilityOptions;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1020
/* The formats of a property list (Mac OS X 10.2 and later). */
typedef enum {
	NSPropertyListOpenStepFormat = kCFPropertyListOpenStepFormat,
	NSPropertyListXMLFormat_v1_0 = kCFPropertyListXMLFormat_v1_0,
	NSPropertyListBinaryFormat_v1_0 = kCFPropertyListBinaryFormat_v1_0
} NSPropertyListFormat;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The options of the methods that read and write property lists. */
typedef NSUInteger NSPropertyListReadOptions;
typedef NSUInteger NSPropertyListWriteOptions;
#endif

/* Changes property lists to and from data. */
@interface NSPropertyListSerialization : NSObject {
	void *_retro_NSPropertyListSerialization_reserved[6];
}
+ (BOOL)propertyList:(id)plist isValidForFormat:(NSPropertyListFormat)format;
+ (NSData *)dataFromPropertyList:(id)plist format:(NSPropertyListFormat)format errorDescription:(NSString **)errorString;
+ (id)propertyListFromData:(NSData *)data mutabilityOption:(NSPropertyListMutabilityOptions)opt format:(NSPropertyListFormat *)format errorDescription:(NSString **)errorString;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
+ (NSData *)dataWithPropertyList:(id)propertyList format:(NSPropertyListFormat)format options:(NSPropertyListWriteOptions)opts error:(NSError **)error;
+ (id)propertyListWithData:(NSData *)data options:(NSPropertyListReadOptions)opts format:(NSPropertyListFormat *)format error:(NSError **)error;
+ (id)propertyListWithStream:(NSInputStream *)stream options:(NSPropertyListReadOptions)opts format:(NSPropertyListFormat *)format error:(NSError **)error;
+ (NSInteger)writePropertyList:(id)propertyList toStream:(NSOutputStream *)toStream format:(NSPropertyListFormat)format options:(NSPropertyListWriteOptions)opts error:(NSError **)error;
#endif
@end
#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1020 */

