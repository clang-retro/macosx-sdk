/*
 * FIFinderSync.h: the principal class of a Finder Sync extension
 * (macOS 10.10 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Finder Sync documentation.
 */
#import <AppKit/AppKit.h>

/* The kinds of menu that the Finder asks the extension for. */
enum {
	FIMenuKindContextualMenuForItems = 0,
	FIMenuKindContextualMenuForContainer = 1,
	FIMenuKindContextualMenuForSidebar = 2,
	FIMenuKindToolbarItemMenu = 3
};
typedef NSUInteger FIMenuKind;

/* The object that sets badges and observes folders for the Finder. */
@interface FIFinderSyncController : NSExtensionContext
+ (FIFinderSyncController *)defaultController;
@property (copy) NSSet *directoryURLs;
- (void)setBadgeImage:(NSImage *)image label:(NSString *)label forBadgeIdentifier:(NSString *)badgeID;
- (void)setBadgeIdentifier:(NSString *)badgeID forURL:(NSURL *)url;
- (NSURL *)targetedURL;
- (NSArray *)selectedItemURLs;
- (NSDate *)lastUsedDateForItemWithURL:(NSURL *)itemURL;
- (void)setLastUsedDate:(NSDate *)lastUsedDate forItemWithURL:(NSURL *)itemURL
		completion:(void (^)(NSError *error))completion;
- (void)setTagData:(NSData *)tagData forItemWithURL:(NSURL *)itemURL
		completion:(void (^)(NSError *error))completion;
- (NSData *)tagDataForItemWithURL:(NSURL *)itemURL;
@end

/* The methods that the Finder calls on the extension. */
@protocol FIFinderSyncProtocol
@optional
- (NSMenu *)menuForMenuKind:(FIMenuKind)menuKind;
- (void)beginObservingDirectoryAtURL:(NSURL *)url;
- (void)endObservingDirectoryAtURL:(NSURL *)url;
- (void)requestBadgeIdentifierForURL:(NSURL *)url;
@property (readonly, copy) NSString *toolbarItemName;
@property (readonly, copy) NSImage *toolbarItemImage;
@property (readonly, copy) NSString *toolbarItemToolTip;
@end

/* The base class of the principal class of the extension. */
@interface FIFinderSync : NSObject <FIFinderSyncProtocol, NSExtensionRequestHandling>
@end
