/*
 * RBRuntime.h: start the Ruby interpreter of RubyCocoa in a Cocoa
 * application or a bundle (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published RubyCocoa documentation.
 */
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
#ifdef __cplusplus
extern "C" {
#endif

/* Load the Ruby program PATH_TO_RUBY_PROGRAM of a bundle, for the class OBJC_CLASS. Return 0 on success. */
int RBBundleInit(const char *path_to_ruby_program, Class objc_class, id additional_param);

/* Start Ruby and load the Ruby program PATH_TO_RUBY_PROGRAM of an application. Return 0 on success. */
int RBApplicationInit(const char *path_to_ruby_program, int argc, const char *argv[], id additional_param);

/* Run the Ruby program PATH_TO_RUBY_PROGRAM as the main program of an application. */
int RBApplicationMain(const char *path_to_ruby_program, int argc, const char *argv[]);

/* Initialize the RubyCocoa bridge in a Ruby interpreter that runs already. */
void RBRubyCocoaInit(void);

/* Return YES when the Ruby interpreter can run Ruby threads with Cocoa. */
BOOL RBIsRubyThreadingSupported(void);

#ifdef __cplusplus
}
#endif
#endif
