/*
 * QTSampleBuffer.h: the buffers of media samples that capture outputs give (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <Foundation/Foundation.h>
#import <QTKit/QTKitDefines.h>
#import <QTKit/QTTime.h>
#import <QTKit/QTFormatDescription.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* The reserved words of the classes here give the instance sizes of
 * the classes on Mac OS X 10.5 (measured). */
/* The attributes of a sample buffer. */
QTKIT_EXTERN NSString *const QTSampleBufferSMPTETimeAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTSampleBufferDateRecordedAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTSampleBufferHostTimeAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTSampleBufferSceneChangeTypeAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTSampleBufferExplicitSceneChange AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTSampleBufferTimeStampDiscontinuitySceneChange AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* A buffer of samples of one format. */
@interface QTSampleBuffer : NSObject {
@private
	void *_retro_QTSampleBuffer_reserved[4];
}
- (void *)bytesForAllSamples;
- (unsigned)lengthForAllSamples;
- (QTFormatDescription *)formatDescription;
- (QTTime)duration;
- (QTTime)decodeTime;
- (QTTime)presentationTime;
- (unsigned)numberOfSamples;
- (NSDictionary *)sampleBufferAttributes;
- (id)attributeForKey:(NSString *)key;
- (void)incrementSampleUseCount;
- (void)decrementSampleUseCount;
@end

#endif
