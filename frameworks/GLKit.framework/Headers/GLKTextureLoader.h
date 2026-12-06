/*
 * GLKTextureLoader.h: the loader of OpenGL textures from image files.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GLKit documentation.
 */
#import <Foundation/Foundation.h>
#include <dispatch/dispatch.h>
#import <OpenGL/gl.h>
#import <ApplicationServices/ApplicationServices.h>
#import <GLKit/GLKitBase.h>

@class NSOpenGLContext;

/* The keys of the options of a load. */
GLK_EXTERN NSString *const GLKTextureLoaderApplyPremultiplication;
GLK_EXTERN NSString *const GLKTextureLoaderGenerateMipmaps;
GLK_EXTERN NSString *const GLKTextureLoaderOriginBottomLeft;
GLK_EXTERN NSString *const GLKTextureLoaderGrayscaleAsAlpha;
GLK_EXTERN NSString *const GLKTextureLoaderSRGB;

/* The domain and the user info keys of the errors. */
GLK_EXTERN NSString *const GLKTextureLoaderErrorDomain;
GLK_EXTERN NSString *const GLKTextureLoaderErrorKey;
GLK_EXTERN NSString *const GLKTextureLoaderGLErrorKey;

/* The error codes. */
enum {
	GLKTextureLoaderErrorFileOrURLNotFound = 0,
	GLKTextureLoaderErrorInvalidNSData = 1,
	GLKTextureLoaderErrorInvalidCGImage = 2,
	GLKTextureLoaderErrorUnknownPathType = 3,
	GLKTextureLoaderErrorUnknownFileType = 4,
	GLKTextureLoaderErrorPVRAtlasUnsupported = 5,
	GLKTextureLoaderErrorCubeMapInvalidNumFiles = 6,
	GLKTextureLoaderErrorCompressedTextureUpload = 7,
	GLKTextureLoaderErrorUncompressedTextureUpload = 8,
	GLKTextureLoaderErrorUnsupportedCubeMapDimensions = 9,
	GLKTextureLoaderErrorUnsupportedBitDepth = 10,
	GLKTextureLoaderErrorUnsupportedPVRFormat = 11,
	GLKTextureLoaderErrorDataPreprocessingFailure = 12,
	GLKTextureLoaderErrorMipmapUnsupported = 13,
	GLKTextureLoaderErrorUnsupportedOrientation = 14,
	GLKTextureLoaderErrorReorientationFailure = 15,
	GLKTextureLoaderErrorAlphaPremultiplicationFailure = 16,
	GLKTextureLoaderErrorInvalidEAGLContext = 17,
	GLKTextureLoaderErrorIncompatibleFormatSRGB = 18
};
typedef NSUInteger GLKTextureLoaderError;

/* The alpha state of the texture. */
enum {
	GLKTextureInfoAlphaStateNone = 0,
	GLKTextureInfoAlphaStateNonPremultiplied,
	GLKTextureInfoAlphaStatePremultiplied
};
typedef NSUInteger GLKTextureInfoAlphaState;

/* Where the first row of the image is. */
enum {
	GLKTextureInfoOriginUnknown = 0,
	GLKTextureInfoOriginTopLeft,
	GLKTextureInfoOriginBottomLeft
};
typedef NSUInteger GLKTextureInfoOrigin;

/* The properties of a texture that the loader made. */
@interface GLKTextureInfo : NSObject <NSCopying>

@property(readonly) GLuint name;
@property(readonly) GLenum target;
@property(readonly) GLuint width;
@property(readonly) GLuint height;
@property(readonly) GLKTextureInfoAlphaState alphaState;
@property(readonly) GLKTextureInfoOrigin textureOrigin;
@property(readonly) BOOL containsMipmaps;

@end

typedef void (^GLKTextureLoaderCallback)(GLKTextureInfo *textureInfo, NSError *outError);

/* Loads OpenGL textures from files, data and images. */
@interface GLKTextureLoader : NSObject

/* Load a texture into the current OpenGL context. */
+ (GLKTextureInfo *)textureWithContentsOfFile:(NSString *)path options:(NSDictionary *)options error:(NSError **)outError;
+ (GLKTextureInfo *)textureWithContentsOfURL:(NSURL *)url options:(NSDictionary *)options error:(NSError **)outError;
+ (GLKTextureInfo *)textureWithContentsOfData:(NSData *)data options:(NSDictionary *)options error:(NSError **)outError;
+ (GLKTextureInfo *)textureWithCGImage:(CGImageRef)cgImage options:(NSDictionary *)options error:(NSError **)outError;
+ (GLKTextureInfo *)cubeMapWithContentsOfFiles:(NSArray *)paths options:(NSDictionary *)options error:(NSError **)outError;
+ (GLKTextureInfo *)cubeMapWithContentsOfFile:(NSString *)path options:(NSDictionary *)options error:(NSError **)outError;
+ (GLKTextureInfo *)cubeMapWithContentsOfURL:(NSURL *)url options:(NSDictionary *)options error:(NSError **)outError;

/* Initialize a loader that loads textures in the background into the
   share group of CONTEXT. */
- (id)initWithShareContext:(NSOpenGLContext *)context;

- (void)textureWithContentsOfFile:(NSString *)path options:(NSDictionary *)options queue:(dispatch_queue_t)queue completionHandler:(GLKTextureLoaderCallback)block;
- (void)textureWithContentsOfURL:(NSURL *)url options:(NSDictionary *)options queue:(dispatch_queue_t)queue completionHandler:(GLKTextureLoaderCallback)block;
- (void)textureWithContentsOfData:(NSData *)data options:(NSDictionary *)options queue:(dispatch_queue_t)queue completionHandler:(GLKTextureLoaderCallback)block;
- (void)textureWithCGImage:(CGImageRef)cgImage options:(NSDictionary *)options queue:(dispatch_queue_t)queue completionHandler:(GLKTextureLoaderCallback)block;
- (void)cubeMapWithContentsOfFiles:(NSArray *)paths options:(NSDictionary *)options queue:(dispatch_queue_t)queue completionHandler:(GLKTextureLoaderCallback)block;
- (void)cubeMapWithContentsOfFile:(NSString *)path options:(NSDictionary *)options queue:(dispatch_queue_t)queue completionHandler:(GLKTextureLoaderCallback)block;
- (void)cubeMapWithContentsOfURL:(NSURL *)url options:(NSDictionary *)options queue:(dispatch_queue_t)queue completionHandler:(GLKTextureLoaderCallback)block;

@end
