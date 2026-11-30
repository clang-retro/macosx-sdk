/*
 * NSPropertyList.h: read and write property lists (10.2 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>
#include <CoreFoundation/CFPropertyList.h>

@class NSData, NSString;

/* How mutable the objects of a property list that is read are. */
typedef enum {
	NSPropertyListImmutable = kCFPropertyListImmutable,
	NSPropertyListMutableContainers = kCFPropertyListMutableContainers,
	NSPropertyListMutableContainersAndLeaves = kCFPropertyListMutableContainersAndLeaves
} NSPropertyListMutabilityOptions;

/* The formats of a property list. */
typedef enum {
	NSPropertyListOpenStepFormat = kCFPropertyListOpenStepFormat,
	NSPropertyListXMLFormat_v1_0 = kCFPropertyListXMLFormat_v1_0,
	NSPropertyListBinaryFormat_v1_0 = kCFPropertyListBinaryFormat_v1_0
} NSPropertyListFormat;

/* Changes property lists to and from data. */
@interface NSPropertyListSerialization : NSObject {
	void *_retro_NSPropertyListSerialization_reserved[6];
}
+ (BOOL)propertyList:(id)plist isValidForFormat:(NSPropertyListFormat)format;
+ (NSData *)dataFromPropertyList:(id)plist format:(NSPropertyListFormat)format errorDescription:(NSString **)errorString;
+ (id)propertyListFromData:(NSData *)data mutabilityOption:(NSPropertyListMutabilityOptions)opt format:(NSPropertyListFormat *)format errorDescription:(NSString **)errorString;
@end
