/*
 * CAValueFunction.h: the functions that change the value of a property
 * animation into a transform (10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Animation documentation.
 */
#import <QuartzCore/CAAnimation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060

/* A function of a property animation. */
@interface CAValueFunction : NSObject <NSCoding> {
@private
	void *_retro_CAValueFunction_reserved[2];
}
/* Return the function with the name NAME. */
+ (id)functionWithName:(NSString *)name;
/* Return the name of the function. */
- (NSString *)name;
@end

/* The names of the functions. */
CA_EXTERN NSString *const kCAValueFunctionRotateX AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CA_EXTERN NSString *const kCAValueFunctionRotateY AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CA_EXTERN NSString *const kCAValueFunctionRotateZ AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CA_EXTERN NSString *const kCAValueFunctionScale AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CA_EXTERN NSString *const kCAValueFunctionScaleX AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CA_EXTERN NSString *const kCAValueFunctionScaleY AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CA_EXTERN NSString *const kCAValueFunctionScaleZ AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CA_EXTERN NSString *const kCAValueFunctionTranslate AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CA_EXTERN NSString *const kCAValueFunctionTranslateX AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CA_EXTERN NSString *const kCAValueFunctionTranslateY AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CA_EXTERN NSString *const kCAValueFunctionTranslateZ AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The value function of a property animation. */
@interface CAPropertyAnimation (CAValueFunction)
/* Get and set the function that changes the value into a transform. */
- (CAValueFunction *)valueFunction;
- (void)setValueFunction:(CAValueFunction *)function;
@end

#endif
