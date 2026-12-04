/*
 * QCPlugIn.h: the base class of custom patches (plug-ins) of Quartz Composer, and the protocols of their images (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Quartz Composer documentation.
 */
#import <AppKit/AppKit.h>
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
#include <ApplicationServices/ApplicationServices.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class QCPlugInViewController;

/* The keys of the attributes of a plug-in. */
extern NSString * const QCPlugInAttributeNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCPlugInAttributeDescriptionKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCPlugInAttributeCopyrightKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
extern NSString * const QCPlugInAttributeCategoriesKey AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern NSString * const QCPlugInAttributeExamplesKey AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

/* The keys of the arguments of execute:atTime:withArguments:. */
extern NSString * const QCPlugInExecutionArgumentEventKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCPlugInExecutionArgumentMouseLocationKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The pixel formats of image buffers. */
extern NSString * const QCPlugInPixelFormatARGB8 AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCPlugInPixelFormatBGRA8 AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCPlugInPixelFormatRGBAf AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCPlugInPixelFormatI8 AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString * const QCPlugInPixelFormatIf AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* When a plug-in executes. */
typedef enum {
	kQCPlugInExecutionModeProvider = 1,
	kQCPlugInExecutionModeProcessor,
	kQCPlugInExecutionModeConsumer
} QCPlugInExecutionMode;

/* How a plug-in depends on time. */
typedef enum {
	kQCPlugInTimeModeNone = 0,
	kQCPlugInTimeModeIdle,
	kQCPlugInTimeModeTimeBase
} QCPlugInTimeMode;

/* The functions that release the memory of an output image. */
typedef void (*QCPlugInBufferReleaseCallback)(const void *address, void *context);
typedef void (*QCPlugInTextureReleaseCallback)(CGLContextObj cgl_ctx, GLuint name, void *context);

/* The execution context of a plug-in. */
@protocol QCPlugInContext
- (NSURL *)compositionURL;
- (CGColorSpaceRef)colorSpace;
- (CGLContextObj)CGLContextObj;
- (NSRect)bounds;
- (NSMutableDictionary *)userInfo;
- (void)logMessage:(NSString *)format, ...;
- (id)outputImageProviderFromBufferWithPixelFormat:(NSString *)format pixelsWide:(NSUInteger)width pixelsHigh:(NSUInteger)height baseAddress:(const void *)baseAddress bytesPerRow:(NSUInteger)rowBytes releaseCallback:(QCPlugInBufferReleaseCallback)callback releaseContext:(void *)context colorSpace:(CGColorSpaceRef)colorSpace shouldColorMatch:(BOOL)colorMatch;
- (id)outputImageProviderFromTextureWithPixelFormat:(NSString *)format pixelsWide:(NSUInteger)width pixelsHigh:(NSUInteger)height name:(GLuint)name flipped:(BOOL)flipped releaseCallback:(QCPlugInTextureReleaseCallback)callback releaseContext:(void *)context colorSpace:(CGColorSpaceRef)colorSpace shouldColorMatch:(BOOL)colorMatch;
@end

/* An image on an input port. */
@protocol QCPlugInInputImageSource
- (NSRect)imageBounds;
- (CGColorSpaceRef)imageColorSpace;
- (BOOL)shouldColorMatch;
- (BOOL)lockBufferRepresentationWithPixelFormat:(NSString *)format colorSpace:(CGColorSpaceRef)colorSpace forBounds:(NSRect)bounds;
- (NSUInteger)bufferPixelsWide;
- (NSUInteger)bufferPixelsHigh;
- (NSString *)bufferPixelFormat;
- (CGColorSpaceRef)bufferColorSpace;
- (const void *)bufferBaseAddress;
- (NSUInteger)bufferBytesPerRow;
- (void)unlockBufferRepresentation;
- (BOOL)lockTextureRepresentationWithColorSpace:(CGColorSpaceRef)colorSpace forBounds:(NSRect)bounds;
- (CGColorSpaceRef)textureColorSpace;
- (NSUInteger)texturePixelsWide;
- (NSUInteger)texturePixelsHigh;
- (GLenum)textureTarget;
- (GLuint)textureName;
- (BOOL)textureFlipped;
- (const GLfloat *)textureMatrix;
- (void)bindTextureRepresentationToCGLContext:(CGLContextObj)cgl_ctx textureUnit:(GLenum)unit normalizeCoordinates:(BOOL)flag;
- (void)unbindTextureRepresentationFromCGLContext:(CGLContextObj)cgl_ctx textureUnit:(GLenum)unit;
- (void)unlockTextureRepresentation;
@end

/* An object that gives the image of an output port. */
@protocol QCPlugInOutputImageProvider
- (NSRect)imageBounds;
- (CGColorSpaceRef)imageColorSpace;
- (BOOL)shouldColorMatch;
- (NSArray *)supportedBufferPixelFormats;
- (BOOL)renderToBuffer:(void *)baseAddress withBytesPerRow:(NSUInteger)rowBytes pixelFormat:(NSString *)format forBounds:(NSRect)bounds;
- (NSArray *)supportedRenderedTexturePixelFormats;
- (GLuint)copyRenderedTextureForCGLContext:(CGLContextObj)cgl_ctx pixelFormat:(NSString *)format bounds:(NSRect)bounds isFlipped:(BOOL *)flipped;
- (void)releaseRenderedTexture:(GLuint)name forCGLContext:(CGLContextObj)cgl_ctx;
@end

@interface QCPlugIn : NSObject
{
@private
	void *_QCPlugInPrivateData;
}
+ (NSDictionary *)attributes;
+ (NSDictionary *)attributesForPropertyPortWithKey:(NSString *)key;
+ (NSArray *)sortedPropertyPortKeys;
+ (QCPlugInExecutionMode)executionMode;
+ (QCPlugInTimeMode)timeMode;
+ (NSArray *)plugInKeys;
+ (BOOL)loadPlugInAtPath:(NSString *)path;
+ (void)registerPlugInClass:(Class)aClass;

/* Execution. */
- (BOOL)startExecution:(id <QCPlugInContext>)context;
- (void)enableExecution:(id <QCPlugInContext>)context;
- (NSTimeInterval)executionTimeForContext:(id <QCPlugInContext>)context atTime:(NSTimeInterval)time withArguments:(NSDictionary *)arguments;
- (BOOL)execute:(id <QCPlugInContext>)context atTime:(NSTimeInterval)time withArguments:(NSDictionary *)arguments;
- (void)disableExecution:(id <QCPlugInContext>)context;
- (void)stopExecution:(id <QCPlugInContext>)context;

/* Ports. */
- (BOOL)didValueForInputKeyChange:(NSString *)key;
- (id)valueForInputKey:(NSString *)key;
- (BOOL)setValue:(id)value forOutputKey:(NSString *)key;
- (void)addInputPortWithType:(NSString *)type forKey:(NSString *)key withAttributes:(NSDictionary *)attributes;
- (void)removeInputPortForKey:(NSString *)key;
- (void)addOutputPortWithType:(NSString *)type forKey:(NSString *)key withAttributes:(NSDictionary *)attributes;
- (void)removeOutputPortForKey:(NSString *)key;

/* Settings. */
- (id)serializedValueForKey:(NSString *)key;
- (void)setSerializedValue:(id)serializedValue forKey:(NSString *)key;
- (QCPlugInViewController *)createViewController;
@end

/* The controller of the settings view of a plug-in. */
@interface QCPlugInViewController : NSViewController
{
	void *_retro_QCPlugInViewController_reserved[1];
}
- (id)initWithPlugIn:(QCPlugIn *)plugIn viewNibName:(NSString *)name;
- (QCPlugIn *)plugIn;
@end
#endif
