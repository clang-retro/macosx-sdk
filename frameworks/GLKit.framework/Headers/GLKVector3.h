/*
 * GLKVector3.h: the functions of a vector of 3 components.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GLKit documentation.
 */
#ifndef __GLK_VECTOR_3_H
#define __GLK_VECTOR_3_H

#include <math.h>
#include <stdbool.h>
#import <GLKit/GLKitBase.h>
#import <GLKit/GLKMathTypes.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Return a vector with the components X, Y, Z. */
GLK_INLINE GLKVector3 GLKVector3Make(float x, float y, float z)
{
	GLKVector3 v = { x, y, z };
	return v;
}

/* Return a vector with the components of VALUES. */
GLK_INLINE GLKVector3 GLKVector3MakeWithArray(float values[3])
{
	GLKVector3 v = { values[0], values[1], values[2] };
	return v;
}

/* Return the vector with the sign of each component changed. */
GLK_INLINE GLKVector3 GLKVector3Negate(GLKVector3 vector)
{
	GLKVector3 v = { -vector.x, -vector.y, -vector.z };
	return v;
}

/* Return the sum of the vectors. */
GLK_INLINE GLKVector3 GLKVector3Add(GLKVector3 vectorLeft, GLKVector3 vectorRight)
{
	GLKVector3 v = { vectorLeft.x + vectorRight.x, vectorLeft.y + vectorRight.y, vectorLeft.z + vectorRight.z };
	return v;
}

/* Return the difference of the vectors. */
GLK_INLINE GLKVector3 GLKVector3Subtract(GLKVector3 vectorLeft, GLKVector3 vectorRight)
{
	GLKVector3 v = { vectorLeft.x - vectorRight.x, vectorLeft.y - vectorRight.y, vectorLeft.z - vectorRight.z };
	return v;
}

/* Multiply the vectors component by component. */
GLK_INLINE GLKVector3 GLKVector3Multiply(GLKVector3 vectorLeft, GLKVector3 vectorRight)
{
	GLKVector3 v = { vectorLeft.x * vectorRight.x, vectorLeft.y * vectorRight.y, vectorLeft.z * vectorRight.z };
	return v;
}

/* Divide the vectors component by component. */
GLK_INLINE GLKVector3 GLKVector3Divide(GLKVector3 vectorLeft, GLKVector3 vectorRight)
{
	GLKVector3 v = { vectorLeft.x / vectorRight.x, vectorLeft.y / vectorRight.y, vectorLeft.z / vectorRight.z };
	return v;
}

/* Add VALUE to each component. */
GLK_INLINE GLKVector3 GLKVector3AddScalar(GLKVector3 vector, float value)
{
	GLKVector3 v = { vector.x + value, vector.y + value, vector.z + value };
	return v;
}

/* Subtract VALUE from each component. */
GLK_INLINE GLKVector3 GLKVector3SubtractScalar(GLKVector3 vector, float value)
{
	GLKVector3 v = { vector.x - value, vector.y - value, vector.z - value };
	return v;
}

/* Multiply each component by VALUE. */
GLK_INLINE GLKVector3 GLKVector3MultiplyScalar(GLKVector3 vector, float value)
{
	GLKVector3 v = { vector.x * value, vector.y * value, vector.z * value };
	return v;
}

/* Divide each component by VALUE. */
GLK_INLINE GLKVector3 GLKVector3DivideScalar(GLKVector3 vector, float value)
{
	GLKVector3 v = { vector.x / value, vector.y / value, vector.z / value };
	return v;
}

/* Return the larger component of each pair. */
GLK_INLINE GLKVector3 GLKVector3Maximum(GLKVector3 vectorLeft, GLKVector3 vectorRight)
{
	GLKVector3 v = { (vectorLeft.x > vectorRight.x ? vectorLeft.x : vectorRight.x), (vectorLeft.y > vectorRight.y ? vectorLeft.y : vectorRight.y), (vectorLeft.z > vectorRight.z ? vectorLeft.z : vectorRight.z) };
	return v;
}

/* Return the smaller component of each pair. */
GLK_INLINE GLKVector3 GLKVector3Minimum(GLKVector3 vectorLeft, GLKVector3 vectorRight)
{
	GLKVector3 v = { (vectorLeft.x < vectorRight.x ? vectorLeft.x : vectorRight.x), (vectorLeft.y < vectorRight.y ? vectorLeft.y : vectorRight.y), (vectorLeft.z < vectorRight.z ? vectorLeft.z : vectorRight.z) };
	return v;
}

/* Return true when all the components are equal. */
GLK_INLINE bool GLKVector3AllEqualToVector3(GLKVector3 vectorLeft, GLKVector3 vectorRight)
{
	return vectorLeft.x == vectorRight.x && vectorLeft.y == vectorRight.y && vectorLeft.z == vectorRight.z;
}

/* Return the dot product of the vectors. */
GLK_INLINE float GLKVector3DotProduct(GLKVector3 vectorLeft, GLKVector3 vectorRight)
{
	return vectorLeft.x * vectorRight.x + vectorLeft.y * vectorRight.y + vectorLeft.z * vectorRight.z;
}

/* Return the length of the vector. */
GLK_INLINE float GLKVector3Length(GLKVector3 vector)
{
	return sqrtf(vector.x * vector.x + vector.y * vector.y + vector.z * vector.z);
}

/* Return the distance between the end points of the vectors. */
GLK_INLINE float GLKVector3Distance(GLKVector3 vectorStart, GLKVector3 vectorEnd)
{
	return GLKVector3Length(GLKVector3Subtract(vectorEnd, vectorStart));
}

/* Return the vector with a length of 1. */
GLK_INLINE GLKVector3 GLKVector3Normalize(GLKVector3 vector)
{
	float scale = 1.0f / GLKVector3Length(vector);
	return GLKVector3MultiplyScalar(vector, scale);
}

/* Interpolate linearly between the vectors. */
GLK_INLINE GLKVector3 GLKVector3Lerp(GLKVector3 vectorStart, GLKVector3 vectorEnd, float t)
{
	GLKVector3 v = { vectorStart.x + ((vectorEnd.x - vectorStart.x) * t), vectorStart.y + ((vectorEnd.y - vectorStart.y) * t), vectorStart.z + ((vectorEnd.z - vectorStart.z) * t) };
	return v;
}

/* Return the projection of VECTORTOPROJECT on PROJECTIONVECTOR. */
GLK_INLINE GLKVector3 GLKVector3Project(GLKVector3 vectorToProject, GLKVector3 projectionVector)
{
	float scale = GLKVector3DotProduct(projectionVector, vectorToProject) / GLKVector3DotProduct(projectionVector, projectionVector);
	return GLKVector3MultiplyScalar(projectionVector, scale);
}

/* Return the cross product of the vectors. */
GLK_INLINE GLKVector3 GLKVector3CrossProduct(GLKVector3 vectorLeft, GLKVector3 vectorRight)
{
	GLKVector3 v = { vectorLeft.y * vectorRight.z - vectorLeft.z * vectorRight.y,
	                 vectorLeft.z * vectorRight.x - vectorLeft.x * vectorRight.z,
	                 vectorLeft.x * vectorRight.y - vectorLeft.y * vectorRight.x };
	return v;
}

#ifdef __cplusplus
}
#endif

#endif
