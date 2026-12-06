/*
 * GLKVector4.h: the functions of a vector of 4 components.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GLKit documentation.
 */
#ifndef __GLK_VECTOR_4_H
#define __GLK_VECTOR_4_H

#include <math.h>
#include <stdbool.h>
#import <GLKit/GLKitBase.h>
#import <GLKit/GLKMathTypes.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Return a vector with the components X, Y, Z, W. */
GLK_INLINE GLKVector4 GLKVector4Make(float x, float y, float z, float w)
{
	GLKVector4 v = { x, y, z, w };
	return v;
}

/* Return a vector with the components of VALUES. */
GLK_INLINE GLKVector4 GLKVector4MakeWithArray(float values[4])
{
	GLKVector4 v = { values[0], values[1], values[2], values[3] };
	return v;
}

/* Return the vector with the sign of each component changed. */
GLK_INLINE GLKVector4 GLKVector4Negate(GLKVector4 vector)
{
	GLKVector4 v = { -vector.x, -vector.y, -vector.z, -vector.w };
	return v;
}

/* Return the sum of the vectors. */
GLK_INLINE GLKVector4 GLKVector4Add(GLKVector4 vectorLeft, GLKVector4 vectorRight)
{
	GLKVector4 v = { vectorLeft.x + vectorRight.x, vectorLeft.y + vectorRight.y, vectorLeft.z + vectorRight.z, vectorLeft.w + vectorRight.w };
	return v;
}

/* Return the difference of the vectors. */
GLK_INLINE GLKVector4 GLKVector4Subtract(GLKVector4 vectorLeft, GLKVector4 vectorRight)
{
	GLKVector4 v = { vectorLeft.x - vectorRight.x, vectorLeft.y - vectorRight.y, vectorLeft.z - vectorRight.z, vectorLeft.w - vectorRight.w };
	return v;
}

/* Multiply the vectors component by component. */
GLK_INLINE GLKVector4 GLKVector4Multiply(GLKVector4 vectorLeft, GLKVector4 vectorRight)
{
	GLKVector4 v = { vectorLeft.x * vectorRight.x, vectorLeft.y * vectorRight.y, vectorLeft.z * vectorRight.z, vectorLeft.w * vectorRight.w };
	return v;
}

/* Divide the vectors component by component. */
GLK_INLINE GLKVector4 GLKVector4Divide(GLKVector4 vectorLeft, GLKVector4 vectorRight)
{
	GLKVector4 v = { vectorLeft.x / vectorRight.x, vectorLeft.y / vectorRight.y, vectorLeft.z / vectorRight.z, vectorLeft.w / vectorRight.w };
	return v;
}

/* Add VALUE to each component. */
GLK_INLINE GLKVector4 GLKVector4AddScalar(GLKVector4 vector, float value)
{
	GLKVector4 v = { vector.x + value, vector.y + value, vector.z + value, vector.w + value };
	return v;
}

/* Subtract VALUE from each component. */
GLK_INLINE GLKVector4 GLKVector4SubtractScalar(GLKVector4 vector, float value)
{
	GLKVector4 v = { vector.x - value, vector.y - value, vector.z - value, vector.w - value };
	return v;
}

/* Multiply each component by VALUE. */
GLK_INLINE GLKVector4 GLKVector4MultiplyScalar(GLKVector4 vector, float value)
{
	GLKVector4 v = { vector.x * value, vector.y * value, vector.z * value, vector.w * value };
	return v;
}

/* Divide each component by VALUE. */
GLK_INLINE GLKVector4 GLKVector4DivideScalar(GLKVector4 vector, float value)
{
	GLKVector4 v = { vector.x / value, vector.y / value, vector.z / value, vector.w / value };
	return v;
}

/* Return the larger component of each pair. */
GLK_INLINE GLKVector4 GLKVector4Maximum(GLKVector4 vectorLeft, GLKVector4 vectorRight)
{
	GLKVector4 v = { (vectorLeft.x > vectorRight.x ? vectorLeft.x : vectorRight.x), (vectorLeft.y > vectorRight.y ? vectorLeft.y : vectorRight.y), (vectorLeft.z > vectorRight.z ? vectorLeft.z : vectorRight.z), (vectorLeft.w > vectorRight.w ? vectorLeft.w : vectorRight.w) };
	return v;
}

/* Return the smaller component of each pair. */
GLK_INLINE GLKVector4 GLKVector4Minimum(GLKVector4 vectorLeft, GLKVector4 vectorRight)
{
	GLKVector4 v = { (vectorLeft.x < vectorRight.x ? vectorLeft.x : vectorRight.x), (vectorLeft.y < vectorRight.y ? vectorLeft.y : vectorRight.y), (vectorLeft.z < vectorRight.z ? vectorLeft.z : vectorRight.z), (vectorLeft.w < vectorRight.w ? vectorLeft.w : vectorRight.w) };
	return v;
}

/* Return true when all the components are equal. */
GLK_INLINE bool GLKVector4AllEqualToVector4(GLKVector4 vectorLeft, GLKVector4 vectorRight)
{
	return vectorLeft.x == vectorRight.x && vectorLeft.y == vectorRight.y && vectorLeft.z == vectorRight.z && vectorLeft.w == vectorRight.w;
}

/* Return the dot product of the vectors. */
GLK_INLINE float GLKVector4DotProduct(GLKVector4 vectorLeft, GLKVector4 vectorRight)
{
	return vectorLeft.x * vectorRight.x + vectorLeft.y * vectorRight.y + vectorLeft.z * vectorRight.z + vectorLeft.w * vectorRight.w;
}

/* Return the length of the vector. */
GLK_INLINE float GLKVector4Length(GLKVector4 vector)
{
	return sqrtf(vector.x * vector.x + vector.y * vector.y + vector.z * vector.z + vector.w * vector.w);
}

/* Return the distance between the end points of the vectors. */
GLK_INLINE float GLKVector4Distance(GLKVector4 vectorStart, GLKVector4 vectorEnd)
{
	return GLKVector4Length(GLKVector4Subtract(vectorEnd, vectorStart));
}

/* Return the vector with a length of 1. */
GLK_INLINE GLKVector4 GLKVector4Normalize(GLKVector4 vector)
{
	float scale = 1.0f / GLKVector4Length(vector);
	return GLKVector4MultiplyScalar(vector, scale);
}

/* Interpolate linearly between the vectors. */
GLK_INLINE GLKVector4 GLKVector4Lerp(GLKVector4 vectorStart, GLKVector4 vectorEnd, float t)
{
	GLKVector4 v = { vectorStart.x + ((vectorEnd.x - vectorStart.x) * t), vectorStart.y + ((vectorEnd.y - vectorStart.y) * t), vectorStart.z + ((vectorEnd.z - vectorStart.z) * t), vectorStart.w + ((vectorEnd.w - vectorStart.w) * t) };
	return v;
}

/* Return the projection of VECTORTOPROJECT on PROJECTIONVECTOR. */
GLK_INLINE GLKVector4 GLKVector4Project(GLKVector4 vectorToProject, GLKVector4 projectionVector)
{
	float scale = GLKVector4DotProduct(projectionVector, vectorToProject) / GLKVector4DotProduct(projectionVector, projectionVector);
	return GLKVector4MultiplyScalar(projectionVector, scale);
}

/* Return a vector from VECTOR and W. */
GLK_INLINE GLKVector4 GLKVector4MakeWithVector3(GLKVector3 vector, float w)
{
	GLKVector4 v = { vector.x, vector.y, vector.z, w };
	return v;
}

/* Return the cross product of the x, y and z components; w is 0. */
GLK_INLINE GLKVector4 GLKVector4CrossProduct(GLKVector4 vectorLeft, GLKVector4 vectorRight)
{
	GLKVector4 v = { vectorLeft.y * vectorRight.z - vectorLeft.z * vectorRight.y,
	                 vectorLeft.z * vectorRight.x - vectorLeft.x * vectorRight.z,
	                 vectorLeft.x * vectorRight.y - vectorLeft.y * vectorRight.x, 0.0f };
	return v;
}

#ifdef __cplusplus
}
#endif

#endif
