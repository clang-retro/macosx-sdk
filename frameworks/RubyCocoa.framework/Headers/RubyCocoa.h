/*
 * RubyCocoa.h: the umbrella header of RubyCocoa, the bridge between Ruby
 * and Objective-C (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published RubyCocoa documentation.
 */
#import <Foundation/Foundation.h>
#import <RubyCocoa/RBRuntime.h>
#import <RubyCocoa/RBObject.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The Objective-C interface of the functions of RBRuntime.h. */
@interface RubyCocoa : NSObject
+ (int)bundleInitWithProgram:(const char *)path_to_ruby_program class:(Class)objc_class param:(id)additional_param;
+ (int)applicationInitWithProgram:(const char *)path_to_ruby_program argc:(int)argc argv:(const char **)argv param:(id)additional_param;
+ (int)applicationMainWithProgram:(const char *)path_to_ruby_program argc:(int)argc argv:(const char **)argv;
@end
#endif
