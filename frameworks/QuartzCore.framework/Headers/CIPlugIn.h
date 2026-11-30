/*
 * CIPlugIn.h: the loading of image units, the plug-ins that add filters
 * to Core Image (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Image documentation.
 */
#import <Foundation/Foundation.h>
#import <QuartzCore/CIPlugInInterface.h>

/* The image units of the system and of a program. */
@interface CIPlugIn : NSObject {
	void *_retro_CIPlugIn_reserved[8];
}
/* Load the image units of the usual folders. */
+ (void)loadAllPlugIns;
/* Load only the image units that have no user interface. */
+ (void)loadNonExecutablePlugIns;
/* Load the image unit at URL. */
+ (void)loadPlugIn:(NSURL *)url allowNonExecutable:(BOOL)allowNonExecutable;
@end
