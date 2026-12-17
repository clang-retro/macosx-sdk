/*
 * NSAppearance.h: the look of the controls of a window or a view
 * (10.9 and later), with the dark look of 10.14.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/AppKitDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1090

@class NSArray, NSBundle, NSString;

/* The name of an appearance. */
typedef NSString *NSAppearanceName;

/* A set of drawing rules for the standard controls. */
@interface NSAppearance : NSObject <NSCoding>
/* The appearance that the current thread uses to draw. */
+ (NSAppearance *)currentAppearance;
+ (void)setCurrentAppearance:(NSAppearance *)appearance;
/* Returns the appearance with NAME, or nil. */
+ (NSAppearance *)appearanceNamed:(NSAppearanceName)name;
- (id)initWithAppearanceNamed:(NSAppearanceName)name bundle:(NSBundle *)bundle;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101000
@property (readonly, copy) NSAppearanceName name;
@property (readonly) BOOL allowsVibrancy;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101400
/* Returns the name in NAMES that matches the receiver best, or nil. */
- (NSAppearanceName)bestMatchFromAppearancesWithNames:(NSArray *)appearances;
#endif
@end

APPKIT_EXTERN NSAppearanceName const NSAppearanceNameAqua;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101000
APPKIT_EXTERN NSAppearanceName const NSAppearanceNameVibrantDark;
APPKIT_EXTERN NSAppearanceName const NSAppearanceNameVibrantLight;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101400
APPKIT_EXTERN NSAppearanceName const NSAppearanceNameDarkAqua;
APPKIT_EXTERN NSAppearanceName const NSAppearanceNameAccessibilityHighContrastAqua;
APPKIT_EXTERN NSAppearanceName const NSAppearanceNameAccessibilityHighContrastDarkAqua;
APPKIT_EXTERN NSAppearanceName const NSAppearanceNameAccessibilityHighContrastVibrantLight;
APPKIT_EXTERN NSAppearanceName const NSAppearanceNameAccessibilityHighContrastVibrantDark;
#endif

/* The objects that have an appearance: NSApplication (10.14 and later),
 * NSWindow and NSView. */
@protocol NSAppearanceCustomization <NSObject>
/* The appearance that the object sets. nil means: use the appearance
 * of the parent. */
@property (retain) NSAppearance *appearance;
/* The appearance that the object uses to draw. */
@property (readonly, retain) NSAppearance *effectiveAppearance;
@end

#endif
