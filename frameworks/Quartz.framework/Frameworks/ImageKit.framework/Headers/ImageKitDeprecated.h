/*
 * ImageKitDeprecated.h: the Image Kit names that Apple deprecated.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Kit documentation.
 */
#import <AppKit/AppKit.h>
#import <ImageKit/IKPictureTaker.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The old names of the picture taker keys. Use the names that end in
   "Key" in IKPictureTaker.h. */
extern NSString * const IKPictureTakerShowAddressBookPicture;
extern NSString * const IKPictureTakerShowEmptyPicture;

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
/* The old name of IKPictureTaker. */
@interface IKImagePicker : IKPictureTaker
+ (IKImagePicker *)imagePicker;
- (void)beginImagePickerWithDelegate:(id)delegate didEndSelector:(SEL)didEndSelector
    contextInfo:(void *)contextInfo;
- (void)beginImagePickerSheetForWindow:(NSWindow *)aWindow withDelegate:(id)delegate
    didEndSelector:(SEL)didEndSelector contextInfo:(void *)contextInfo;
@end
#endif
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060 && MAC_OS_X_VERSION_MAX_ALLOWED < 1070
/* The old names of the cell layer types. Use the names in
   IKImageBrowserCell.h. */
extern NSString * const IKImageBrowserCellLayerTypeBackground;
extern NSString * const IKImageBrowserCellLayerTypeForeground;
extern NSString * const IKImageBrowserCellLayerTypeSelection;
extern NSString * const IKImageBrowserCellLayerTypePlaceHolder;
#endif
