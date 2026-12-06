/*
 * GLKMatrixStack.h: a stack of 4x4 matrices.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GLKit documentation.
 */
#ifndef __GLK_MATRIX_STACK_H
#define __GLK_MATRIX_STACK_H

#include <CoreFoundation/CoreFoundation.h>
#import <GLKit/GLKitBase.h>
#import <GLKit/GLKMathTypes.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A reference to a matrix stack. */
typedef struct _GLKMatrixStack *GLKMatrixStackRef;

/* Return a new stack with the identity matrix. */
GLKMatrixStackRef GLKMatrixStackCreate(CFAllocatorRef alloc);
/* Return the type identifier of a matrix stack. */
CFTypeID GLKMatrixStackGetTypeID(void);

/* Push a copy of the top matrix, or remove the top matrix. */
void GLKMatrixStackPush(GLKMatrixStackRef stack);
void GLKMatrixStackPop(GLKMatrixStackRef stack);
/* Return the number of matrices on the stack. */
int GLKMatrixStackSize(GLKMatrixStackRef stack);

/* Replace or multiply the top matrix. */
void GLKMatrixStackLoadMatrix4(GLKMatrixStackRef stack, GLKMatrix4 matrix);
void GLKMatrixStackMultiplyMatrix4(GLKMatrixStackRef stack, GLKMatrix4 matrix);
void GLKMatrixStackMultiplyMatrixStack(GLKMatrixStackRef stackLeft, GLKMatrixStackRef stackRight);

/* Return the top matrix, or a part, the inverse or the inverse transpose of it. */
GLKMatrix4 GLKMatrixStackGetMatrix4(GLKMatrixStackRef stack);
GLKMatrix3 GLKMatrixStackGetMatrix3(GLKMatrixStackRef stack);
GLKMatrix2 GLKMatrixStackGetMatrix2(GLKMatrixStackRef stack);
GLKMatrix4 GLKMatrixStackGetMatrix4Inverse(GLKMatrixStackRef stack);
GLKMatrix4 GLKMatrixStackGetMatrix4InverseTranspose(GLKMatrixStackRef stack);
GLKMatrix3 GLKMatrixStackGetMatrix3Inverse(GLKMatrixStackRef stack);
GLKMatrix3 GLKMatrixStackGetMatrix3InverseTranspose(GLKMatrixStackRef stack);

/* Apply a translation, a scale or a rotation to the top matrix. */
void GLKMatrixStackTranslate(GLKMatrixStackRef stack, float tx, float ty, float tz);
void GLKMatrixStackTranslateWithVector3(GLKMatrixStackRef stack, GLKVector3 translationVector);
void GLKMatrixStackTranslateWithVector4(GLKMatrixStackRef stack, GLKVector4 translationVector);
void GLKMatrixStackScale(GLKMatrixStackRef stack, float sx, float sy, float sz);
void GLKMatrixStackScaleWithVector3(GLKMatrixStackRef stack, GLKVector3 scaleVector);
void GLKMatrixStackScaleWithVector4(GLKMatrixStackRef stack, GLKVector4 scaleVector);
void GLKMatrixStackRotate(GLKMatrixStackRef stack, float radians, float x, float y, float z);
void GLKMatrixStackRotateWithVector3(GLKMatrixStackRef stack, float radians, GLKVector3 axisVector);
void GLKMatrixStackRotateWithVector4(GLKMatrixStackRef stack, float radians, GLKVector4 axisVector);
void GLKMatrixStackRotateX(GLKMatrixStackRef stack, float radians);
void GLKMatrixStackRotateY(GLKMatrixStackRef stack, float radians);
void GLKMatrixStackRotateZ(GLKMatrixStackRef stack, float radians);

#ifdef __cplusplus
}
#endif

#endif
