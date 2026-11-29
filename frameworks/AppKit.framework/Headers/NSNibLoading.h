/*
 * NSNibLoading.h: load a nib file with the classes of NSBundle.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSBundle.h>
#import <AppKit/AppKitDefines.h>

@class NSDictionary, NSString;

/* The methods of NSBundle that load a nib file. */
@interface NSBundle (NSNibLoading)
+ (BOOL)loadNibFile:(NSString *)fileName externalNameTable:(NSDictionary *)context withZone:(NSZone *)zone;
+ (BOOL)loadNibNamed:(NSString *)nibName owner:(id)owner;
- (BOOL)loadNibFile:(NSString *)fileName externalNameTable:(NSDictionary *)context withZone:(NSZone *)zone;
@end

/* The method that the objects of a nib file get after the load. */
@interface NSObject (NSNibAwaking)
- (void)awakeFromNib;
@end
