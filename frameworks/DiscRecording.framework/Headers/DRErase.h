/*
 * DRErase.h: an erase of rewritable media (Objective-C).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording documentation.
 */
#import <Foundation/Foundation.h>
#import <DiscRecording/DRCoreErase.h>

@class DRDevice;

/* An erase. */
@interface DRErase : NSObject {
	void *_retro_DRErase_reserved[1];
}
+ (DRErase *)eraseForDevice:(DRDevice *)device;
- (id)initWithDevice:(DRDevice *)device;
- (void)start;
- (NSDictionary *)status;
- (NSDictionary *)properties;
- (void)setProperties:(NSDictionary *)properties;
- (DRDevice *)device;
@end

/* Short ways to read and change the properties. */
@interface DRErase (PropertyConvenienceMethods)
- (NSString *)eraseType;
- (void)setEraseType:(NSString *)type;
@end

/* The notification, property keys and values of an erase. */
extern NSString *const DREraseStatusChangedNotification;
extern NSString *const DREraseTypeComplete;
extern NSString *const DREraseTypeKey;
extern NSString *const DREraseTypeQuick;
