/*
 * QCView.h: a view that renders a composition (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Quartz Composer documentation.
 */
#import <AppKit/AppKit.h>
#include <OpenGL/OpenGL.h>
#import <QuartzComposer/QCCompositionRenderer.h>

@class QCComposition;

/* The notifications of a QCView. */
extern NSString * const QCViewDidStartRenderingNotification;
extern NSString * const QCViewDidStopRenderingNotification;
extern NSString * const QCViewDidEnterFullScreenNotification;
extern NSString * const QCViewDidExitFullScreenNotification;
/* Mac OS X 10.4 only. */
extern NSString * const QCViewDidLoadCompositionNotification;

@interface QCView : NSView
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
	<QCCompositionRenderer>
#endif
{
@private
	void *_QCViewPrivate;
}
- (BOOL)loadCompositionFromFile:(NSString *)path;
- (void)unloadComposition;
- (void)setEraseColor:(NSColor *)color;
- (NSColor *)eraseColor;
- (void)erase;
- (void)setMaxRenderingFrameRate:(float)maxFPS;
- (float)maxRenderingFrameRate;
- (BOOL)startRendering;
- (void)stopRendering;
- (BOOL)isRendering;
- (NSImage *)snapshotImage;
- (IBAction)start:(id)sender;
- (IBAction)stop:(id)sender;

/* The inputs and outputs of the composition. */
- (NSDictionary *)attributes;
- (NSArray *)inputKeys;
- (NSArray *)outputKeys;
- (BOOL)setValue:(id)value forInputKey:(NSString *)key;
- (id)valueForInputKey:(NSString *)key;
- (id)valueForOutputKey:(NSString *)key;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (BOOL)loadCompositionFromData:(NSData *)data AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)loadComposition:(QCComposition *)composition AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (QCComposition *)loadedComposition AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setAutostartsRendering:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)autostartsRendering AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setEventForwardingMask:(NSUInteger)mask AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSUInteger)eventForwardingMask AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)renderAtTime:(NSTimeInterval)time arguments:(NSDictionary *)arguments AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)pauseRendering AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)isPausedRendering AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)resumeRendering AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (id)createSnapshotImageOfType:(NSString *)type AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSOpenGLContext *)openGLContext AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSOpenGLPixelFormat *)openGLPixelFormat AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (IBAction)play:(id)sender AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
