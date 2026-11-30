/*
 * ScreenSaverDefaults.h: the preferences of a screen saver module.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Screen Saver documentation.
 */
#import <Foundation/Foundation.h>

@interface ScreenSaverDefaults : NSUserDefaults
{
@private
	NSMutableDictionary *_defaults;
	NSMutableDictionary *_registeredDefaults;
	NSString *_userName;
	BOOL _dirty;
}
/* Return the defaults of the module with the bundle identifier name. */
+ (id)defaultsForModuleWithName:(NSString *)inModuleName;
@end
