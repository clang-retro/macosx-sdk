/*
 * NSMenuItem.h: the items of menus.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/AppKitDefines.h>

@class NSImage, NSMenu, NSString;

/* An item of a menu. */
@interface NSMenuItem : NSObject <NSCopying, NSCoding> {
@private
	void *_retro_NSMenuItem_reserved[15];
}
+ (id)separatorItem;
- (id)initWithTitle:(NSString *)aString action:(SEL)aSelector keyEquivalent:(NSString *)charCode;
- (void)setMenu:(NSMenu *)menu;
- (NSMenu *)menu;
- (BOOL)hasSubmenu;
- (void)setSubmenu:(NSMenu *)submenu;
- (NSMenu *)submenu;
- (void)setTitle:(NSString *)aString;
- (NSString *)title;
- (BOOL)isSeparatorItem;
- (void)setKeyEquivalent:(NSString *)aKeyEquivalent;
- (NSString *)keyEquivalent;
- (void)setKeyEquivalentModifierMask:(unsigned int)mask;
- (unsigned int)keyEquivalentModifierMask;
- (void)setImage:(NSImage *)menuImage;
- (NSImage *)image;
- (void)setState:(int)state;
- (int)state;
- (void)setEnabled:(BOOL)flag;
- (BOOL)isEnabled;
- (void)setTarget:(id)anObject;
- (id)target;
- (void)setAction:(SEL)aSelector;
- (SEL)action;
- (void)setTag:(int)anInt;
- (int)tag;
- (void)setRepresentedObject:(id)anObject;
- (id)representedObject;
@end
