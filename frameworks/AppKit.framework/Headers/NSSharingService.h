/*
 * NSSharingService.h: send items to services such as mail, messages and
 * social networks (10.8 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/AppKitDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
@class NSArray, NSError, NSImage, NSString, NSView, NSWindow;
@protocol NSSharingServiceDelegate, NSSharingServicePickerDelegate;

/* The names of the services of the system. */
APPKIT_EXTERN NSString *const NSSharingServiceNamePostOnFacebook AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
APPKIT_EXTERN NSString *const NSSharingServiceNamePostOnTwitter AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
APPKIT_EXTERN NSString *const NSSharingServiceNamePostOnSinaWeibo AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
APPKIT_EXTERN NSString *const NSSharingServiceNameComposeEmail AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
APPKIT_EXTERN NSString *const NSSharingServiceNameComposeMessage AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
APPKIT_EXTERN NSString *const NSSharingServiceNameSendViaAirDrop AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
APPKIT_EXTERN NSString *const NSSharingServiceNameAddToSafariReadingList AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
APPKIT_EXTERN NSString *const NSSharingServiceNameAddToIPhoto AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
APPKIT_EXTERN NSString *const NSSharingServiceNameAddToAperture AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
APPKIT_EXTERN NSString *const NSSharingServiceNameUseAsTwitterProfileImage AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
APPKIT_EXTERN NSString *const NSSharingServiceNameUseAsDesktopPicture AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
APPKIT_EXTERN NSString *const NSSharingServiceNamePostImageOnFlickr AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
APPKIT_EXTERN NSString *const NSSharingServiceNamePostVideoOnVimeo AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
APPKIT_EXTERN NSString *const NSSharingServiceNamePostVideoOnYouku AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
APPKIT_EXTERN NSString *const NSSharingServiceNamePostVideoOnTudou AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;

/* A service that shares items. */
@interface NSSharingService : NSObject {
@private
	void *_retro_NSSharingService_reserved[8];
}

@property(assign) id <NSSharingServiceDelegate> delegate;
@property(readonly, copy) NSString *title;
@property(readonly, retain) NSImage *image;
@property(readonly, retain) NSImage *alternateImage;

/* Return the services that can share ITEMS. */
+ (NSArray *)sharingServicesForItems:(NSArray *)items;
/* Return the service of the system with NAME. */
+ (NSSharingService *)sharingServiceNamed:(NSString *)serviceName;
/* Initialize a service of the application. */
- (id)initWithTitle:(NSString *)title image:(NSImage *)image alternateImage:(NSImage *)alternateImage handler:(void (^)(void))block;
/* Return YES when the service can share ITEMS. */
- (BOOL)canPerformWithItems:(NSArray *)items;
/* Share ITEMS. */
- (void)performWithItems:(NSArray *)items;

@end

/* Where the service shows its window. */
enum {
	NSSharingContentScopeItem = 0,
	NSSharingContentScopePartial = 1,
	NSSharingContentScopeFull = 2
};
typedef NSInteger NSSharingContentScope;

/* The delegate of a sharing service. */
@protocol NSSharingServiceDelegate <NSObject>
@optional
- (void)sharingService:(NSSharingService *)sharingService willShareItems:(NSArray *)items;
- (void)sharingService:(NSSharingService *)sharingService didFailToShareItems:(NSArray *)items error:(NSError *)error;
- (void)sharingService:(NSSharingService *)sharingService didShareItems:(NSArray *)items;
/* Return the rectangle of ITEM on the screen, for the animation. */
- (NSRect)sharingService:(NSSharingService *)sharingService sourceFrameOnScreenForShareItem:(id)item;
/* Return the image that the animation shows for ITEM. */
- (NSImage *)sharingService:(NSSharingService *)sharingService transitionImageForShareItem:(id)item contentRect:(NSRect *)contentRect;
/* Return the window that the service shows its sheet on. */
- (NSWindow *)sharingService:(NSSharingService *)sharingService sourceWindowForShareItems:(NSArray *)items sharingContentScope:(NSSharingContentScope *)sharingContentScope;
@end

/* A menu of the services that can share some items. */
@interface NSSharingServicePicker : NSObject {
@private
	void *_retro_NSSharingServicePicker_reserved[4];
}

@property(assign) id <NSSharingServicePickerDelegate> delegate;

/* Initialize with ITEMS. */
- (id)initWithItems:(NSArray *)items;
/* Show the menu near RECT of VIEW. */
- (void)showRelativeToRect:(NSRect)rect ofView:(NSView *)view preferredEdge:(NSRectEdge)preferredEdge;

@end

/* The delegate of a sharing service picker. */
@protocol NSSharingServicePickerDelegate <NSObject>
@optional
/* Return the services to show in the menu. */
- (NSArray *)sharingServicePicker:(NSSharingServicePicker *)sharingServicePicker sharingServicesForItems:(NSArray *)items proposedSharingServices:(NSArray *)proposedServices;
/* Return the delegate of the service that the user selected. */
- (id <NSSharingServiceDelegate>)sharingServicePicker:(NSSharingServicePicker *)sharingServicePicker delegateForSharingService:(NSSharingService *)sharingService;
/* The user selected SERVICE, or nil. */
- (void)sharingServicePicker:(NSSharingServicePicker *)sharingServicePicker didChooseSharingService:(NSSharingService *)service;
@end
#endif
