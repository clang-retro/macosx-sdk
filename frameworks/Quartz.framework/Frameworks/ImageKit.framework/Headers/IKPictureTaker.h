/*
 * IKPictureTaker.h: a panel with which the user selects or takes a
 * picture, such as the picture of an account.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Kit documentation.
 */
#import <AppKit/AppKit.h>

/* The keys of -setValue:forKey: for the options. */
extern NSString * const IKPictureTakerAllowsVideoCaptureKey;
extern NSString * const IKPictureTakerAllowsFileChoosingKey;
extern NSString * const IKPictureTakerShowRecentPictureKey;
extern NSString * const IKPictureTakerUpdateRecentPictureKey;
extern NSString * const IKPictureTakerAllowsEditingKey;
extern NSString * const IKPictureTakerShowEffectsKey;
extern NSString * const IKPictureTakerInformationalTextKey;
extern NSString * const IKPictureTakerImageTransformsKey;
extern NSString * const IKPictureTakerOutputImageMaxSizeKey;
extern NSString * const IKPictureTakerCropAreaSizeKey;
extern NSString * const IKPictureTakerShowAddressBookPictureKey;
extern NSString * const IKPictureTakerShowEmptyPictureKey;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
extern NSString * const IKPictureTakerRemainOpenAfterValidateKey;
#endif

@interface IKPictureTaker : NSPanel
{
@private
	void *_ikPrivate;
}
+ (IKPictureTaker *)pictureTaker;
- (NSInteger)runModal;
- (void)beginPictureTakerWithDelegate:(id)delegate didEndSelector:(SEL)didEndSelector
    contextInfo:(void *)contextInfo;
- (void)beginPictureTakerSheetForWindow:(NSWindow *)aWindow withDelegate:(id)delegate
    didEndSelector:(SEL)didEndSelector contextInfo:(void *)contextInfo;
- (void)popUpRecentsMenuForView:(NSView *)aView withDelegate:(id)delegate
    didEndSelector:(SEL)didEndSelector contextInfo:(void *)contextInfo;
- (void)setInputImage:(NSImage *)image;
- (NSImage *)inputImage;
- (NSImage *)outputImage;
- (void)setMirroring:(BOOL)b;
- (BOOL)mirroring;
@end
