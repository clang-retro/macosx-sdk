/*
 * IMAVManager.h: the object that shares the video and audio of a program in an iChat Theater session (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Instant Message documentation.
 */
#import <Foundation/Foundation.h>
#include <QuartzCore/CoreVideo.h>
#include <OpenGL/OpenGL.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The notifications of the AV manager. */
extern NSString * const IMAVManagerStateChangedNotification AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const IMAVManagerURLToShareChangedNotification AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The states of the AV manager. */
typedef enum {
	IMAVInactive = 0,
	IMAVRequested = 1,
	IMAVShuttingDown = 2,
	IMAVStartingUp = 3,
	IMAVPending = 4,
	IMAVRunning = 5
} IMAVManagerState;

/* How iChat sends the video (bit masks). */
typedef enum {
	IMVideoOptimizationDefault = 0,
	IMVideoOptimizationStills = 1 << 0,
	IMVideoOptimizationReplacement = 1 << 1
} IMVideoOptimizationOptions;

@interface IMAVManager : NSObject
+ (IMAVManager *)sharedAVManager;
- (IMAVManagerState)state;
- (void)setVideoDataSource:(id)dataSource;
- (id)videoDataSource;
- (void)setVideoOptimizationOptions:(IMVideoOptimizationOptions)options;
- (IMVideoOptimizationOptions)videoOptimizationOptions;
- (void)setNumberOfAudioChannels:(NSInteger)count;
- (NSInteger)numberOfAudioChannels;
- (NSString *)audioDeviceUID;
- (NSArray *)audioDeviceChannels;
- (void)start;
- (void)stop;
@end

/* The methods of the video data source. Give the pixel buffer methods
   or the OpenGL methods. */
@interface NSObject (IMVideoDataSource)
- (void)getPixelBufferPixelFormat:(OSType *)pixelFormatOut;
- (BOOL)renderIntoPixelBuffer:(CVPixelBufferRef)buffer forTime:(CVTimeStamp *)timeStamp;
- (void)getOpenGLBufferContext:(CGLContextObj *)contextOut pixelFormat:(CGLPixelFormatObj *)pixelFormatOut;
- (BOOL)renderIntoOpenGLBuffer:(CVOpenGLBufferRef)buffer onScreen:(int *)screenInOut forTime:(CVTimeStamp *)timeStamp;
@end
#endif
