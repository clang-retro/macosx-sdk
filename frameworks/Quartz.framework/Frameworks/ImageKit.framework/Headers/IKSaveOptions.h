/*
 * IKSaveOptions.h: an accessory view for a save panel that sets the
 * file type and the options of an image file.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Kit documentation.
 */
#import <AppKit/AppKit.h>

@interface IKSaveOptions : NSObject
{
@private
	void *_privateData;
}
- (id)initWithImageProperties:(NSDictionary *)imageProperties imageUTType:(NSString *)imageUTType;
- (void)addSaveOptionsAccessoryViewToSavePanel:(NSSavePanel *)savePanel;
- (NSDictionary *)imageProperties;
- (NSString *)imageUTType;
- (NSDictionary *)userSelection;
@end
