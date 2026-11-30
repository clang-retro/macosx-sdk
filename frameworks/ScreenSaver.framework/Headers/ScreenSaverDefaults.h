/*
 * ScreenSaverDefaults.h: the preferences of a screen saver module.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Screen Saver documentation.
 */
#import <Foundation/Foundation.h>

@interface ScreenSaverDefaults : NSUserDefaults
{
@private
	/* The class has 8 bytes of instance variables on 10.4 and 20 bytes
	   on 10.5 (measured). */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
	void *_retro_ScreenSaverDefaults_reserved[5];
#else
	void *_retro_ScreenSaverDefaults_reserved[2];
#endif
}
/* Return the defaults of the module with the bundle identifier name. */
+ (id)defaultsForModuleWithName:(NSString *)inModuleName;
@end
