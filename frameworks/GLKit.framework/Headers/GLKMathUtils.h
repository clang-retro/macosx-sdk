/*
 * GLKMathUtils.h: the math functions of GLKit.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GLKit documentation.
 */
#ifndef __GLK_MATH_UTILS_H
#define __GLK_MATH_UTILS_H

#include <math.h>
#include <stdbool.h>
#import <GLKit/GLKitBase.h>
#import <GLKit/GLKMathTypes.h>
#ifdef __OBJC__
#import <Foundation/Foundation.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* Convert DEGREES to radians. */
GLK_INLINE float GLKMathDegreesToRadians(float degrees) { return degrees * (float)(M_PI / 180); }
/* Convert RADIANS to degrees. */
GLK_INLINE float GLKMathRadiansToDegrees(float radians) { return radians * (float)(180 / M_PI); }

/* Project OBJECT from object coordinates to window coordinates. */
GLKVector3 GLKMathProject(GLKVector3 object, GLKMatrix4 model, GLKMatrix4 projection, int *viewport);
/* Project WINDOW from window coordinates to object coordinates. */
GLKVector3 GLKMathUnproject(GLKVector3 window, GLKMatrix4 model, GLKMatrix4 projection, int *viewport, bool *success);

#ifdef __OBJC__
/* Return a string that shows the components. */
NSString *NSStringFromGLKMatrix2(GLKMatrix2 matrix);
NSString *NSStringFromGLKMatrix3(GLKMatrix3 matrix);
NSString *NSStringFromGLKMatrix4(GLKMatrix4 matrix);
NSString *NSStringFromGLKVector2(GLKVector2 vector);
NSString *NSStringFromGLKVector3(GLKVector3 vector);
NSString *NSStringFromGLKVector4(GLKVector4 vector);
NSString *NSStringFromGLKQuaternion(GLKQuaternion quaternion);
#endif

#ifdef __cplusplus
}
#endif

#endif
