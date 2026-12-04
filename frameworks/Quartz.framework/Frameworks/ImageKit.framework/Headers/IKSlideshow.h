/*
 * IKSlideshow.h: a slideshow of images or PDF pages on the full screen.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Kit documentation.
 */
#import <AppKit/AppKit.h>

/* The modes of a slideshow. */
extern NSString * const IKSlideshowModeImages;
extern NSString * const IKSlideshowModePDF;
extern NSString * const IKSlideshowModeOther;

/* The keys of the options. */
extern NSString * const IKSlideshowWrapAround;
extern NSString * const IKSlideshowStartPaused;
extern NSString * const IKSlideshowStartIndex;
extern NSString * const IKSlideshowPDFDisplayBox;
extern NSString * const IKSlideshowPDFDisplayMode;
extern NSString * const IKSlideshowPDFDisplaysAsBook;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
extern NSString * const IKSlideshowScreen;
extern NSString * const IKSlideshowAudioFile;
#endif

/* The applications to which a slideshow item can be exported. */
extern NSString * const IK_iPhotoBundleIdentifier;
extern NSString * const IK_ApertureBundleIdentifier;
extern NSString * const IK_MailBundleIdentifier;

/* The data source of a slideshow. */
@protocol IKSlideshowDataSource
- (NSUInteger)numberOfSlideshowItems;
- (id)slideshowItemAtIndex:(NSUInteger)index;
@end

/* The optional methods of the data source. */
@interface NSObject (IKSlideshowDataSource)
- (NSString *)nameOfSlideshowItemAtIndex:(NSUInteger)index;
- (BOOL)canExportSlideshowItemAtIndex:(NSUInteger)index toApplication:(NSString *)applicationBundleIdentifier;
- (void)slideshowWillStart;
- (void)slideshowDidStop;
- (void)slideshowDidChangeCurrentIndex:(NSUInteger)newIndex;
@end

@interface IKSlideshow : NSObject
{
@private
	id _slideshowPrivateData;
}
+ (IKSlideshow *)sharedSlideshow;
- (NSTimeInterval)autoPlayDelay;
- (void)setAutoPlayDelay:(NSTimeInterval)delay;
- (void)runSlideshowWithDataSource:(id)dataSource inMode:(NSString *)slideshowMode
    options:(NSDictionary *)slideshowOptions;
- (void)stopSlideshow:(id)sender;
- (void)reloadData;
- (void)reloadSlideshowItemAtIndex:(NSUInteger)index;
- (NSUInteger)indexOfCurrentSlideshowItem;
+ (BOOL)canExportToApplication:(NSString *)applicationBundleIdentifier;
+ (void)exportSlideshowItem:(id)item toApplication:(NSString *)applicationBundleIdentifier;
@end
