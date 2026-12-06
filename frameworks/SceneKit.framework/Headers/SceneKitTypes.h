/*
 * SceneKitTypes.h: the types of the SceneKit framework.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SceneKit documentation.
 */
#import <Foundation/Foundation.h>
#import <QuartzCore/QuartzCore.h>
#import <OpenGL/OpenGL.h>
#import <OpenGL/gl.h>

#ifdef __cplusplus
#define SCN_EXTERN extern "C" __attribute__((visibility("default")))
#else
#define SCN_EXTERN extern __attribute__((visibility("default")))
#endif

#define SCENEKIT_CLASS_AVAILABLE(mac, ios) __attribute__((visibility("default")))

/* A vector of three components. */
typedef struct SCNVector3 {
	CGFloat x, y, z;
} SCNVector3;

/* A vector of four components. */
typedef struct SCNVector4 {
	CGFloat x, y, z, w;
} SCNVector4;

/* A 4x4 matrix. */
typedef CATransform3D SCNMatrix4;

/* Return true when the vectors are equal. */
SCN_EXTERN BOOL SCNVector3EqualToVector3(SCNVector3 a, SCNVector3 b);
SCN_EXTERN BOOL SCNVector4EqualToVector4(SCNVector4 a, SCNVector4 b);

/* Return a vector with the components X, Y, Z (and W). */
static inline SCNVector3 SCNVector3Make(CGFloat x, CGFloat y, CGFloat z)
{
	SCNVector3 v = { x, y, z };
	return v;
}
static inline SCNVector4 SCNVector4Make(CGFloat x, CGFloat y, CGFloat z, CGFloat w)
{
	SCNVector4 v = { x, y, z, w };
	return v;
}

/* The keys of the user info of the errors. */
SCN_EXTERN NSString *const SCNDetailedErrorsKey;
SCN_EXTERN NSString *const SCNConsistencyElementIDErrorKey;
SCN_EXTERN NSString *const SCNConsistencyElementTypeErrorKey;
SCN_EXTERN NSString *const SCNConsistencyLineNumberErrorKey;

/* The error codes of a scene consistency check. */
enum {
	SCNConsistencyInvalidURIError = 1000,
	SCNConsistencyInvalidCountError,
	SCNConsistencyInvalidArgumentError,
	SCNConsistencyMissingElementError,
	SCNConsistencyMissingAttributeError,
	SCNConsistencyXMLSchemaValidationError
};
