/*
 * NSHelpManager.h: the context help and the help books of the
 * application.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSBundle.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/NSApplication.h>

@class NSAttributedString, NSString;

/* The help manager of the application. */
@interface NSHelpManager : NSObject {
@private
	void *_retro_NSHelpManager_reserved[3];
}
+ (NSHelpManager *)sharedHelpManager;
+ (void)setContextHelpModeActive:(BOOL)active;
+ (BOOL)isContextHelpModeActive;
- (void)setContextHelp:(NSAttributedString *)attrString forObject:(id)object;
- (void)removeContextHelpForObject:(id)object;
- (NSAttributedString *)contextHelpForObject:(id)object;
- (BOOL)showContextHelpForObject:(id)object locationHint:(NSPoint)pt;
- (void)openHelpAnchor:(NSString *)anchor inBook:(NSString *)book;
- (void)findString:(NSString *)query inBook:(NSString *)book;
@end

APPKIT_EXTERN NSString *NSContextHelpModeDidActivateNotification;
APPKIT_EXTERN NSString *NSContextHelpModeDidDeactivateNotification;

/* The method that NSBundle adds to find the context help. */
@interface NSBundle (NSBundleHelpExtension)
- (NSAttributedString *)contextHelpForKey:(NSString *)key;
@end
