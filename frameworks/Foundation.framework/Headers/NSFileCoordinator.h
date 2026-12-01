/*
 * NSFileCoordinator.h: coordinate the reads and the writes of files and
 * directories between processes and between file presenters (10.7 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

@class NSArray, NSError, NSMutableDictionary, NSURL;
@protocol NSFilePresenter;

/* Options for a coordinated read. */
enum {
	NSFileCoordinatorReadingWithoutChanges = 1 << 0,
	NSFileCoordinatorReadingResolvesSymbolicLink = 1 << 1
};
typedef NSUInteger NSFileCoordinatorReadingOptions;

/* Options for a coordinated write. */
enum {
	NSFileCoordinatorWritingForDeleting = 1 << 0,
	NSFileCoordinatorWritingForMoving = 1 << 1,
	NSFileCoordinatorWritingForMerging = 1 << 2,
	NSFileCoordinatorWritingForReplacing = 1 << 3
};
typedef NSUInteger NSFileCoordinatorWritingOptions;

/* Makes sure that only one object at a time writes an item, and tells
 * the file presenters about each read and write. */
@interface NSFileCoordinator : NSObject {
@private
	id _retro_accessArbiter;
	id _retro_fileReactor;
	id _retro_purposeID;
	NSURL *_retro_recentFilePresenterURL;
	id _retro_accessClaimIDOrIDs;
	BOOL _retro_isCancelled;
	NSMutableDictionary *_retro_movedItems;
}
+ (void)addFilePresenter:(id <NSFilePresenter>)filePresenter;
+ (void)removeFilePresenter:(id <NSFilePresenter>)filePresenter;
+ (NSArray *)filePresenters;
- (id)initWithFilePresenter:(id <NSFilePresenter>)filePresenterOrNil;
#if NS_BLOCKS_AVAILABLE
- (void)coordinateReadingItemAtURL:(NSURL *)url options:(NSFileCoordinatorReadingOptions)options error:(NSError **)outError byAccessor:(void (^)(NSURL *newURL))reader;
- (void)coordinateWritingItemAtURL:(NSURL *)url options:(NSFileCoordinatorWritingOptions)options error:(NSError **)outError byAccessor:(void (^)(NSURL *newURL))writer;
- (void)coordinateReadingItemAtURL:(NSURL *)readingURL options:(NSFileCoordinatorReadingOptions)readingOptions writingItemAtURL:(NSURL *)writingURL options:(NSFileCoordinatorWritingOptions)writingOptions error:(NSError **)outError byAccessor:(void (^)(NSURL *newReadingURL, NSURL *newWritingURL))readerWriter;
- (void)coordinateWritingItemAtURL:(NSURL *)url1 options:(NSFileCoordinatorWritingOptions)options1 writingItemAtURL:(NSURL *)url2 options:(NSFileCoordinatorWritingOptions)options2 error:(NSError **)outError byAccessor:(void (^)(NSURL *newURL1, NSURL *newURL2))writer;
- (void)prepareForReadingItemsAtURLs:(NSArray *)readingURLs options:(NSFileCoordinatorReadingOptions)readingOptions writingItemsAtURLs:(NSArray *)writingURLs options:(NSFileCoordinatorWritingOptions)writingOptions error:(NSError **)outError byAccessor:(void (^)(void (^completionHandler)(void)))batchAccessor;
#endif
- (void)itemAtURL:(NSURL *)oldURL didMoveToURL:(NSURL *)newURL;
- (void)cancel;
@end

#endif
