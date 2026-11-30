/*
 * QCRenderer.h: the object that renders a composition into an OpenGL context (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Quartz Composer documentation.
 */
#import <AppKit/AppKit.h>
#include <OpenGL/OpenGL.h>
#include <ApplicationServices/ApplicationServices.h>
#import <QuartzComposer/QCCompositionRenderer.h>

@class QCComposition;

/* The keys of the arguments of renderAtTime:arguments:. */
extern NSString * const QCRendererEventKey;
extern NSString * const QCRendererMouseLocationKey;

@interface QCRenderer : NSObject
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
	<QCCompositionRenderer>
#endif
{
@private
	void *_QCRendererPrivate;
}
- (id)initWithOpenGLContext:(NSOpenGLContext *)context pixelFormat:(NSOpenGLPixelFormat *)format file:(NSString *)path;
- (BOOL)renderAtTime:(NSTimeInterval)time arguments:(NSDictionary *)arguments;
- (NSDictionary *)attributes;
- (NSArray *)inputKeys;
- (NSArray *)outputKeys;
- (BOOL)setValue:(id)value forInputKey:(NSString *)key;
- (id)valueForInputKey:(NSString *)key;
- (id)valueForOutputKey:(NSString *)key;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (id)initWithComposition:(QCComposition *)composition colorSpace:(CGColorSpaceRef)colorSpace AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (id)initWithCGLContext:(CGLContextObj)context pixelFormat:(CGLPixelFormatObj)format colorSpace:(CGColorSpaceRef)colorSpace composition:(QCComposition *)composition AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (id)initOffScreenWithSize:(NSSize)size colorSpace:(CGColorSpaceRef)colorSpace composition:(QCComposition *)composition AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (QCComposition *)composition AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSTimeInterval)renderingTimeForTime:(NSTimeInterval)time arguments:(NSDictionary *)arguments AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSImage *)snapshotImage AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (id)createSnapshotImageOfType:(NSString *)type AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
