/*
 * GLKVector2.h: the functions of a vector of 2 components.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GLKit documentation.
 */
#ifndef __GLK_VECTOR_2_H
#define __GLK_VECTOR_2_H

#include <math.h>
#include <stdbool.h>
#import <GLKit/GLKitBase.h>
#import <GLKit/GLKMathTypes.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Return a vector with the components X, Y. */
GLK_INLINE GLKVector2 GLKVector2Make(float x, float y)
{
	GLKVector2 v = { x, y };
	return v;
}

/* Return a vector with the components of VALUES. */
GLK_INLINE GLKVector2 GLKVector2MakeWithArray(float values[2])
{
	GLKVector2 v = { values[0], values[1] };
	return v;
}

/* Return the vector with the sign of each component changed. */
GLK_INLINE GLKVector2 GLKVector2Negate(GLKVector2 vector)
{
	GLKVector2 v = { -vector.x, -vector.y };
	return v;
}

/* Return the sum of the vectors. */
GLK_INLINE GLKVector2 GLKVector2Add(GLKVector2 vectorLeft, GLKVector2 vectorRight)
{
	GLKVector2 v = { vectorLeft.x + vectorRight.x, vectorLeft.y + vectorRight.y };
	return v;
}

/* Return the difference of the vectors. */
GLK_INLINE GLKVector2 GLKVector2Subtract(GLKVector2 vectorLeft, GLKVector2 vectorRight)
{
	GLKVector2 v = { vectorLeft.x - vectorRight.x, vectorLeft.y - vectorRight.y };
	return v;
}

/* Multiply the vectors component by component. */
GLK_INLINE GLKVector2 GLKVector2Multiply(GLKVector2 vectorLeft, GLKVector2 vectorRight)
{
	GLKVector2 v = { vectorLeft.x * vectorRight.x, vectorLeft.y * vectorRight.y };
	return v;
}

/* Divide the vectors component by component. */
GLK_INLINE GLKVector2 GLKVector2Divide(GLKVector2 vectorLeft, GLKVector2 vectorRight)
{
	GLKVector2 v = { vectorLeft.x / vectorRight.x, vectorLeft.y / vectorRight.y };
	return v;
}

/* Add VALUE to each component. */
GLK_INLINE GLKVector2 GLKVector2AddScalar(GLKVector2 vector, float value)
{
	GLKVector2 v = { vector.x + value, vector.y + value };
	return v;
}

/* Subtract VALUE from each component. */
GLK_INLINE GLKVector2 GLKVector2SubtractScalar(GLKVector2 vector, float value)
{
	GLKVector2 v = { vector.x - value, vector.y - value };
	return v;
}

/* Multiply each component by VALUE. */
GLK_INLINE GLKVector2 GLKVector2MultiplyScalar(GLKVector2 vector, float value)
{
	GLKVector2 v = { vector.x * value, vector.y * value };
	return v;
}

/* Divide each component by VALUE. */
GLK_INLINE GLKVector2 GLKVector2DivideScalar(GLKVector2 vector, float value)
{
	GLKVector2 v = { vector.x / value, vector.y / value };
	return v;
}

/* Return the larger component of each pair. */
GLK_INLINE GLKVector2 GLKVector2Maximum(GLKVector2 vectorLeft, GLKVector2 vectorRight)
{
	GLKVector2 v = { (vectorLeft.x > vectorRight.x ? vectorLeft.x : vectorRight.x), (vectorLeft.y > vectorRight.y ? vectorLeft.y : vectorRight.y) };
	return v;
}

/* Return the smaller component of each pair. */
GLK_INLINE GLKVector2 GLKVector2Minimum(GLKVector2 vectorLeft, GLKVector2 vectorRight)
{
	GLKVector2 v = { (vectorLeft.x < vectorRight.x ? vectorLeft.x : vectorRight.x), (vectorLeft.y < vectorRight.y ? vectorLeft.y : vectorRight.y) };
	return v;
}

/* Return true when all the components are equal. */
GLK_INLINE bool GLKVector2AllEqualToVector2(GLKVector2 vectorLeft, GLKVector2 vectorRight)
{
	return vectorLeft.x == vectorRight.x && vectorLeft.y == vectorRight.y;
}

/* Return the dot product of the vectors. */
GLK_INLINE float GLKVector2DotProduct(GLKVector2 vectorLeft, GLKVector2 vectorRight)
{
	return vectorLeft.x * vectorRight.x + vectorLeft.y * vectorRight.y;
}

/* Return the length of the vector. */
GLK_INLINE float GLKVector2Length(GLKVector2 vector)
{
	return sqrtf(vector.x * vector.x + vector.y * vector.y);
}

/* Return the distance between the end points of the vectors. */
GLK_INLINE float GLKVector2Distance(GLKVector2 vectorStart, GLKVector2 vectorEnd)
{
	return GLKVector2Length(GLKVector2Subtract(vectorEnd, vectorStart));
}

/* Return the vector with a length of 1. */
GLK_INLINE GLKVector2 GLKVector2Normalize(GLKVector2 vector)
{
	float scale = 1.0f / GLKVector2Length(vector);
	return GLKVector2MultiplyScalar(vector, scale);
}

/* Interpolate linearly between the vectors. */
GLK_INLINE GLKVector2 GLKVector2Lerp(GLKVector2 vectorStart, GLKVector2 vectorEnd, float t)
{
	GLKVector2 v = { vectorStart.x + ((vectorEnd.x - vectorStart.x) * t), vectorStart.y + ((vectorEnd.y - vectorStart.y) * t) };
	return v;
}

/* Return the projection of VECTORTOPROJECT on PROJECTIONVECTOR. */
GLK_INLINE GLKVector2 GLKVector2Project(GLKVector2 vectorToProject, GLKVector2 projectionVector)
{
	float scale = GLKVector2DotProduct(projectionVector, vectorToProject) / GLKVector2DotProduct(projectionVector, projectionVector);
	return GLKVector2MultiplyScalar(projectionVector, scale);
}

#ifdef __cplusplus
}
#endif

#endif
