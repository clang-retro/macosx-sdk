/*
 * NSNib.h: a nib file in memory that the program can load more than
 * one time (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/AppKitDefines.h>

@class NSArray, NSBundle, NSDictionary, NSString, NSURL;

/* The keys of the name table of -instantiateNibWithExternalNameTable:. */
APPKIT_EXTERN NSString *NSNibOwner AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSNibTopLevelObjects AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* A nib file. */
@interface NSNib : NSObject <NSCoding> {
@private
	void *_retro_NSNib_reserved[6];
}
- (id)initWithContentsOfURL:(NSURL *)nibFileURL;
- (id)initWithNibNamed:(NSString *)nibName bundle:(NSBundle *)bundle;
- (BOOL)instantiateNibWithExternalNameTable:(NSDictionary *)externalNameTable;
- (BOOL)instantiateNibWithOwner:(id)owner topLevelObjects:(NSArray **)topLevelObjects;
@end
