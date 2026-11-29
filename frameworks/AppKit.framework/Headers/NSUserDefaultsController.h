/*
 * NSUserDefaultsController.h: a bindings controller of the user
 * defaults (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSController.h>

@class NSDictionary, NSUserDefaults;

/* A controller whose values are the user defaults. */
@interface NSUserDefaultsController : NSController {
@private
	void *_retro_NSUserDefaultsController_reserved[6];
}
+ (id)sharedUserDefaultsController;
- (id)initWithDefaults:(NSUserDefaults *)defaults initialValues:(NSDictionary *)initialValues;
- (NSUserDefaults *)defaults;
- (void)setInitialValues:(NSDictionary *)initialValues;
- (NSDictionary *)initialValues;
- (void)setAppliesImmediately:(BOOL)flag;
- (BOOL)appliesImmediately;
- (BOOL)hasUnappliedChanges AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (id)values;
- (void)revert:(id)sender;
- (void)save:(id)sender;
- (void)revertToInitialValues:(id)sender;
@end
